/*
 * chatbot_v3.c — the chatbot's final C upgrade: attention.
 *
 * The lineage, now complete:
 *   v1 (ch 9)  counted word pairs            — forgot all but one word
 *   v2 (ch 10) learned word vectors          — meaning, tiny window
 *   v3 (ch 11) every word attends to every   — the context problem,
 *              earlier word                    dissolved
 *
 * This is a genuine decoder-only transformer — the GPT recipe — at
 * microscope scale, in pure C with libc + libm only:
 *
 *   token embeddings + position embeddings
 *   one attention head  (query · key -> softmax -> weighted values)
 *   residual connections and a 2-layer MLP
 *   trained end to end with hand-written backprop and Adam
 *
 * The program counts its own parameters at startup (about ten
 * thousand, depending on vocabulary). GPT-3 is this file times
 * eighteen million, plus the industry machinery the README's final
 * section describes.
 *
 * Because the backward pass is hand-derived, act 0 makes the program
 * check its own calculus: every printed gradient is compared against
 * a brute-force numerical slope before training is allowed to start.
 *
 *   gcc -Wall -Wextra -O2 -o chatbot_v3 chatbot_v3.c -lm && ./chatbot_v3
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAXV 160 /* vocabulary capacity                    */
#define MAXW 24
#define MAXT 64
#define T 12   /* context window (tokens)                 */
#define DM 24 /* model width: every token is DM numbers  */
#define HID 96 /* MLP hidden width (4 x DM, as in GPT)    */
#define EPOCHS 250
#define S 0
#define E 1

/* Same corpus as chatbot_v2 — and the same held-out sentence:
 * "i feel glad today" is nowhere below. */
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
static double frand(void) { return rand() / (double)RAND_MAX - 0.5; }

/* ------------------------------------------------------------------ */
/* Parameters, their gradients, and their Adam state.                  */
/* ------------------------------------------------------------------ */
static double TE[MAXV][DM], PE[T][DM];              /* embeddings     */
static double Wq[DM][DM], Wk[DM][DM], Wv[DM][DM];   /* attention      */
static double Wo[DM][DM];
static double W1[DM][HID], b1[HID];                 /* MLP            */
static double W2[HID][DM], b2[DM];
/* No separate output matrix: the score of word w is y . TE[w] — the
 * same point that names a word on the way IN names it on the way
 * OUT ("weight tying", exactly as in GPT-2). One geometry for both
 * jobs is what lets knowledge about "happy" transfer to "glad". */

static double gTE[MAXV][DM], gPE[T][DM], gWq[DM][DM], gWk[DM][DM],
    gWv[DM][DM], gWo[DM][DM], gW1[DM][HID], gb1[HID], gW2[HID][DM],
    gb2[DM];

struct tensor {
    const char *name;
    double *w, *g;
    double *m, *v; /* Adam moments */
    int n;
};
#define NT 10
static double adam_m[NT][MAXV * DM > DM * MAXV ? MAXV * DM : DM * MAXV];
static double adam_v[NT][MAXV * DM > DM * MAXV ? MAXV * DM : DM * MAXV];
static struct tensor tensors[NT];

static void register_tensors(void)
{
    struct { const char *name; double *w, *g; int n; } defs[NT] = {
        { "TE",   (double *)TE,   (double *)gTE,   MAXV * DM },
        { "PE",   (double *)PE,   (double *)gPE,   T * DM },
        { "Wq",   (double *)Wq,   (double *)gWq,   DM * DM },
        { "Wk",   (double *)Wk,   (double *)gWk,   DM * DM },
        { "Wv",   (double *)Wv,   (double *)gWv,   DM * DM },
        { "Wo",   (double *)Wo,   (double *)gWo,   DM * DM },
        { "W1",   (double *)W1,   (double *)gW1,   DM * HID },
        { "b1",   b1,             gb1,             HID },
        { "W2",   (double *)W2,   (double *)gW2,   HID * DM },
        { "b2",   b2,             gb2,             DM },
    };
    for (int i = 0; i < NT; i++) {
        tensors[i].name = defs[i].name;
        tensors[i].w = defs[i].w;
        tensors[i].g = defs[i].g;
        tensors[i].m = adam_m[i];
        tensors[i].v = adam_v[i];
        tensors[i].n = defs[i].n;
    }
}

static void zero_grads(void)
{
    for (int i = 0; i < NT; i++)
        memset(tensors[i].g, 0, tensors[i].n * sizeof(double));
}

static int adam_t = 0;
static void adam_step(double lr)
{
    const double B1 = 0.9, B2 = 0.999, EPS = 1e-8;
    adam_t++;
    /* clip the global gradient norm — the seatbelt of every real run */
    double norm = 0;
    for (int i = 0; i < NT; i++)
        for (int j = 0; j < tensors[i].n; j++)
            norm += tensors[i].g[j] * tensors[i].g[j];
    norm = sqrt(norm);
    double scale = norm > 1.0 ? 1.0 / norm : 1.0;

    double mcorr = 1.0 / (1 - pow(B1, adam_t)); /* bias corrections,  */
    double vcorr = 1.0 / (1 - pow(B2, adam_t)); /* once per step      */
    for (int i = 0; i < NT; i++) {
        struct tensor *t = &tensors[i];
        for (int j = 0; j < t->n; j++) {
            double g = t->g[j] * scale;
            t->m[j] = B1 * t->m[j] + (1 - B1) * g;
            t->v[j] = B2 * t->v[j] + (1 - B2) * g * g;
            t->w[j] -= lr * (t->m[j] * mcorr) /
                           (sqrt(t->v[j] * vcorr) + EPS) +
                       lr * 0.02 * t->w[j]; /* weight decay: a mild
                       tax on big weights; discourages memorizing
                       each sentence its own private way */
        }
    }
}

static int word_id(const char *w)
{
    for (int i = 0; i < nv; i++)
        if (strcmp(vocab[i], w) == 0)
            return i;
    if (nv == MAXV)
        return -1;
    snprintf(vocab[nv], MAXW, "%s", w);
    for (int d = 0; d < DM; d++)
        TE[nv][d] = 0.1 * frand();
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
/* Forward pass caches (one sequence at a time, length L <= T)         */
/* ------------------------------------------------------------------ */
static double x[T][DM];   /* token + position embedding               */
static double q[T][DM], k[T][DM], vv[T][DM];
static double att[T][T];  /* att[i][j]: how much token i listens to j */
static double ao[T][DM];  /* attention output (weighted values)       */
static double h[T][DM];   /* after residual 1                         */
static double m1[T][HID]; /* MLP hidden (relu)                        */
static double y[T][DM];   /* after residual 2                         */
static double prb[T][MAXV];

/* Runs the transformer on tokens t[0..L-1]; fills every cache and
 * returns the mean next-token loss against targets t[1..L-1] + </s>. */
static double forward_seq(const int *t, int L)
{
    for (int i = 0; i < L; i++)
        for (int d = 0; d < DM; d++)
            x[i][d] = TE[t[i]][d] + PE[i][d];

    /* every token asks (q), advertises (k), offers (v) */
    for (int i = 0; i < L; i++)
        for (int c = 0; c < DM; c++) {
            double sq = 0, sk = 0, sv = 0;
            for (int r = 0; r < DM; r++) {
                sq += x[i][r] * Wq[r][c];
                sk += x[i][r] * Wk[r][c];
                sv += x[i][r] * Wv[r][c];
            }
            q[i][c] = sq;
            k[i][c] = sk;
            vv[i][c] = sv;
        }

    /* ATTENTION: scores = q·k (past only), softmax, average the v's.
     * These ~15 lines are the 2017 revolution. */
    for (int i = 0; i < L; i++) {
        double mx = -1e30;
        for (int j = 0; j <= i; j++) {
            double s = 0;
            for (int d = 0; d < DM; d++)
                s += q[i][d] * k[j][d];
            att[i][j] = s / sqrt((double)DM);
            if (att[i][j] > mx)
                mx = att[i][j];
        }
        double sum = 0;
        for (int j = 0; j <= i; j++) {
            att[i][j] = exp(att[i][j] - mx);
            sum += att[i][j];
        }
        for (int j = 0; j <= i; j++)
            att[i][j] /= sum;
        for (int d = 0; d < DM; d++) {
            double s = 0;
            for (int j = 0; j <= i; j++)
                s += att[i][j] * vv[j][d];
            ao[i][d] = s;
        }
    }

    /* project, add back (residual), then the MLP, add back again.
     * Compile with -DNO_ATTN to sever the attention path (forward
     * AND backward stay consistent) and measure what it was worth. */
    for (int i = 0; i < L; i++) {
        for (int c = 0; c < DM; c++) {
#ifdef NO_ATTN
            h[i][c] = x[i][c];
#else
            double s = 0;
            for (int r = 0; r < DM; r++)
                s += ao[i][r] * Wo[r][c];
            h[i][c] = x[i][c] + s;
#endif
        }
        for (int c = 0; c < HID; c++) {
            double s = b1[c];
            for (int r = 0; r < DM; r++)
                s += h[i][r] * W1[r][c];
            m1[i][c] = tanh(s); /* GPT uses gelu; tanh is its
                                   smooth schoolroom cousin */
        }
        for (int c = 0; c < DM; c++) {
            double s = b2[c];
            for (int r = 0; r < HID; r++)
                s += m1[i][r] * W2[r][c];
            y[i][c] = h[i][c] + s;
        }
    }

    /* scores for every vocabulary word, softmaxed per position */
    double loss = 0;
    for (int i = 0; i < L; i++) {
        double mx = -1e30, z[MAXV];
        for (int w = 0; w < nv; w++) {
            double s = 0;
            for (int d = 0; d < DM; d++)
                s += y[i][d] * TE[w][d]; /* tied: score = y . TE[w] */
            z[w] = s;
            if (s > mx)
                mx = s;
        }
        double sum = 0;
        for (int w = 0; w < nv; w++) {
            prb[i][w] = exp(z[w] - mx);
            sum += prb[i][w];
        }
        for (int w = 0; w < nv; w++)
            prb[i][w] /= sum;
        int target = (i < L - 1) ? t[i + 1] : E;
        loss += -log(prb[i][target] + 1e-12);
    }
    return loss / L;
}

/* The hand-written backward pass: chapter 10's chain rule, walked
 * backwards through everything forward_seq did, attention included.
 * Accumulates into the g* arrays (call zero_grads() first). */
static void backward_seq(const int *t, int L)
{
    static double dy[T][DM], dh[T][DM], dx[T][DM], dao[T][DM];
    static double dq[T][DM], dk[T][DM], dvv[T][DM];
    memset(dy, 0, sizeof dy);
    memset(dh, 0, sizeof dh);
    memset(dx, 0, sizeof dx);
    memset(dao, 0, sizeof dao);
    memset(dq, 0, sizeof dq);
    memset(dk, 0, sizeof dk);
    memset(dvv, 0, sizeof dvv);

    /* through the softmax + loss: slope = probability - truth */
    for (int i = 0; i < L; i++) {
        int target = (i < L - 1) ? t[i + 1] : E;
        for (int w = 0; w < nv; w++) {
            double dz = (prb[i][w] - (w == target ? 1.0 : 0.0)) / L;
            for (int d = 0; d < DM; d++) {
                gTE[w][d] += y[i][d] * dz; /* tied weights: the  */
                dy[i][d] += TE[w][d] * dz; /* embedding learns   */
            }                              /* from both ends     */
        }
    }

    for (int i = 0; i < L; i++) {
        /* residual 2: y = h + mlp(h) */
        double dm2[DM], dm1[HID];
        for (int c = 0; c < DM; c++) {
            dm2[c] = dy[i][c];
            dh[i][c] += dy[i][c];
        }
        for (int r = 0; r < HID; r++) {
            double s = 0;
            for (int c = 0; c < DM; c++) {
                gW2[r][c] += m1[i][r] * dm2[c];
                s += W2[r][c] * dm2[c];
            }
            dm1[r] = s * (1 - m1[i][r] * m1[i][r]); /* tanh' */
        }
        for (int c = 0; c < DM; c++)
            gb2[c] += dm2[c];
        for (int r = 0; r < DM; r++) {
            double s = 0;
            for (int c = 0; c < HID; c++) {
                gW1[r][c] += h[i][r] * dm1[c];
                s += W1[r][c] * dm1[c];
            }
            dh[i][r] += s;
        }
        for (int c = 0; c < HID; c++)
            gb1[c] += dm1[c];

        /* residual 1: h = x + Wo(ao) */
        for (int c = 0; c < DM; c++)
            dx[i][c] += dh[i][c];
#ifndef NO_ATTN
        for (int r = 0; r < DM; r++) {
            double s = 0;
            for (int c = 0; c < DM; c++) {
                gWo[r][c] += ao[i][r] * dh[i][c];
                s += Wo[r][c] * dh[i][c];
            }
            dao[i][r] = s;
        }
#endif
    }

    /* through the attention itself */
#ifndef NO_ATTN
    for (int i = 0; i < L; i++) {
        double da[T], ds[T];
        for (int j = 0; j <= i; j++) {
            double s = 0;
            for (int d = 0; d < DM; d++) {
                dvv[j][d] += att[i][j] * dao[i][d];
                s += dao[i][d] * vv[j][d];
            }
            da[j] = s;
        }
        double dot = 0; /* softmax backward */
        for (int j = 0; j <= i; j++)
            dot += att[i][j] * da[j];
        for (int j = 0; j <= i; j++) {
            ds[j] = att[i][j] * (da[j] - dot) / sqrt((double)DM);
            for (int d = 0; d < DM; d++) {
                dq[i][d] += ds[j] * k[j][d];
                dk[j][d] += ds[j] * q[i][d];
            }
        }
    }
#endif

    /* through the three projections, into the embeddings */
    for (int i = 0; i < L; i++) {
        for (int r = 0; r < DM; r++) {
            double s = 0;
            for (int c = 0; c < DM; c++) {
                gWq[r][c] += x[i][r] * dq[i][c];
                gWk[r][c] += x[i][r] * dk[i][c];
                gWv[r][c] += x[i][r] * dvv[i][c];
                s += Wq[r][c] * dq[i][c] + Wk[r][c] * dk[i][c] +
                     Wv[r][c] * dvv[i][c];
            }
            dx[i][r] += s;
        }
        for (int d = 0; d < DM; d++) {
            gTE[t[i]][d] += dx[i][d];
            gPE[i][d] += dx[i][d];
        }
    }
}

/* ------------------------------------------------------------------ */
/* Act 0: the program checks its own calculus                          */
/* ------------------------------------------------------------------ */
static double gradient_check(const int *t, int L)
{
    zero_grads();
    forward_seq(t, L);
    backward_seq(t, L);
    double worst = 0;
    for (int probe = 0; probe < 24; probe++) {
        struct tensor *tn = &tensors[probe % NT];
        int j = rand() % tn->n;
        double save = tn->w[j], eps = 1e-5;
        tn->w[j] = save + eps;
        double lp = forward_seq(t, L);
        tn->w[j] = save - eps;
        double lm = forward_seq(t, L);
        tn->w[j] = save;
        double numeric = (lp - lm) / (2 * eps);
        double analytic = tn->g[j];
        if (fabs(numeric) < 1e-6 && fabs(analytic) < 1e-6)
            continue; /* a true zero both ways: agreeing, just noisy */
        double rel = fabs(numeric - analytic) /
                     (fabs(numeric) + fabs(analytic) + 1e-10);
        if (rel > worst)
            worst = rel;
    }
    return worst;
}

/* ------------------------------------------------------------------ */
/* Generation                                                          */
/* ------------------------------------------------------------------ */
static int sample_last(int L)
{
    double r = rand() / (double)RAND_MAX, acc = 0;
    for (int w = 0; w < nv; w++) {
        acc += prb[L - 1][w];
        if (r <= acc)
            return w;
    }
    return E;
}

static void say(const int *seed, int ns)
{
    printf("bot> ");
    /* attempt 1: seeded with your words; attempt 2: fresh start —
     * so a context that predicts "end of sentence" with near
     * certainty doesn't leave the bot mute */
    for (int attempt = 0; attempt < 2; attempt++) {
        int t[T];
        int L = 0;
        t[L++] = S;
        if (attempt == 0)
            for (int i = ns > T - 4 ? ns - (T - 4) : 0; i < ns; i++)
                t[L++] = seed[i];
        int printed = 0;
        for (int step = 0; step < 20; step++) {
            forward_seq(t, L);
            int next = sample_last(L);
            if (next == E) {
                if (printed)
                    break;
                continue;
            }
            printf(printed ? " %s" : "%s", vocab[next]);
            printed++;
            if (L == T) { /* slide the window */
                memmove(t, t + 1, (T - 1) * sizeof(int));
                L--;
            }
            t[L++] = next;
        }
        if (printed)
            break;
    }
    printf("\n");
}

int main(void)
{
    srand((unsigned)time(NULL));
    register_tensors();
    word_id("<s>");
    word_id("</s>");

    static int sent[NSENT][T];
    static int len[NSENT];
    int ids[MAXT];
    for (int s = 0; s < NSENT; s++) {
        int n = tokenize(corpus[s], ids);
        sent[s][0] = S;
        len[s] = 1;
        for (int kk = 0; kk < n && len[s] < T; kk++)
            sent[s][len[s]++] = ids[kk];
    }
    int trained_vocab = nv;

    for (int r = 0; r < DM; r++)
        for (int c = 0; c < DM; c++) {
            Wq[r][c] = 0.15 * frand();
            Wk[r][c] = 0.15 * frand();
            Wv[r][c] = 0.15 * frand();
            Wo[r][c] = 0.15 * frand();
        }
    for (int r = 0; r < DM; r++)
        for (int c = 0; c < HID; c++)
            W1[r][c] = 0.15 * frand();
    for (int r = 0; r < HID; r++)
        for (int c = 0; c < DM; c++)
            W2[r][c] = 0.15 * frand();
    for (int i = 0; i < T; i++)
        for (int d = 0; d < DM; d++)
            PE[i][d] = 0.1 * frand();

    printf("=== Act 0: the program checks its own calculus ===\n\n");
    printf("  The backward pass below was derived by hand (chapter\n");
    printf("  10's chain rule, through attention itself). Before\n");
    printf("  trusting it, compare 24 of its slopes against brute\n");
    printf("  force (nudge the weight, re-run, measure):\n\n");
    double worst = gradient_check(sent[0], len[0]);
    printf("  worst disagreement: %.2e %s\n\n", worst,
           worst < 1e-4 ? "— the calculus holds." : "— BUG, do not trust!");

    printf("=== Act 1: training a transformer on a laptop's C ===\n\n");
    long n_params = (long)trained_vocab * DM + (long)T * DM +
                    4L * DM * DM + (long)DM * HID + HID +
                    (long)HID * DM + DM;
    printf("  %ld parameters (counted, not estimated), %d sentences,\n",
           n_params, NSENT);
    printf("  random-guess loss\n");
    printf("  ln(%d) = %.2f. (GPT-3: 175 billion parameters, half a\n",
           trained_vocab, log((double)trained_vocab));
    printf("  trillion words — same loop, same loss, same nudge.)\n\n");

    int order[NSENT];
    for (int s = 0; s < NSENT; s++)
        order[s] = s;
    for (int ep = 1; ep <= EPOCHS; ep++) {
        for (int s = NSENT - 1; s > 0; s--) { /* shuffle: never let   */
            int j = rand() % (s + 1);         /* the model settle     */
            int tmp = order[s];               /* into an order groove */
            order[s] = order[j];
            order[j] = tmp;
        }
        double total = 0;
        for (int si = 0; si < NSENT; si++) {
            int s = order[si];
            zero_grads();
            total += forward_seq(sent[s], len[s]);
            backward_seq(sent[s], len[s]);
            /* big steps early, small steps once in the valley */
            adam_step(ep < 150 ? 0.003 : 0.001);
        }
        if (ep == 1 || ep % 200 == 0)
            printf("  epoch %4d   loss %.3f\n", ep, total / NSENT);
    }

    printf("\n=== Act 2: watch it attend ===\n\n");
    {
        int demo[MAXT];
        int n = tokenize("you make me glad my friend", demo);
        int t[T];
        t[0] = S;
        for (int i = 0; i < n; i++)
            t[i + 1] = demo[i];
        forward_seq(t, n + 1);
        printf("  Reading \"you make me glad my friend\" — each row:\n");
        printf("  how much that word listened to each earlier word\n");
        printf("  (and to itself: the diagonal)\n");
        printf("  when predicting its successor:\n\n          ");
        for (int j = 0; j <= n; j++)
            printf(" %6.6s", j == 0 ? "<s>" : vocab[t[j]]);
        printf("\n");
        for (int i = 1; i <= n; i++) {
            printf("  %-8s", vocab[t[i]]);
            for (int j = 0; j <= i; j++)
                printf(" %5.0f%%", att[i][j] * 100);
            printf("\n");
        }
        printf("\n  Nobody wrote these percentages: three matrices,\n");
        printf("  sculpted by backprop, decided who consults whom.\n");
    }

    printf("\n=== Act 3: the held-out sentence, one last time ===\n\n");
    {
        int t[4] = { S, word_id("i"), word_id("feel"), word_id("glad") };
        forward_seq(t, 4);
        printf("  \"i feel glad today\" is still not in the corpus, so\n");
        printf("  chapter 9's counts say 0, forever. This model's top\n");
        printf("  guesses after \"i feel glad\":\n\n");
        int used[3] = { -1, -1, -1 };
        for (int kk = 0; kk < 3; kk++) {
            int best = -1;
            double bs = -1;
            for (int w = 2; w < nv; w++) {
                if (w == used[0] || w == used[1])
                    continue;
                if (prb[3][w] > bs) {
                    bs = prb[3][w];
                    best = w;
                }
            }
            used[kk] = best;
            printf("    %-10s %4.0f%%\n", vocab[best], bs * 100);
        }
        printf("\n  P(today | i feel glad) = %.0f%%  — transferred from\n",
               prb[3][word_id("today")] * 100);
        printf("  \"happy\" and \"sad\" through shared geometry (v2's\n");
        printf("  trick, built in via the tied embeddings), while\n");
        printf("  attention reads the WHOLE prefix, not a 2-word\n");
        printf("  peephole. (Rarely, a training run carves \"glad\" a\n");
        printf("  private niche instead — that's overfitting's tail;\n");
        printf("  45 sentences is a very small planet to learn on.)\n");

        /* the yardstick: same sentence, same ruler, every version */
        int ty[5] = { S, word_id("i"), word_id("feel"),
                      word_id("glad"), word_id("today") };
        double yl = forward_seq(ty, 5);
        printf("\n  The yardstick, one last time — average surprise per\n");
        printf("  word on the whole held-out sentence:\n\n");
        printf("    v1 (chapter 9, counts):    INFINITE\n");
        printf("    v2 (chapter 10, 2-word):   ~2.0\n");
        printf("    v3 (this program):         %.2f\n", yl);
        printf("\n  Honest reading: on a four-word sentence a 2-word\n");
        printf("  window already sees most of what matters, so v3 only\n");
        printf("  hovers around v2 here — some runs beat it, some lose\n");
        printf("  (the seed is the clock). Attention's real payoff is the\n");
        printf("  LONG dependency — scroll up to act 2's matrix and find\n");
        printf("  your run's strongest long-range link, a word consulting\n");
        printf("  one four or five back — and that, no 2-word peephole\n");
        printf("  can ever do, at any training budget.\n");
    }

    printf("\n=== Act 4: talk to it ===\n\n");
    printf("  Same deal as ever — it learns your lines as you type\n");
    printf("  (5 Adam passes each). Say bye to leave. Then go read\n");
    printf("  the README's final section: everything between this\n");
    printf("  program and the chatbot in your browser is scale,\n");
    printf("  data, and RLHF — not a different idea.\n\n");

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

        say(ids, n);

        int t[T];
        int L = 0;
        t[L++] = S;
        for (int kk = n > T - 2 ? n - (T - 2) : 0; kk < n; kk++)
            t[L++] = ids[kk];
        for (int pass = 0; pass < 5; pass++) {
            zero_grads();
            forward_seq(t, L);
            backward_seq(t, L);
            adam_step(0.001);
        }

        if (strstr(line, "bye") || strstr(line, "goodbye"))
            break;
    }
    return 0;
}
