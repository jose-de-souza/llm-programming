/*
 * markov_babble.c — language as counting (Markov, 1913).
 *
 * Train: read sentences, count which word follows which.
 * Generate: start a sentence, then repeatedly roll a weighted die
 * over "every word I've ever seen follow the current one."
 *
 * That's the entire program. It is also, squinting hard, a language
 * model — the 1913 ancestor of chapter 11. The corpus is the opening
 * of Alice in Wonderland (1865, public domain), lightly flattened.
 *
 *   gcc -Wall -Wextra -O2 -o markov_babble markov_babble.c && ./markov_babble
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXV 400 /* vocabulary capacity  */
#define MAXW 24  /* longest word + NUL   */

/* Two invented tokens bracket every sentence, so the chain knows how
 * sentences START (what follows <s>) and how they END (what precedes
 * </s>). They are vocabulary entries 0 and 1. */
#define S 0 /* <s>  */
#define E 1 /* </s> */

static const char *corpus[] = {
    "alice was beginning to get very tired of sitting by her sister on the bank",
    "she had peeped into the book her sister was reading",
    "the book had no pictures or conversations in it",
    "what is the use of a book thought alice without pictures or conversations",
    "she was considering whether the pleasure of making a daisy chain would be worth the trouble",
    "a white rabbit with pink eyes ran close by her",
    "the rabbit took a watch out of its waistcoat pocket",
    "alice started to her feet and ran across the field after it",
    "she was just in time to see it pop down a large rabbit hole under the hedge",
    "in another moment down went alice after it",
    "the rabbit hole went straight on like a tunnel",
    "she found herself falling down a very deep well",
    "down down down would the fall never come to an end",
    "alice was not a bit hurt and she jumped up on to her feet",
    "she was close behind it when she turned the corner",
};

static char vocab[MAXV][MAXW];
static int nv = 0;
static int bigram[MAXV][MAXV]; /* bigram[a][b] = times b followed a */

static int word_id(const char *w)
{
    for (int i = 0; i < nv; i++)
        if (strcmp(vocab[i], w) == 0)
            return i;
    if (nv == MAXV)
        return -1; /* vocabulary full: ignore politely */
    snprintf(vocab[nv], MAXW, "%s", w);
    return nv++;
}

static void train_sentence(const char *sentence)
{
    char buf[256];
    snprintf(buf, sizeof buf, "%s", sentence);
    int prev = S;
    for (char *w = strtok(buf, " "); w; w = strtok(NULL, " ")) {
        int id = word_id(w);
        if (id < 0)
            continue;
        bigram[prev][id]++;
        prev = id;
    }
    bigram[prev][E]++;
}

static void show_followers(const char *w)
{
    int id = word_id(w);
    printf("  after \"%s\", the corpus has seen:\n", w);
    for (int b = 0; b < nv; b++)
        if (bigram[id][b])
            printf("    %-14s %d time%s\n",
                   b == E ? "(end)" : vocab[b],
                   bigram[id][b], bigram[id][b] > 1 ? "s" : "");
}

/* The weighted die: pick the next word with probability proportional
 * to how often it followed the current one. THIS is where the program
 * stops being deterministic — same input, different output, on
 * purpose. */
static int roll_next(int cur)
{
    int total = 0;
    for (int b = 0; b < nv; b++)
        total += bigram[cur][b];
    if (total == 0)
        return E;
    int r = rand() % total;
    for (int b = 0; b < nv; b++) {
        r -= bigram[cur][b];
        if (r < 0)
            return b;
    }
    return E; /* unreachable */
}

static void generate(void)
{
    printf("  \"");
    int cur = S;
    for (int len = 0; len < 25; len++) {
        cur = roll_next(cur);
        if (cur == E)
            break;
        printf(len ? " %s" : "%s", vocab[cur]);
    }
    printf("\"\n");
}

int main(void)
{
    srand((unsigned)time(NULL));
    word_id("<s>");  /* reserve slot 0 */
    word_id("</s>"); /* reserve slot 1 */

    int ns = (int)(sizeof corpus / sizeof corpus[0]);
    for (int i = 0; i < ns; i++)
        train_sentence(corpus[i]);

    printf("=== Act 1: training is counting ===\n\n");
    printf("  %d sentences read; vocabulary: %d words.\n", ns, nv - 2);
    printf("  The whole model is one table: bigram[a][b] = how often\n");
    printf("  word b followed word a. Two samples of it:\n\n");
    show_followers("the");
    printf("\n");
    show_followers("down");

    printf("\n=== Act 2: generation is rolling a weighted die ===\n\n");
    printf("  Start at <s>, roll for the next word, move there, roll\n");
    printf("  again, stop at </s>. Five runs (yours WILL differ —\n");
    printf("  randomness is now part of the program, on purpose):\n\n");
    for (int i = 0; i < 5; i++)
        generate();

    printf("\n  Locally plausible, globally drunk: every PAIR of words\n");
    printf("  was seen in real text, but the model remembers only ONE\n");
    printf("  word back, so sentences wander. Shannon played this exact\n");
    printf("  game in 1948 (chapter 4), and fixing the one-word memory\n");
    printf("  is, truthfully, chapters 10 and 11.\n");
    return 0;
}
