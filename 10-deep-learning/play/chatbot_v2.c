/*
 * chatbot_v2.c — the chatbot's first upgrade: words become vectors.
 *
 * Chapter 9's chatbot was a counting table: "happy" and "glad" were
 * just different rows, so nothing learned about one ever helped the
 * other. This version fixes exactly that failure (item 2 on chapter
 * 9's roadmap) with chapter 10's machinery:
 *
 *   EMBEDDINGS — every word is a learned point in 12-dimensional
 *     space (Bengio 2003's idea, at toy scale). Words used the same
 *     way drift together during training — nobody tells them to.
 *   A NEURAL NETWORK predicts the next word from the two previous
 *     words' embeddings, trained by BACKPROP + GRADIENT DESCENT —
 *     the exact loop of Play 1, pointed at language.
 *
 * The staged experiment: the training corpus deliberately NEVER
 * contains "i feel glad today". A counting model therefore has
 * count(glad -> today) = 0, forever. This model still predicts
 * "today" after "feel glad" — because training pulled "glad" next to
 * "happy" and "sad", which DO continue that way. Evidence flowing
 * between similar words: that is the whole upgrade.
 *
 * Pure C, no libraries beyond libc + libm. 6,247 parameters —
 * the program counts them at startup, so the number can't drift.
 *
 *   gcc -Wall -Wextra -O2 -o chatbot_v2 chatbot_v2.c -lm && ./chatbot_v2
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAXV 200 /* vocabulary capacity (trained + words you teach it) */
#define MAXW 24
#define MAXT 64
#define D 12    /* embedding dimensions: each word is D numbers  */
#define H 40    /* hidden neurons                                */
#define CTX 2   /* how many previous words the model sees        */
#define EPOCHS 400
#define S 0 /* <s>  */
#define E 1 /* </s> */

/* ------------------------------------------------------------------ */
/* The corpus. Note what is NOT here: "i feel glad today".            */
/* ------------------------------------------------------------------ */
static const char *corpus[] = {
    "hello there friend how are you today",
    "hi there friend good to see you",
    "good morning friend i am glad to see you",
    "hello hello how are you feeling today",
    "i feel happy today",
    "i feel sad today",
    "i feel tired today",
    "i feel worried today",
    "i am happy about this",
    "i am glad about this",
    "i am sad about this",
    "i am tired of this",
    "you make me happy my friend",
    "you make me glad my friend",
    "that makes me sad my friend",
    "that makes me angry my friend",
    "tell me more about that feeling",
    "tell me more about your day",
    "tell me about your name",
    "what is your name",
    "what is your favorite word",
    "who made you and why",
    "how does your brain work",
    "my brain is a table of numbers",
    "my brain is a pile of weights",
    "i learn from the words you say to me",
    "i learn from every sentence you give me",
    "nobody wrote my answers",
    "my answers condensed out of examples",
    "i am a small program made of numbers",
    "i am a very small model of language",
    "words are vectors in my head",
    "every word i know is a point in space",
    "goodbye friend come back soon",
    "goodbye friend see you tomorrow",
    "bye bye my friend sleep well",
    "see you later my friend take care",
    "good night friend sleep well",
    "it was nice talking to you today",
    "it is good to talk to you my friend",
    "do you like to talk to me",
    "i like to talk to you my friend",
    "why do you say that to me",
    "where do your words come from",
    "my words come from you and from training",
};
#define NSENT ((int)(sizeof corpus / sizeof corpus[0]))

/* ------------------------------------------------------------------ */
/* Vocabulary                                                          */
/* ------------------------------------------------------------------ */
static char vocab[MAXV][MAXW];
static int nv = 0;

static double frand(void) { return (rand() / (double)RAND_MAX - 0.5); }

/* ------------------------------------------------------------------ */
/* The model: every number of its "brain", in four arrays.             */
/* ------------------------------------------------------------------ */
static double emb[MAXV][D];        /* the embedding table: THE point  */
static double W1[CTX * D + 1][H];  /* input -> hidden (+1 = bias row) */
static double W2[H + 1][MAXV];     /* hidden -> word scores           */
static int bigram_count[MAXV][MAXV]; /* chapter 9's model, kept around
                                        purely to lose a bet later    */

static int word_id(const char *w)
{
    for (int i = 0; i < nv; i++)
        if (strcmp(vocab[i], w) == 0)
            return i;
    if (nv == MAXV)
        return -1;
    snprintf(vocab[nv], MAXW, "%s", w);
    for (int d = 0; d < D; d++) /* a new word is born at a random point */
        emb[nv][d] = 0.2 * frand();
    for (int h = 0; h <= H; h++)
        W2[h][nv] = 0.02 * frand();
    return nv++;
}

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
/* Forward pass: two context words -> probability of every next word.  */
/* ------------------------------------------------------------------ */
static double x[CTX * D + 1];  /* concatenated context embeddings     */
static double hid[H + 1];      /* hidden activations (tanh)           */
static double prob[MAXV];      /* softmax output                      */

static void forward(int c1, int c2)
{
    for (int d = 0; d < D; d++) {
        x[d] = emb[c1][d];
        x[D + d] = emb[c2][d];
    }
    x[CTX * D] = 1.0; /* bias input */

    for (int h = 0; h < H; h++) {
        double s = 0;
        for (int i = 0; i <= CTX * D; i++)
            s += x[i] * W1[i][h];
        hid[h] = tanh(s);
    }
    hid[H] = 1.0; /* bias neuron */

    double maxz = -1e30;
    double z[MAXV];
    for (int v = 0; v < nv; v++) {
        double s = 0;
        for (int h = 0; h <= H; h++)
            s += hid[h] * W2[h][v];
        z[v] = s;
        if (s > maxz)
            maxz = s;
    }
    double sum = 0;
    for (int v = 0; v < nv; v++) {
        prob[v] = exp(z[v] - maxz);
        sum += prob[v];
    }
    for (int v = 0; v < nv; v++)
        prob[v] /= sum;
}

/* One training step: forward, then backprop the error and nudge every
 * weight downhill — including the EMBEDDINGS themselves, which is how
 * words acquire their positions. Returns the loss (surprise) at this
 * step. The four code regions below are chapter 10's whole religion:
 * forward, loss, backward, nudge. */
static double train_step(int c1, int c2, int target, double lr)
{
    forward(c1, c2);
    double loss = -log(prob[target] + 1e-12);

    /* BACKPROP, layer 3: softmax + cross-entropy has the famous
     * clean slope: (predicted probability - truth) per word. */
    double dz[MAXV];
    for (int v = 0; v < nv; v++)
        dz[v] = prob[v] - (v == target ? 1.0 : 0.0);

    /* BACKPROP, layer 2: through W2 into the hidden neurons */
    double dhid[H];
    for (int h = 0; h < H; h++) {
        double s = 0;
        for (int v = 0; v < nv; v++)
            s += dz[v] * W2[h][v];
        dhid[h] = s * (1.0 - hid[h] * hid[h]); /* tanh' */
    }
    for (int h = 0; h <= H; h++)
        for (int v = 0; v < nv; v++)
            W2[h][v] -= lr * dz[v] * hid[h];

    /* BACKPROP, layer 1: through W1 into the embeddings */
    double dx[CTX * D];
    for (int i = 0; i < CTX * D; i++) {
        double s = 0;
        for (int h = 0; h < H; h++)
            s += dhid[h] * W1[i][h];
        dx[i] = s;
    }
    for (int i = 0; i <= CTX * D; i++)
        for (int h = 0; h < H; h++)
            W1[i][h] -= lr * dhid[h] * x[i];

    /* and the nudge that makes this chapter: the WORDS THEMSELVES
     * move. Every mistake drags the context words' points a little
     * toward wherever they'd have predicted better. */
    for (int d = 0; d < D; d++) {
        emb[c1][d] -= lr * dx[d];
        emb[c2][d] -= lr * dx[D + d];
    }
    return loss;
}

/* ------------------------------------------------------------------ */
/* Tools for the acts                                                  */
/* ------------------------------------------------------------------ */
static double cosine(int a, int b)
{
    double dot = 0, na = 0, nb = 0;
    for (int d = 0; d < D; d++) {
        dot += emb[a][d] * emb[b][d];
        na += emb[a][d] * emb[a][d];
        nb += emb[b][d] * emb[b][d];
    }
    return dot / (sqrt(na) * sqrt(nb) + 1e-12);
}

static void neighbours(const char *w)
{
    int id = word_id(w);
    printf("  nearest to %-8s:", w);
    int used[3] = { -1, -1, -1 };
    for (int k = 0; k < 3; k++) {
        int best = -1;
        double bs = -2;
        for (int v = 2; v < nv; v++) {
            if (v == id || v == used[0] || v == used[1] || v == used[2])
                continue;
            double c = cosine(id, v);
            if (c > bs) {
                bs = c;
                best = v;
            }
        }
        used[k] = best;
        printf("  %s (%.2f)", vocab[best], bs);
    }
    printf("\n");
}

static int sample(void)
{
    double r = rand() / (double)RAND_MAX, acc = 0;
    for (int v = 0; v < nv; v++) {
        acc += prob[v];
        if (r <= acc)
            return v;
    }
    return E;
}

static void say(int c1, int c2)
{
    /* if the seeded context immediately predicts "end of sentence",
     * back off to a fresh start rather than saying nothing */
    int seeds[3][2] = { { c1, c2 }, { S, c2 }, { S, S } };
    printf("bot> ");
    for (int t = 0; t < 3; t++) {
        int a = seeds[t][0], b = seeds[t][1], len = 0;
        for (; len < 20; len++) {
            forward(a, b);
            int next = sample();
            if (next == E)
                break;
            printf(len ? " %s" : "%s", vocab[next]);
            a = b;
            b = next;
        }
        if (len > 0)
            break;
    }
    printf("\n");
}

int main(void)
{
    /* Fixed seed for TRAINING, so the acts below print the same
     * story on every machine (the REPL re-seeds from the clock).
     * Try other seeds: most give the same picture; a rare one
     * overfits and act 3 weakens — chapter 9's exam section, live. */
    srand(42);
    word_id("<s>");
    word_id("</s>");

    /* tokenize corpus once; count bigrams for the bet in act 3 */
    static int sent[NSENT][MAXT];
    static int slen[NSENT];
    for (int s = 0; s < NSENT; s++) {
        slen[s] = tokenize(corpus[s], sent[s]);
        int prev = S;
        for (int k = 0; k < slen[s]; k++) {
            bigram_count[prev][sent[s][k]]++;
            prev = sent[s][k];
        }
        bigram_count[prev][E]++;
    }
    int trained_vocab = nv;
    int n_params = trained_vocab * D + (CTX * D + 1) * H +
                   (H + 1) * trained_vocab;

    for (int i = 0; i <= CTX * D; i++)
        for (int h = 0; h < H; h++)
            W1[i][h] = 0.2 * frand();

    printf("=== Act 1: training — the loss hill, descended ===\n\n");
    printf("  %d sentences, %d-word vocabulary. The model: each word\n",
           NSENT, trained_vocab - 2);
    printf("  is %d learned numbers; a %d-neuron hidden layer reads\n",
           D, H);
    printf("  the two previous words and scores every next word.\n");
    printf("  Total brain: %d parameters, counted, not estimated.\n",
           n_params);
    printf("  Random guessing would score loss = ln(%d) = %.2f.\n\n",
           trained_vocab, log((double)trained_vocab));

    double lr = 0.05;
    for (int ep = 1; ep <= EPOCHS; ep++) {
        double total = 0;
        int count = 0;
        for (int s = 0; s < NSENT; s++) {
            int c1 = S, c2 = S;
            for (int k = 0; k <= slen[s]; k++) {
                int target = (k < slen[s]) ? sent[s][k] : E;
                total += train_step(c1, c2, target, lr);
                count++;
                c1 = c2;
                c2 = target;
            }
        }
        if (ep == 1 || ep % 100 == 0)
            printf("  epoch %3d   loss %.3f\n", ep, total / count);
        lr *= 0.997; /* shrink the step as the valley narrows */
    }

    printf("\n=== Act 2: the map of meaning nobody drew ===\n\n");
    printf("  Each word is now a point in %d-dimensional space. The\n", D);
    printf("  training objective never mentioned meaning — only next-\n");
    printf("  word prediction. Yet:\n\n");
    neighbours("happy");
    neighbours("glad");
    neighbours("goodbye");
    neighbours("brain");
    printf("\n  Words used alike drifted together, because landing near\n");
    printf("  a word that predicts well is itself a way to predict\n");
    printf("  well. (Honest note: 'sad' sits near 'happy' — the space\n");
    printf("  learns grammatical ROLE from usage, not niceness.)\n");

    printf("\n=== Act 3: the sentence that was never there ===\n\n");
    printf("  The corpus never contains \"i feel glad today\".\n");
    printf("  Chapter 9's counting model, asked what follows\n");
    printf("  \"feel glad\":  count(glad -> today) = %d. Mute. Forever.\n",
           bigram_count[word_id("glad")][word_id("today")]);
    forward(word_id("feel"), word_id("glad"));
    printf("  This model, same question — top three guesses:\n\n");
    int used2[3] = { -1, -1, -1 };
    for (int kk = 0; kk < 3; kk++) {
        int best = -1;
        double bs = -1;
        for (int v = 2; v < nv; v++) {
            if (v == used2[0] || v == used2[1])
                continue;
            if (prob[v] > bs) {
                bs = prob[v];
                best = v;
            }
        }
        used2[kk] = best;
        printf("    %-10s %4.0f%%\n", vocab[best], bs * 100);
    }
    printf("\n  P(today | feel glad) = %.0f%%\n",
           prob[word_id("today")] * 100);
    printf("\n  It transferred what it knew about \"happy\" and \"sad\"\n");
    printf("  to \"glad\" — the mechanism, measured directly:\n");
    printf("    cosine(glad, happy) = %+.2f\n",
           cosine(word_id("glad"), word_id("happy")));
    printf("    cosine(glad, sad)   = %+.2f\n",
           cosine(word_id("glad"), word_id("sad")));
    printf("    cosine(glad, brain) = %+.2f   (a stranger, for scale)\n",
           cosine(word_id("glad"), word_id("brain")));
    printf("  The neighbourhood is diffuse (act 2's top-3 list may not\n");
    printf("  even show it), but the pull is real and positive: evidence\n");
    printf("  flowing between similar words — generalization where\n");
    printf("  counting has a zero. This is the upgrade.\n");

    /* the yardstick: same sentence, same ruler, every version */
    {
        int yw[4] = { word_id("i"), word_id("feel"),
                      word_id("glad"), word_id("today") };
        double surprise = 0;
        int c1 = S, c2 = S;
        for (int k = 0; k <= 4; k++) {
            int target = (k < 4) ? yw[k] : E;
            forward(c1, c2);
            surprise += -log(prob[target] + 1e-12);
            c1 = c2;
            c2 = target;
        }
        printf("\n  The yardstick — average surprise per word on the\n");
        printf("  whole held-out sentence (chapter 9's bot: INFINITE,\n");
        printf("  it has zero counts in the chain):\n\n");
        printf("    v2 loss on \"i feel glad today\": %.2f per word\n",
               surprise / 5);
        printf("\n  From infinite to %.2f by learning geometry instead\n",
               surprise / 5);
        printf("  of memorizing pairs. Chapter 11's v3 runs the same\n");
        printf("  ruler — spoiler: on a sentence this short it barely\n");
        printf("  wins. Its real advantage needs room to show.\n");
    }

    printf("\n=== Act 4: talk to it ===\n\n");
    printf("  Replies now come from the network (seeded with your last\n");
    printf("  two words), and it still learns as you type — your lines\n");
    printf("  get %d quick training passes, so new words are born as\n", 30);
    printf("  random points and get sculpted while you chat. The\n");
    printf("  [surprise] figure is the model's loss on YOUR line —\n");
    printf("  watch it fall as it gets used to you. Say bye to leave.\n\n");

    srand((unsigned)time(NULL)); /* fresh dice for the conversation */

    char line[512];
    int ids[MAXT];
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

        /* the model's surprise at your sentence, before learning it */
        double surprise = 0;
        int c1 = S, c2 = S, count = 0;
        for (int k = 0; k <= n; k++) {
            int target = (k < n) ? ids[k] : E;
            forward(c1, c2);
            surprise += -log(prob[target] + 1e-12);
            count++;
            c1 = c2;
            c2 = target;
        }
        printf("     [surprise: %.2f per word]\n", surprise / count);

        say(n >= 2 ? ids[n - 2] : S, ids[n - 1]);

        /* learning while talking, v2 style: gradient steps, not counts */
        for (int pass = 0; pass < 30; pass++) {
            c1 = S;
            c2 = S;
            for (int k = 0; k <= n; k++) {
                int target = (k < n) ? ids[k] : E;
                train_step(c1, c2, target, 0.02);
                c1 = c2;
                c2 = target;
            }
        }

        if (strstr(line, "bye") || strstr(line, "goodbye"))
            break;
    }
    return 0;
}
