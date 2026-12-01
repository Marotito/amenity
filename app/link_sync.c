/* SPDX-License-Identifier: GPL-3.0-only */
/* Amenity+ (30 nov, Marote: Ableton Link, with Live 9.7 on the Mac): Wi-Fi (fm1-base's own stack) and Link.
 * Part of app.c (included after the store and the MIDI clock in).
 *
 * The session's beat becomes a MIDI clock for the break engine, as if a computer sent it: 24 pulses a beat at the
 * session's times (plat_link_time_at), a Start on a bar line (a quantum of 4 beats). The pulses go into
 * jungle_midi_realtime from the tick, a little before they are heard (LK_LEAD), each stamped with the time it is
 * due: the clock's line is the heard time line, so step 1 lands on the session's bar and the loop locks on stamps
 * with no jitter. The main loop works out the times (Link is main loop only), the tick hands them over.
 *
 * What it does:
 *   PLAY with peers in the session: the break starts on the session's next bar (the session told it plays:
 *   peers with start / stop take it, Live 9.7 has none); PLAY again stops it.
 *   A peer that starts or stops the session (start / stop sync): the FM-1 follows, from the next bar.
 *   The tempo: the session's while there are peers (SELECT turns it for everyone: Live follows); alone, the FM-1's
 *   own tempo is the session's, so a peer that joins finds it.
 *   Link lost (Wi-Fi gone, Link off) while running: the break goes on alone (the clock's coasting); PLAY stops it.
 *   Alone (no peers): PLAY is the FM-1's own, as before.
 * The MIDI clock out does not run while Link leads (as with any clock in): Link is the one clock. */
#define FROM_LINK 0x80u                         /* the source jungle_midi_realtime is told (USB 1, BLE 2 and 8, TRS 0) */
#define LK_Q 4000000                            /* the quantum: a bar of 4 beats, in micro-beats */
#define LK_AHEAD_US 60000                       /* the main loop works out the pulses up to 60 ms ahead */
#define LK_LEAD ((int32_t)(HEARD_TICKS + 4u * (JUNGLE_TICK_HZ / 1000u)))   /* the tick hands each over this early */
enum { LK_IDLE, LK_RUN };

/* the pulses from the main loop to the tick: one writer, one reader */
#define LKQ 32u
static volatile uint32_t lkq_t[LKQ], lkq_w, lkq_r;
static volatile uint8_t lkq_s[LKQ];
static volatile uint8_t lk_stop_ask;            /* the main loop: drop what is queued, send Stop */


static struct {
    uint8_t state, started, was_playing;
    int64_t start_ub, next_p;                   /* the bar the break started on; the next pulse, from it */
    unsigned my_tempo;                          /* the tempo last given to the session (BPM x 10) */
} lk;

uint8_t *app_wifi_store(void) { return lk_wifi; }
void app_wifi_store_dirty(void) { dev_dirty = 1; }   /* (kept at the next stop, with the rest of the device's) */

/* the tick (before jungle_clock): what is due */
static void link_tick(uint32_t now)
{
    if (lk_stop_ask) {
        lkq_r = lkq_w;
        jungle_midi_realtime(0xFCu, FROM_LINK, now);
        lk_stop_ask = 0;
        return;
    }
    while (lkq_r != lkq_w) {
        uint32_t r = lkq_r;
        if ((int32_t)(lkq_t[r % LKQ] - now) > LK_LEAD)
            break;
        jungle_midi_realtime(lkq_s[r % LKQ], FROM_LINK, lkq_t[r % LKQ]);
        lkq_r = r + 1u;
    }
}

#if FM1B_LINK
static int lk_push(uint8_t status, uint32_t t)
{
    uint32_t w = lkq_w;
    if (w - lkq_r >= LKQ)
        return 0;
    lkq_t[w % LKQ] = t;
    lkq_s[w % LKQ] = status;
    __asm__ volatile("" ::: "memory");
    lkq_w = w + 1u;
    return 1;
}
/* 64-bit multiplies out of line (felucca-bsp docs/CPU.md: inlined beside 16-bit loads they may leave a register a bit
 * off; the build lists the functions that have them): each helper uses its product at once */
static __attribute__((noinline)) int64_t lk_pulse_ub(int64_t p) { return p * 1000000 / 24; }
static __attribute__((noinline)) int64_t lk_pulse_after(int64_t b) { return b > 0 ? (b * 24 + 999999) / 1000000 : 0; }
static uint32_t link_t24(int64_t t)             /* a Link time as the stamps' clock (now_ticks) */
{
#ifdef PLAT_HOST                                /* (the simulator: now_ticks is its simulated time, Link's too) */
    return now_ticks() + (uint32_t)(int32_t)(t - plat_link_now()) * PLAT_TICKS_PER_US;
#else
    return plat_link_t24(t);
#endif
}
static int link_peers(void) { return plat_link_on() && plat_link_peers() > 0u; }
static int link_leads(void) { return lk.state == LK_RUN; }
static void link_frame(void);
static unsigned link_session_x10(void)
{
    int32_t mpb = plat_link_mpb();
    return mpb > 0 ? (unsigned)((600000000 + mpb / 2) / mpb) : 0u;
}

static void link_start(void)                    /* from the session's next bar */
{
    int64_t now = plat_link_now(), ub = plat_link_beat_at(now + LK_AHEAD_US);
    if (ub < 0)
        return;
    lk.start_ub = ub - plat_link_phase(ub, LK_Q) + LK_Q;
    lk.next_p = 0;
    lk.state = LK_RUN;
    lk.started = 0;
    if (st.playing)
        jungle_play(st.playing = 0);            /* (the clock takes it from the bar) */
    app_say("LINK", "NEXT BAR");
}
static void link_stop(void)
{
    lk.state = LK_IDLE;
    lk_stop_ask = 1;
    app_say("LINK", "STOP");
}

/* PLAY: 1 taken here (Link leads, or will) */
static int link_play(void)
{
    if (link_leads()) {
        link_stop();
        if (link_peers()) {
            plat_link_set_playing(0);
            lk.was_playing = 0;
        }
        return 1;
    }
    if (!link_peers())
        return 0;
    link_start();
    plat_link_set_playing(1);
    lk.was_playing = 1;
    return 1;
}

/* SELECT while Link leads: the session's tempo (everyone's) */
static void link_turn_tempo(int by_x10)
{
    int t = (int)link_session_x10() + by_x10;
    t = clamp(t, JUNGLE_BPM_MIN_X10, JUNGLE_BPM_MAX_X10);
    plat_link_set_tempo((int32_t)(600000000 / t));
    lk.my_tempo = (unsigned)t;
}

/* the main loop: the pulses ahead, the tempo, the peers' start / stop */
static void link_frame(void)
{
    static uint8_t enabled = 2, last_peers;
    int playing;
    if (enabled != !link_off) {
        enabled = !link_off;
        plat_link_enable(enabled);
    }
    if (!plat_link_on()) {
        last_peers = 0;
        return;                                 /* (running: the clock coasts; PLAY stops it) */
    }
    if (plat_link_peers() != last_peers) {
        last_peers = (uint8_t)plat_link_peers();
        ui.redraw = 1;
        app_say("LINK", last_peers ? (last_peers == 1 ? "1 PEER" : "PEERS") : "ALONE");
    }
    /* the tempo: the FM-1's turned (alone, or before a start) goes to the session; with peers, the session's here */
    if (!link_leads()) {
        if (st.tempo != lk.my_tempo) {
            plat_link_set_tempo((int32_t)(600000000 / (int)st.tempo));
            lk.my_tempo = st.tempo;
        } else if (link_peers()) {
            unsigned s = link_session_x10();
            if (s && s != st.tempo) {
                set_tempo((int)s);
                lk.my_tempo = st.tempo;
            }
        }
    }
    /* a peer's start / stop (start / stop sync) */
    playing = plat_link_playing();
    if (playing != lk.was_playing) {
        lk.was_playing = (uint8_t)playing;
        if (playing && !link_leads() && link_peers() && !st.external)
            link_start();
        else if (!playing && link_leads())
            link_stop();
    }
    /* the pulses ahead */
    while (link_leads() && lkq_w - lkq_r <= LKQ - 2u) {   /* (room for a Start and its pulse) */
        int64_t now = plat_link_now(), ub = lk.start_ub + lk_pulse_ub(lk.next_p), t = plat_link_time_at(ub);
        uint32_t t24;
        if (t - now > LK_AHEAD_US)
            break;
        if (t < now - 20000) {                  /* behind (Link was lost, or the session's line moved): from the
                                                 * pulse now, on the same bar lines (start_ub is one: a 4-beat multiple) */
            int64_t p = lk_pulse_after(plat_link_beat_at(now) - lk.start_ub);
            if (p <= lk.next_p)
                p = lk.next_p + 1;
            lk.next_p = p;
            continue;
        }
        t24 = link_t24(t);
        if (lk.next_p == 0)
            lk_push(0xFAu, t24);
        lk_push(0xF8u, t24);
        lk.next_p++;
    }
}
#else
static int link_play(void) { return 0; }
static int link_leads(void) { return 0; }
static unsigned link_session_x10(void) { return 0; }
static void link_turn_tempo(int by_x10) { (void)by_x10; }
static void link_frame(void) {}
#endif
