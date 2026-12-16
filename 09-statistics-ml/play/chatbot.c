/*
 * chatbot.c — a chatbot built from everything in this chapter.
 *
 * Architecture (the same shape as every AI product you have used):
 *
 *   a deterministic shell        the REPL loop below — chapters 1-8
 *   around learned behavior      counts extracted from examples — this chapter
 *
 * Three ideas from this chapter, bolted together:
 *
 *   1. naive BAYES decides what KIND of thing you said
 *      (greeting / feelings / question / farewell) — Play 1's
 *      algorithm, reused unchanged on different data, which is the
 *      whole point of the paradigm: generic code + swapped examples.
 *   2. a MARKOV chain per kind generates the reply, word by word,
 *      by weighted die roll — Play 3's algorithm.
 *   3. it LEARNS WHILE YOU TALK: every sentence you type is folded
 *      back into the counts, so the bot's phrasing drifts toward
 *      yours during the session. Training and inference in one loop.
 *
 * It will be charmingly terrible. That is the point: each specific
 * failure is an arrow at a later chapter (see the README).
 *
 *   gcc -Wall -Wextra -O2 -o chatbot chatbot.c -lm && ./chatbot
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAXV 500 /* vocabulary capacity          */
#define MAXW 24  /* longest word + NUL           */
#define MAXT 64  /* most tokens per input line   */
#define NINT 4   /* number of intents            */

#define S 0 /* <s>: sentence start token */
#define E 1 /* </s>: sentence end token  */

static const char *intent_name[NINT] = {
    "greeting", "feelings", "question", "farewell"
};

/* ------------------------------------------------------------------ */
/* Training data. THIS is the program, far more than the code is.     */
/* Edit these lines and you change the bot without touching an        */
/* algorithm — the paradigm shift in its purest form.                 */
/* ------------------------------------------------------------------ */

static const char *train[NINT][6] = {
    { /* greeting */
      "hello there friend",
      "hi how are you today",
      "good morning nice to meet you",
      "hey there hello",
      "hi hi good day to you",
      "hello how is it going" },
    { /* feelings */
      "i feel happy today",
      "i am so sad right now",
      "i feel tired and a little sleepy",
      "that makes me really angry",
      "i am feeling great about this",
      "i feel worried about tomorrow" },
    { /* question */
      "what is your name",
      "who made you and why",
      "what can you actually do",
      "how does this work",
      "why do you say that",
      "where do your words come from" },
    { /* farewell */
      "bye for now",
      "goodbye see you later",
      "i have to go now",
      "see you tomorrow friend",
      "good night sleep well",
      "ok bye take care" },
};

/* What the bot can say, per intent: the reply corpora its Markov
 * chains are trained on. Also just data. */
static const char *replies[NINT][5] = {
    { "hello there it is good to see you",
      "hi friend how are you feeling today",
      "hello hello i was hoping you would talk to me",
      "hi there tell me how you are",
      "good day to you friend" },
    { "that sounds important tell me more about that feeling",
      "i am only a table of counts but i am listening",
      "tell me more about why you feel that way",
      "feelings are hard even for programs made of counts",
      "i hear you tell me more" },
    { "i am a very small program made of counts",
      "my whole brain is a table that counts words",
      "i learn by counting the words people say to me",
      "nobody wrote my answers they condensed out of examples",
      "i am what this chapter looks like when it talks" },
    { "goodbye friend come back soon",
      "see you later it was nice counting your words",
      "bye bye my counts will remember you",
      "take care and come talk to me again",
      "goodbye i will keep your words in my table" },
};

/* ------------------------------------------------------------------ */
/* Shared vocabulary                                                   */
/* ------------------------------------------------------------------ */

static char vocab[MAXV][MAXW];
static int nv = 0;

static int word_id(const char *w)
{
    for (int i = 0; i < nv; i++)
        if (strcmp(vocab[i], w) == 0)
            return i;
    if (nv == MAXV)
        return -1;
    snprintf(vocab[nv], MAXW, "%s", w);
    return nv++;
}

/* lowercase a line and split it into known-or-new word ids */
static int tokenize(const char *line, int ids[MAXT])
{
    char w[MAXW];
    int n = 0, len = 0;
    for (const char *p = line;; p++) {
        if (isalpha((unsigned char)*p)) {
            if (len < MAXW - 1)
                w[len++] = (char)tolower((unsigned char)*p);
        } else if (len > 0) {
            w[len] = '\0';
            len = 0;
            int id = word_id(w);
            if (id >= 0 && n < MAXT)
                ids[n++] = id;
        }
        if (*p == '\0')
            break;
    }
    return n;
}

/* ------------------------------------------------------------------ */
/* Part 1 — naive Bayes intent classifier (Play 1, multi-class)        */
/* ------------------------------------------------------------------ */

static int wc[NINT][MAXV]; /* wc[i][w]: count of word w in intent i   */
static int wtot[NINT];     /* total words seen per intent             */
static int ndocs[NINT];    /* training sentences per intent           */

static void bayes_learn(int intent, const int *ids, int n)
{
    for (int k = 0; k < n; k++) {
        wc[intent][ids[k]]++;
        wtot[intent]++;
    }
    ndocs[intent]++;
}

/* Returns best intent; *conf gets its posterior probability. */
static int bayes_classify(const int *ids, int n, double *conf)
{
    double score[NINT];
    int total_docs = 0;
    for (int i = 0; i < NINT; i++)
        total_docs += ndocs[i];

    for (int i = 0; i < NINT; i++) {
        score[i] = log((double)ndocs[i] / total_docs); /* prior */
        for (int k = 0; k < n; k++)                    /* evidence */
            score[i] += log((wc[i][ids[k]] + 1.0) / (wtot[i] + nv));
    }
    int best = 0;
    for (int i = 1; i < NINT; i++)
        if (score[i] > score[best])
            best = i;
    double denom = 0; /* softmax in log space for a calibrated % */
    for (int i = 0; i < NINT; i++)
        denom += exp(score[i] - score[best]);
    *conf = 1.0 / denom;
    return best;
}

/* ------------------------------------------------------------------ */
/* Part 2 — one Markov chain per intent (Play 3, four times)           */
/* ------------------------------------------------------------------ */

static int bigram[NINT][MAXV][MAXV];

static void markov_learn(int intent, const int *ids, int n)
{
    int prev = S;
    for (int k = 0; k < n; k++) {
        bigram[intent][prev][ids[k]]++;
        prev = ids[k];
    }
    bigram[intent][prev][E]++;
}

static int roll_next(int intent, int cur)
{
    int total = 0;
    for (int b = 0; b < nv; b++)
        total += bigram[intent][cur][b];
    if (total == 0)
        return E;
    int r = rand() % total;
    for (int b = 0; b < nv; b++) {
        r -= bigram[intent][cur][b];
        if (r < 0)
            return b;
    }
    return E;
}

static void say(int intent)
{
    printf("bot> ");
    int cur = S;
    for (int len = 0; len < 20; len++) {
        cur = roll_next(intent, cur);
        if (cur == E)
            break;
        printf(len ? " %s" : "%s", vocab[cur]);
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/* The yardstick                                                       */
/* ------------------------------------------------------------------ */

/* look a word up WITHOUT adding it — so we can ask about words the
 * bot has never met */
static int find_id(const char *w)
{
    for (int i = 0; i < nv; i++)
        if (strcmp(vocab[i], w) == 0)
            return i;
    return -1;
}

/* Every chatbot in this course (here, chapter 10's v2, chapter 11's v3)
 * measures itself on the same held-out sentence, with the same ruler:
 * the average surprise -ln P(word | context), lower is better. For
 * this model P is a plain ratio of counts in the feelings chain. */
static void yardstick(void)
{
    static const char *words[] = { "i", "feel", "glad", "today" };
    printf("The yardstick — every version of this bot will be measured\n");
    printf("on the sentence \"i feel glad today\" (never in training):\n\n");
    int prev = S, dead = 0;
    const char *prev_name = "<s>";
    for (int k = 0; k <= 4; k++) {
        const char *wname = k < 4 ? words[k] : "</s>";
        int id = k < 4 ? find_id(words[k]) : E;
        int cnt = 0, total = 0;
        if (prev >= 0) {
            for (int b = 0; b < nv; b++)
                total += bigram[1][prev][b];
            if (id >= 0)
                cnt = bigram[1][prev][id];
        }
        printf("  P(%s | %s)  = %d/%d%s\n", wname, prev_name, cnt, total,
               id < 0 ? "   <- \"glad\" is not even in the vocabulary"
                      : cnt == 0 ? "   <- count zero" : "");
        if (cnt == 0)
            dead = 1;
        prev = id;
        prev_name = wname;
    }
    printf("\n  loss per word: INFINITE%s\n",
           dead ? " (any zero is fatal: -ln 0)" : "");
    printf("  Remember this number. Chapter 10's v2 scores ~2 per word\n");
    printf("  on the same sentence — finite, where counting is infinitely\n");
    printf("  surprised — by a mechanism counting cannot reach.\n\n");
}

/* ------------------------------------------------------------------ */
/* The deterministic shell                                             */
/* ------------------------------------------------------------------ */

int main(void)
{
    srand((unsigned)time(NULL));
    word_id("<s>");
    word_id("</s>");

    /* training = counting, twice over */
    int ids[MAXT];
    for (int i = 0; i < NINT; i++) {
        for (int j = 0; j < 6; j++) {
            int n = tokenize(train[i][j], ids);
            bayes_learn(i, ids, n);
        }
        for (int j = 0; j < 5; j++) {
            int n = tokenize(replies[i][j], ids);
            markov_learn(i, ids, n);
        }
    }

    yardstick();

    printf("A chatbot made of counts. It classifies what you said\n");
    printf("(Bayes), rolls a reply word by word (Markov), and folds\n");
    printf("your words back into its counts as you talk. Say bye to\n");
    printf("leave. Trained on %d sentences; vocabulary: %d words.\n\n",
           NINT * 11, nv - 2);

    char line[512];
    for (;;) {
        printf("you> ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            printf("\n");
            break;
        }
        int n = tokenize(line, ids);
        if (n == 0)
            continue;

        double conf;
        int intent = bayes_classify(ids, n, &conf);
        printf("     [bayes: %s, %.0f%% sure]\n",
               intent_name[intent], conf * 100);

        say(intent);

        /* learning while talking: your sentence joins the reply chain
         * (and the classifier's counts) for the intent it matched —
         * keep chatting and the bot starts to phrase things like you */
        markov_learn(intent, ids, n);
        bayes_learn(intent, ids, n);

        if (intent == 3) /* farewell */
            break;
    }
    return 0;
}
