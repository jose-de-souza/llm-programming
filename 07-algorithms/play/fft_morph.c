/* fft_morph.c — morph one image into another with the FFT, in pure C.
 *
 *   gcc -Wall -Wextra -O2 -o fft_morph fft_morph.c -lm && ./fft_morph
 *
 * No libraries beyond libc and libm: the FFT itself is 20 lines below,
 * the images are generated here, and frames are written as PGM — an
 * image format simple enough to implement in 4 lines (see write_pgm).
 *
 * Three acts:
 *
 *  1. THE RACE — the Fourier transform computed from its definition
 *     (O(n²)) vs the Cooley-Tukey FFT (O(n log n)) on the same data:
 *     same answer, wildly different cost.
 *  2. THE CROSSFADE — mix the two images' SPECTRA linearly and watch
 *     a plain pixel crossfade come out. A theorem, live: the Fourier
 *     transform is linear, so mixing spectra IS mixing pixels.
 *  3. THE MORPH — interpolate magnitude and phase SEPARATELY (not a
 *     linear operation!) and the shapes genuinely melt through
 *     ghostly hybrids no crossfade can produce.
 *
 * Frames animate as ASCII in the terminal and land in morph_frames/.
 */
#define _POSIX_C_SOURCE 199309L
#include <complex.h>
#include <math.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define SIZE   128            /* image side — a power of 2, FFT's favourite */
#define FRAMES 13
#define PI     3.14159265358979323846

/* ---------------------------------------------------- the FFT itself */

/* Cooley-Tukey, radix 2, recursive — the 1965 idea as written:
 * a transform of n splits into transforms of the even- and odd-indexed
 * halves, knitted together with n/2 "twiddle" multiplications.
 * Halving, log n levels, n work per level: O(n log n).            */
static void fft(complex double *a, int n, int inverse) {
    if (n == 1) return;
    complex double even[n / 2], odd[n / 2];
    for (int i = 0; i < n / 2; i++) {
        even[i] = a[2 * i];
        odd[i]  = a[2 * i + 1];
    }
    fft(even, n / 2, inverse);
    fft(odd,  n / 2, inverse);
    double sign = inverse ? 2 * PI / n : -2 * PI / n;
    for (int k = 0; k < n / 2; k++) {
        complex double t = cexp(sign * k * I) * odd[k];
        a[k]         = even[k] + t;
        a[k + n / 2] = even[k] - t;
    }
}

/* the transform exactly as defined: n outputs, each a sum of n terms */
static void naive_dft(const complex double *in, complex double *out, int n) {
    for (int f = 0; f < n; f++) {
        out[f] = 0;
        for (int k = 0; k < n; k++)
            out[f] += in[k] * cexp(-2 * PI * f * k / n * I);
    }
}

/* 2-D = FFT every row, then FFT every column */
static void fft2(complex double img[SIZE][SIZE], int inverse) {
    complex double col[SIZE];
    for (int r = 0; r < SIZE; r++)
        fft(img[r], SIZE, inverse);
    for (int c = 0; c < SIZE; c++) {
        for (int r = 0; r < SIZE; r++) col[r] = img[r][c];
        fft(col, SIZE, inverse);
        for (int r = 0; r < SIZE; r++) img[r][c] = col[r];
    }
    if (inverse) {                     /* 1/n² normalisation on the way back */
        for (int r = 0; r < SIZE; r++)
            for (int c = 0; c < SIZE; c++)
                img[r][c] /= (double)SIZE * SIZE;
    }
}

/* ------------------------------------------------------ act 1: race */

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static void race(void) {
    enum { RN = 4096 };
    static complex double sig[RN], slow[RN], fast[RN];
    srand(7);
    for (int i = 0; i < RN; i++) sig[i] = fast[i] = rand() / (double)RAND_MAX;

    double t0 = now();
    naive_dft(sig, slow, RN);
    double t1 = now();
    fft(fast, RN, 0);
    double t2 = now();

    double err = 0;
    for (int i = 0; i < RN; i++) err += cabs(slow[i] - fast[i]);
    printf("Fourier transform of %d samples:\n", RN);
    printf("  by the definition (n²):     %8.3f s\n", t1 - t0);
    printf("  by Cooley-Tukey (n log n):  %8.6f s   — %.0fx faster\n",
           t2 - t1, (t1 - t0) / (t2 - t1));
    printf("  total disagreement between the two answers: %.9f\n", err / RN);
    printf("  (your phone runs the fast one thousands of times per second:\n"
           "   every JPEG, MP3, video call and WiFi packet rides on it)\n\n");
}

/* ------------------------------------------------------ test images */

static void letter_X(double img[SIZE][SIZE]) {
    int m = SIZE * 0.18, w = SIZE * 0.09;
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++) {
            int on = abs(x - y) < w || abs(x + y - (SIZE - 1)) < w;
            if (x < m || x >= SIZE - m || y < m || y >= SIZE - m) on = 0;
            img[y][x] = on;
        }
}

static void letter_O(double img[SIZE][SIZE]) {
    double c = (SIZE - 1) / 2.0, r1 = SIZE * 0.33, r2 = SIZE * 0.19;
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++) {
            double d = hypot(x - c, y - c);
            img[y][x] = (d <= r1 && d >= r2);
        }
}

/* ------------------------------------------------------- rendering */

static const char SHADE[] = " .:-=+*#%@";

static void show_ascii(double img[SIZE][SIZE]) {
    enum { COLS = 48, STEP = SIZE / COLS };
    double lo = 1e9, hi = -1e9, cell[COLS / 2][COLS];
    for (int r = 0; r < COLS / 2; r++)          /* halve rows: chars are tall */
        for (int c = 0; c < COLS; c++) {
            double s = 0;
            for (int y = 0; y < 2 * STEP; y++)
                for (int x = 0; x < STEP; x++)
                    s += img[r * 2 * STEP + y][c * STEP + x];
            cell[r][c] = s;
            if (s < lo) lo = s;
            if (s > hi) hi = s;
        }
    for (int r = 0; r < COLS / 2; r++) {
        for (int c = 0; c < COLS; c++)
            putchar(SHADE[(int)((cell[r][c] - lo) / (hi - lo + 1e-12) * 9 + 0.5)]);
        putchar('\n');
    }
}

static void write_pgm(double img[SIZE][SIZE], const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    fprintf(f, "P5\n%d %d\n255\n", SIZE, SIZE);     /* the whole format */
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++) {
            double v = img[y][x] < 0 ? 0 : img[y][x] > 1 ? 1 : img[y][x];
            fputc((int)(v * 255), f);
        }
    fclose(f);
}

static void animate(double frames[FRAMES][SIZE][SIZE], const char *title) {
    struct timespec tick = { 0, 150 * 1000 * 1000 };
    printf("--- %s ---\n", title);
    for (int i = 0; i < FRAMES; i++) {
        show_ascii(frames[i]);
        nanosleep(&tick, NULL);
        if (i < FRAMES - 1) printf("\033[%dA", 48 / 2);   /* cursor back up */
    }
    printf("\n");
}

/* --------------------------------------------------- acts 2 and 3 */

static complex double FA[SIZE][SIZE], FB[SIZE][SIZE];
static double A[SIZE][SIZE], B[SIZE][SIZE];
static double fades[FRAMES][SIZE][SIZE], morphs[FRAMES][SIZE][SIZE];

int main(void) {
    race();

    letter_X(A);
    letter_O(B);
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++) {
            FA[y][x] = A[y][x];
            FB[y][x] = B[y][x];
        }
    fft2(FA, 0);
    fft2(FB, 0);

    static complex double F[SIZE][SIZE];
    for (int i = 0; i < FRAMES; i++) {
        double t = i / (double)(FRAMES - 1);

        /* act 2: linear mix of spectra — provably a pixel crossfade */
        for (int y = 0; y < SIZE; y++)
            for (int x = 0; x < SIZE; x++)
                F[y][x] = (1 - t) * FA[y][x] + t * FB[y][x];
        fft2(F, 1);
        for (int y = 0; y < SIZE; y++)
            for (int x = 0; x < SIZE; x++)
                fades[i][y][x] = creal(F[y][x]);

        /* act 3: magnitude and phase separately — a genuine morph */
        for (int y = 0; y < SIZE; y++)
            for (int x = 0; x < SIZE; x++) {
                double mag = (1 - t) * cabs(FA[y][x]) + t * cabs(FB[y][x]);
                double pa = carg(FA[y][x]), pb = carg(FB[y][x]);
                double d = atan2(sin(pb - pa), cos(pb - pa)); /* short way round */
                F[y][x] = mag * cexp((pa + t * d) * I);
            }
        fft2(F, 1);
        for (int y = 0; y < SIZE; y++)
            for (int x = 0; x < SIZE; x++)
                morphs[i][y][x] = creal(F[y][x]);
    }

    /* the linearity theorem, checked: spectra mixing == pixel mixing */
    double t = 6 / (double)(FRAMES - 1), worst = 0;
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++) {
            double direct = (1 - t) * A[y][x] + t * B[y][x];
            double diff = fabs(fades[6][y][x] - direct);
            if (diff > worst) worst = diff;
        }
    printf("theorem check: |spectra-mix - pixel-mix| at t=0.5: %.12f\n\n", worst);

    animate(fades,  "Act 2: spectra mixed linearly = a plain X->O crossfade");
    animate(morphs, "Act 3: magnitude+phase morph — the shapes actually melt");

    if (mkdir("morph_frames", 0755) < 0 && errno != EEXIST)
        perror("morph_frames");
    char path[64];
    for (int i = 0; i < FRAMES; i++) {
        snprintf(path, sizeof path, "morph_frames/crossfade_%02d.pgm", i);
        write_pgm(fades[i], path);
        snprintf(path, sizeof path, "morph_frames/morph_%02d.pgm", i);
        write_pgm(morphs[i], path);
    }
    printf("wrote %d frames to morph_frames/ (any image viewer opens .pgm)\n",
           2 * FRAMES);
    printf("\nThings to try: edit letter_X into your initial; zero all but\n"
           "the lowest 5%% of frequencies before inverting — you just\n"
           "invented blur, and most of JPEG; keep phase from image A only\n"
           "and learn the classic lesson that PHASE CARRIES THE SHAPE.\n");
    return 0;
}
