/* perceptron.c — Rosenblatt's perceptron (1958), learning to read letters.
 *
 *   gcc -Wall -Wextra -O2 -o perceptron perceptron.c && ./perceptron
 *
 * A perceptron is one artificial neuron: multiply each input by a
 * weight, add them up, fire if the total crosses a threshold. The
 * LEARNING rule is the historic part: when it misfires, nudge every
 * weight toward the right answer. Below it learns to tell X from O in
 * noisy 5x5 images. The weights start at zero; the knowledge ends up
 * IN the weights — nobody programs the rule.
 *
 * In C the model's true size is undisguisable: the entire "brain" is
 *     double weights[25]; double bias;
 * 26 numbers. Training rewrites them; that is all training ever is —
 * which remains true when 26 becomes 175 billion (chapter 11).
 */
#include <stdio.h>
#include <stdlib.h>

#define PIX 25

static const char *X_SHAPE[5] = { "#...#", ".#.#.", "..#..", ".#.#.", "#...#" };
static const char *O_SHAPE[5] = { ".###.", "#...#", "#...#", "#...#", ".###." };

static int X[PIX], O[PIX];

static void to_pixels(const char **shape, int *out) {
    for (int r = 0; r < 5; r++)
        for (int c = 0; c < 5; c++)
            out[5 * r + c] = shape[r][c] == '#';
}

/* a fresh "photo" of the letter: `flips` DISTINCT pixels flipped.
 * (Distinct matters: picking with replacement lets a pixel flip
 * back, so "12 flipped" would really mean about 8 — and the noise
 * experiment below would quietly lie about its own x-axis.)       */
static void noisy(const int *src, int *dst, int flips) {
    for (int i = 0; i < PIX; i++) dst[i] = src[i];
    for (int f = 0; f < flips; f++) {
        int i;
        do { i = rand() % PIX; } while (dst[i] != src[i]);
        dst[i] = 1 - dst[i];
    }
}

static void show(const int *p) {
    for (int r = 0; r < 5; r++) {
        printf("   ");
        for (int c = 0; c < 5; c++) putchar(p[5 * r + c] ? '#' : '.');
        printf("\n");
    }
}

static double weights[PIX], bias;

static int predict(const int *pixels) {
    double total = bias;
    for (int i = 0; i < PIX; i++) total += weights[i] * pixels[i];
    return total > 0;                       /* 1 means "X", 0 means "O" */
}

int main(void) {
    srand(2);
    to_pixels(X_SHAPE, X);
    to_pixels(O_SHAPE, O);
    /* weights start at ZERO: every pixel initially has no opinion.
     * (Random starts also work, but then the final grid is template
     * plus leftover noise; zeros make the learning itself visible.) */
    double lr = 0.1;                                  /* learning rate */

    printf("training on noisy examples...\n");
    for (int epoch = 1; epoch <= 10; epoch++) {
        int errors = 0;
        for (int n = 0; n < 40; n++) {
            int label = rand() % 2, pixels[PIX];
            noisy(label ? X : O, pixels, 2);
            int error = label - predict(pixels);      /* -1, 0, or +1 */
            if (error) {
                errors++;
                /* THE perceptron learning rule (Rosenblatt 1958): */
                for (int i = 0; i < PIX; i++)
                    weights[i] += lr * error * pixels[i];
                bias += lr * error;
            }
        }
        printf("  epoch %2d: %d mistakes out of 40\n", epoch, errors);
    }   /* no early exit: a quiet epoch can be luck of the noise,
         * and the extra passes carve the template deeper */

    printf("\ntesting on letters it has never seen (the exam has NEW\n"
           "questions — fresh noise the training never contained):\n");
    int correct = 0;
    for (int n = 0; n < 200; n++) {
        int label = rand() % 2, pixels[PIX];
        noisy(label ? X : O, pixels, 2);
        correct += predict(pixels) == label;
    }
    printf("  accuracy: %d/200\n", correct);

    printf("\nnow crank the noise and watch HOW it fails — accuracy\n"
           "degrades gracefully, where chapter 2's correctness was a\n"
           "cliff (right until the first counterexample, then dead):\n");
    for (int flips = 2; flips <= 12; flips += 2) {
        int ok = 0;
        for (int n = 0; n < 200; n++) {
            int label = rand() % 2, pixels[PIX];
            noisy(label ? X : O, pixels, flips);
            ok += predict(pixels) == label;
        }
        printf("  %2d of 25 pixels flipped: %3d/200", flips, ok);
        printf("  |");
        for (int b = 0; b < ok / 5; b++)
            putchar('#');
        printf("\n");
    }

    printf("\nthe learned weights, printed as the 5x5 grid they are\n"
           "(+ votes X, - votes O — the neuron grew a ghostly template):\n");
    for (int r = 0; r < 5; r++) {
        printf("   ");
        for (int c = 0; c < 5; c++) {
            double w = weights[5 * r + c];
            putchar(w > 0.05 ? '+' : w < -0.05 ? '-' : '.');
        }
        printf("\n");
    }

    int sample[PIX];
    noisy(X, sample, 2);
    printf("\none test image:\n");
    show(sample);
    printf("  the neuron says: %s\n", predict(sample) ? "X" : "O");
    printf("\nMinsky & Papert (1969) proved one neuron can never learn XOR —\n"
           "fixing that needs LAYERS, which is chapter 10.\n");
    return 0;
}
