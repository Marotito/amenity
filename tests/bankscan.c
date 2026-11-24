/* Sounds: the factory bank's voices measured (Marote can't hear them all; this narrows the choice): a note held 1 s
 * then let go, at C3 and C4: its attack (to 90 % of its peak), how much stays at 0.5 s, its release (to -40 dB), its
 * brightness (the spectral centroid at 0.2 s, in harmonics of the note) and its cost (the operators it runs a block).
 *   cc ... tests/bankscan.c && build/bankscan [first last step] */
#include "music.c"
#include <stdio.h>
int jungle_playing(void) { return 1; }
void jungle_pattern(struct jungle_step out[JUNGLE_STEPS]) { memset(out, 0, sizeof(struct jungle_step) * JUNGLE_STEPS); }
int jungle_roll_active(void) { return -1; }
void jungle_request_fill(unsigned k, unsigned l) { (void)k; (void)l; }
void jungle_swing(unsigned t) { (void)t; }
static float buf[44100 * 3];
static float early;
static void scan(int b, int midi, float *atk, float *sus, float *rel, float *cen, float *ops)
{
    static struct fm6v f;
    uint8_t patch[FP_SIZE + 1];
    fm6_unpack(FM6_BANK[b], patch);
    memset(&f, 0, sizeof f);
    f.done = 1;
    fm6_strike(&f, patch, midi, 0.9f);
    int n = 44100 * 3, off = 44100, opsum = 0, blocks = 0;
    for (int i = 0; i < n; ++i) {
        if (i == off) fm6_note_key(&f.n, f.p, 0);
        if (f.pos >= FM6_N) { fm6_block(&f, midi * 16, 0); opsum += f.ops; ++blocks; }
        buf[i] = f.buf[f.pos++];
    }
    /* an envelope: RMS over 5 ms */
    static float env[44100 * 3 / 220 + 1];
    int ne = 0; float peak = 0.0f;
    for (int i = 0; i + 220 <= n; i += 220) { double a = 0; for (int k = 0; k < 220; ++k) a += buf[i + k] * buf[i + k]; env[ne] = (float)sqrt(a / 220); if (i < off && env[ne] > peak) peak = env[ne]; ++ne; }
    int k90 = 0; while (k90 < ne && env[k90] < 0.9f * peak) ++k90;
    *atk = k90 * 5.0f;
    early = peak > 0 ? env[6] / peak : 0;
    *sus = peak > 0 ? env[100] / peak : 0;   /* 0.5 s */
    float ref = env[off / 220 - 1]; int kr = off / 220; while (kr < ne && env[kr] > ref * 0.01f) ++kr;
    *rel = (kr - off / 220) * 5.0f;
    /* the centroid at 0.2 s, 2048 points, in harmonics */
    double num = 0, den = 0, f0 = 440.0 * pow(2.0, (midi - 69) / 12.0);
    int s0 = 8820;
    for (int bin = 1; bin < 1024; ++bin) {
        double re = 0, im = 0, w = 2 * 3.14159265358979 * bin / 2048.0;
        for (int i = 0; i < 2048; ++i) { double hw = 0.5 - 0.5 * cos(2 * 3.14159265358979 * i / 2047.0), x = buf[s0 + i] * hw; re += x * cos(w * i); im -= x * sin(w * i); }
        double mag = sqrt(re * re + im * im), hz = bin * 44100.0 / 2048.0;
        num += mag * hz; den += mag;
    }
    *cen = den > 0 ? (float)(num / den / f0) : 0;
    *ops = blocks ? (float)opsum / blocks : 0;
}
int main(int argc, char **argv)
{
    int first = argc > 1 ? atoi(argv[1]) : 0, last = argc > 2 ? atoi(argv[2]) : 127, step = argc > 3 ? atoi(argv[3]) : 1;
    fm6_core_init();
    for (int i = 0; i < 1024; ++i) sine_tab[i] = fm_sinf(6.2831853f * (float)i * (1.0f / 1024.0f));
    printf("bank name        | C3: atk ms  sus@.5s  rel ms  bright | C4: atk ms  sus@.5s  rel ms  bright | ops\n");
    for (int b = first; b <= last; b += step) {
        float a3, s3, r3, c3, o3, a4, s4, r4, c4, o4;
        scan(b, 48, &a3, &s3, &r3, &c3, &o3);
        float e3 = early;
        scan(b, 60, &a4, &s4, &r4, &c4, &o4);
        printf("%3d  %-10s |   %6.0f   %5.2f   %6.0f   %5.1f |   %6.0f   %5.2f   %6.0f   %5.1f | %.1f | @30ms %.2f %.2f\n",
               b, bank_name(b), a3, s3, r3, c3, a4, s4, r4, c4, 0.5f * (o3 + o4), e3, early);
    }
    return 0;
}
