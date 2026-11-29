/* R3: semitone rubs between the tracks. Every block, the notes sounding in each part (the lead, the bass, the pad's
 * and the rhythm layer's voices): a rub is two notes of different parts with the upper a minor second over the lower,
 * at any octave (m2, m9, ...; a major 7th, the chord's own, is not one). The share of the time a rub sounds, by pair,
 * each style, the four tracks heard, 240 s, the form off (or "form": on).
 *   sh tests/rub.sh [form] */
#include "music.c"
#include <stdio.h>
int jungle_playing(void) { return 1; }
void jungle_pattern(struct jungle_step out[JUNGLE_STEPS]) { memset(out, 0, sizeof(struct jungle_step) * JUNGLE_STEPS); }
int jungle_roll_active(void) { return -1; }
void jungle_request_fill(unsigned k, unsigned l) { (void)k; (void)l; }
void jungle_swing(unsigned t) { (void)t; }
static int midi_of(float hz) { return (int)lrintf(12.0f * log2f(hz / 440.0f) + 69.0f); }
static int rubs(int a, int b) { int lo = a < b ? a : b, hi = a < b ? b : a; return hi > lo && (hi - lo) % 12 == 1; }
static int layer_notes(struct layer *L, int *out)
{
    int n = 0;
    for (int v = 0; v < 3; ++v) {
        struct voice *h = &L->v[v];
        if ((h->stage == 1 || h->stage == 2) && h->wait <= 0.0f && !h->kill && h->env > 0.05f) out[n++] = h->midi;
    }
    return n;
}
int main(int argc, char **argv)
{
    int style = atoi(argv[1]), secs = argc > 2 ? atoi(argv[2]) : 240, form = argc > 3 && !strcmp(argv[3], "form");
    float bpm = argc > 4 ? (float)atof(argv[4]) : 170.0f;
    static int32_t lr[512];
    music_init();
    music_style((unsigned)style);
    if (form) music_form(64);
    for (int t = TRK_BASS; t < TRACKS; ++t) music_mute((unsigned)t, 0, 0);
    double sps = 44100.0 * 60.0 / bpm / 4.0, next = 0; unsigned step = 0;
    long frames = (long)secs * 44100, f = 0;
    long blocks = 0, lead_on = 0, r_lh = 0, r_bh = 0, r_lb = 0, r_hh = 0, any = 0;
    while (f < frames) {
        while (next < f + 256) { { unsigned s_ = step++ % 32; music_step(s_, (unsigned)(next - f), s_ * 4u, 0); } next += sps; }
        memset(lr, 0, sizeof lr);
        music_render(lr, 256);
        f += 256;
        if (f < 44100 * 8) continue;
        ++blocks;
        int pn[3], rn[3], np = layer_notes(&pad, pn), nr = layer_notes(&rhy, rn), harm[6], nh = 0;
        for (int i = 0; i < np; ++i) harm[nh++] = pn[i];
        for (int i = 0; i < nr; ++i) harm[nh++] = rn[i];
        int L = lead.on && lead.stage != 3 ? midi_of(lead.target) : -1;
        int B = bass.on && bass.gate_left > 0.0f ? midi_of(bass.target) : -1;
        int lh = 0, bh = 0, lb = 0, hh = 0;
        if (L >= 0) { ++lead_on; for (int i = 0; i < nh; ++i) if (rubs(L, harm[i])) lh = 1; }
        if (B >= 0) for (int i = 0; i < nh; ++i) if (rubs(B, harm[i])) bh = 1;
        if (L >= 0 && B >= 0 && rubs(L, B)) lb = 1;
        for (int i = 0; i < np; ++i) for (int k = 0; k < nr; ++k) if (rubs(pn[i], rn[k])) hh = 1;
        r_lh += lh; r_bh += bh; r_lb += lb; r_hh += hh; any += lh | bh | lb | hh;
    }
    printf("%-9s %s rubs: any %5.1f%% | lead-harmony %5.1f%% bass-harmony %5.1f%% lead-bass %5.1f%% pad-rhythm %5.1f%% (lead sounding %4.1f%%)\n",
           STYLE[style].name, form ? "form" : "    ", 100.0 * any / blocks, 100.0 * r_lh / blocks, 100.0 * r_bh / blocks,
           100.0 * r_lb / blocks, 100.0 * r_hh / blocks, 100.0 * lead_on / blocks);
    return 0;
}
