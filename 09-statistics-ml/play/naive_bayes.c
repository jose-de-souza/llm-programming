/* naive_bayes.c — Bayes' 1763 theorem doing a modern job: a spam filter.
 *
 *   gcc -Wall -Wextra -O2 -o naive_bayes naive_bayes.c -lm && ./naive_bayes
 *
 * Bayes' rule: P(spam | words) is proportional to P(words | spam) * P(spam).
 * We count word frequencies in a handful of labelled messages, then
 * classify new ones. This exact idea filtered your inbox for a decade
 * before neural networks took over — and "probability of the next word"
 * is also the core question a language model answers (chapter 11).
 *
 * Note what the C version makes visible that Python's Counter hid:
 * the "vocabulary" is just an array of words with two counts each,
 * and "training" is nothing but walking strings and incrementing
 * integers. Learning, at this scale, is bookkeeping.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#define MAX_VOCAB 128
#define MAX_WORD  24

static const struct { const char *label, *text; } TRAINING[] = {
    { "spam", "win money now claim your free prize" },
    { "spam", "free money win big lottery prize now" },
    { "spam", "claim free prize click now winner" },
    { "ham",  "meeting at noon about the project budget" },
    { "ham",  "can you review my code before the meeting" },
    { "ham",  "lunch tomorrow then finish the project" },
};
#define N_TRAIN (int)(sizeof TRAINING / sizeof *TRAINING)

static const char *TESTS[] = {
    "free prize waiting claim now",
    "review the budget before lunch",
    "win the project",
};

/* ---------------- the "model": a vocabulary with two counts per word */

static char vocab[MAX_VOCAB][MAX_WORD];
static int  count[2][MAX_VOCAB];        /* [0]=spam, [1]=ham            */
static int  n_vocab, docs[2], total_words[2];

static int word_id(const char *w, int add) {
    for (int i = 0; i < n_vocab; i++)
        if (strcmp(vocab[i], w) == 0) return i;
    if (!add || n_vocab == MAX_VOCAB) return -1;
    strcpy(vocab[n_vocab], w);
    return n_vocab++;
}

/* walk a sentence, calling fn(word) for each word */
static void for_each_word(const char *text, void (*fn)(const char *, int),
                          int arg) {
    char buf[256], *save;
    strncpy(buf, text, sizeof buf - 1);
    buf[sizeof buf - 1] = 0;
    for (char *w = strtok_r(buf, " ", &save); w; w = strtok_r(NULL, " ", &save))
        fn(w, arg);
}

static void count_word(const char *w, int cls) {
    count[cls][word_id(w, 1)]++;
    total_words[cls]++;
}

static void train(void) {
    for (int i = 0; i < N_TRAIN; i++) {
        int cls = strcmp(TRAINING[i].label, "spam") == 0 ? 0 : 1;
        docs[cls]++;
        for_each_word(TRAINING[i].text, count_word, cls);
    }
}

/* ------------------------------------------------------- classifying */

static double score_acc[2];     /* log-probability running totals */

static void score_word(const char *w, int cls) {
    int id = word_id(w, 0);
    int c = id >= 0 ? count[cls][id] : 0;
    /* P(word | class), add-1 smoothing so unseen words never zero out */
    score_acc[cls] += log((c + 1.0) / (total_words[cls] + n_vocab));
}

static double p_spam(const char *text) {
    for (int cls = 0; cls < 2; cls++) {
        score_acc[cls] = log((double)docs[cls] / (docs[0] + docs[1]));
        for_each_word(text, score_word, cls);
    }
    /* two log-scores -> one probability, for display */
    return 1.0 / (1.0 + exp(score_acc[1] - score_acc[0]));
}

/* ------------------- the verdict, itemized: evidence word by word */

static double running;

static void explain_word(const char *w, int unused) {
    (void)unused;
    int id = word_id(w, 0);
    int cs = id >= 0 ? count[0][id] : 0;    /* times seen in spam */
    int ch = id >= 0 ? count[1][id] : 0;    /* times seen in ham  */
    double ev = log((cs + 1.0) / (total_words[0] + n_vocab))
              - log((ch + 1.0) / (total_words[1] + n_vocab));
    running += ev;
    printf("  %-10s %5d %5d      %+.2f   -> %s\n",
           w, cs, ch, ev, ev > 0 ? "spam" : ev < 0 ? "ham" : "neutral");
}

static void explain(const char *text) {
    printf("\nthe verdict, itemized: \"%s\"\n\n", text);
    printf("  word        spam   ham   evidence (log-ratio)\n");
    running = log((double)docs[0] / docs[1]);   /* the prior */
    for_each_word(text, explain_word, 0);
    printf("  %-10s %5d %5d      %+.2f   (the prior: docs seen)\n",
           "(prior)", docs[0], docs[1], log((double)docs[0] / docs[1]));
    printf("  ------------------------------------------\n");
    printf("  total                       %+.2f   -> %s  (P_spam=%.2f)\n",
           running, running > 0 ? "SPAM" : "HAM", p_spam(text));
    printf("\nEach word tips the scale by exactly its counting history —\n"
           "no word is special, no rule was written. 'win' appears twice\n"
           "in spam and never in ham, so it pushes up; 'the' lives in ham\n"
           "here, so it pushes down. The verdict is the sum of the tips.\n");
}

int main(void) {
    train();
    printf("trained on %d messages, vocabulary of %d words\n\n",
           N_TRAIN, n_vocab);
    for (int i = 0; i < (int)(sizeof TESTS / sizeof *TESTS); i++) {
        double p = p_spam(TESTS[i]);
        printf("  %-4s (P_spam=%.2f)  \"%s\"\n",
               p > 0.5 ? "SPAM" : "HAM", p, TESTS[i]);
    }
    explain(TESTS[2]);                      /* the close call */
    printf("\nA 1763 theorem, counting, and logarithms — that's the whole\n"
           "filter. Add your own training lines and watch it adapt.\n");
    return 0;
}
