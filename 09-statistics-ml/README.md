[Index](../README.md) | Previous: [08 Networks & the Web](../08-internet/README.md) | Next: [10 Neural Networks](../10-deep-learning/README.md)

# Chapter 9 — Programs that are trained, not written

Everything before this chapter is *deterministic*: humans state rules,
machines follow them. This chapter is the paradigm break: state **examples**,
and let the machine find the rules. Two roots, two centuries apart:

- **Bayes (1763):** how to update belief from evidence —
  `P(hypothesis | data) ∝ P(data | hypothesis) · P(hypothesis)`.
  If you can count, you can learn.
- **Rosenblatt (1958):** the perceptron — a single artificial neuron whose
  weights are *adjusted by its own mistakes*. The New York Times reported
  the Navy expected it to "walk, talk, see, write, reproduce itself and be
  conscious of its existence." (1958!)

Then the famous speed bump: Minsky & Papert's *Perceptrons* (1969) proved a
single neuron can never learn XOR — a function you built from NANDs in
chapter 3 — and funding froze for a decade. The fix (layers + backprop) is
chapter 10. Markov had already shown in 1913, counting letter pairs in
*Eugene Onegin*, that language yields to probability — the oldest ancestor
of the language models in chapter 11.

### The high-school bridge

Everything here is counting and the multiplication rule for probabilities.
`P(A and B) = P(A)·P(B|A)` rearranged twice gives Bayes' theorem; take
logarithms (so products become sums) and you have the spam filter below.
The perceptron is even simpler: a weighted sum, like a grade average, and
a threshold.

## Learning from data, explained

### Probability: counting your uncertainty

A probability is a number between 0 and 1 attached to a statement,
measuring how strongly the evidence supports it — 0 for impossible, 1
for certain, 0.5 for a coin flip. When outcomes are countable and
equally likely, it's a fraction: 4 kings in 52 cards, P(king) = 4/52.
The machinery of this chapter needs only two rules. **Conditional
probability**: `P(A|B)` — "the probability of A *given that* B is known
to have happened" — is a probability recomputed in a shrunken world
where only the B-cases remain. The probability a card is a king is
4/52, but *given that it's a face card*, it's 4/12: new information
shrinks the denominator. **The multiplication rule**: the chance of A
and B both happening is `P(A and B) = P(B) · P(A|B)` — first B has to
happen, then A given that it did.

### Bayes' theorem: the rule for changing your mind

Write the multiplication rule twice — once in each order —
and the two must be equal, since "A and B" is "B and A":

> P(A|B) · P(B) = P(B|A) · P(A), so **P(A|B) = P(B|A) · P(A) / P(B)**.

One line of algebra, and yet it answers the question all of inference
lives on. Notice what it does: it **swaps the direction of the
conditional**. The world gives you one direction cheaply — *if* a
message is spam, how often does the word "free" appear? Just count,
in mail you've already labeled. But the question you need answered at
delivery time points the other way: given that "free" appears, *is this
spam?* Bayes' theorem is the bridge from the direction you can measure
to the direction you must decide.

Do it once with real numbers. Suppose in your mail history 40% of
messages are spam; the word "free" occurs in 60% of spam and 8% of
legitimate mail. A new message contains "free." Imagine 1000 past
messages: 400 spam, of which 60% — **240** — say "free"; 600 legitimate,
of which 8% — **48** — say "free." So of the 288 messages that say
"free," 240 are spam: P(spam | "free") = 240/288 ≈ **83%**. That whole
calculation *is* Bayes' theorem (the imaginary-thousand table is just
the formula with the arithmetic laid flat). Each prior belief —
40% — got **updated** by evidence into a posterior — 83% — and the next
word in the message can update *that*, treating 83% as the new prior.
Belief becomes a running total that evidence pushes up and down. Two
more pieces complete the spam filter: multiply the updates of all the
message's words as if the words were independent (false, but close
enough — the "naive" in *naive Bayes*), and take logarithms so the long
product becomes a sum that doesn't underflow. That filter — counting
plus a 1763 identity — guarded the world's inboxes for a decade.

Stand back and see the paradigm shift. Nobody wrote rules about
Viagra or Nigerian princes. The *program* is ten generic lines; the
*behavior* comes from counts extracted from data, and retraining on
next month's mail changes the behavior without changing a line. The
rules were **learned**. Everything before this chapter was humans
stating rules; everything after it is this.

### The perceptron: learning by being wrong

Bayes learns by counting. Rosenblatt's perceptron (1958) learns by
**error correction**, and its scheme — tiny, almost insultingly
simple — is the ancestor of how GPT is trained.

A perceptron makes a yes/no decision from numeric inputs, exactly like
a committee with weighted votes. Each input `xᵢ` (say, 25 pixels of a
tiny image, each 0 or 1) has a **weight** `wᵢ` — its say in the
decision, positive weights voting *yes*, negative voting *no*. Compute
the weighted sum `w₁x₁ + … + w₂₅x₂₅ + b` (the extra `b`, the **bias**,
sets how high the bar is); if positive, output *yes*, else *no*. That's
the whole machine. The weights are the knowledge — and they start as
**random garbage**.

Now training. Show it an example whose true answer you know, and apply
one rule:

> **If the output was correct, change nothing. If it said *no* when the
> truth was *yes*, raise the weight of every input that was active. If
> it said *yes* when truth was *no*, lower them.**

That's the entire algorithm. Each mistake nudges the voting power of
exactly the inputs that participated in the mistake, in the direction
that would have reduced it. Intuition: pixels that keep showing up in
X-images accumulate positive weight, pixels characteristic of O-images
accumulate negative weight, and pixels common to both get pushed both
ways and stay near zero — *automatically discovering which pixels
matter*. Rosenblatt proved a theorem, too: if any set of weights can
separate the two classes, this rule **will find one** in finitely many
mistakes. Run Play 2 and watch the error count hit zero; it ends by
printing the weights as the 5×5 grid they secretly are — the ghost of
an X the machine was never shown.

The fine print in that theorem — *if any set of weights can* — is where
the story turns. A weighted-sum-plus-threshold draws a single straight
line through input space and calls one side yes, the other no. XOR
(chapter 1's table: yes when the two inputs *differ*) puts its yes-cases
diagonal from each other — no straight line separates them, ever.
That's Minsky & Papert's 1969 observation; it froze funding for a
decade, and its cure — stack the neurons in layers, train with
calculus — is chapter 10.

### Markov's hint, for later

One more 1913 thread to carry forward. Markov counted letter pairs in
Pushkin's *Eugene Onegin* and showed that language is statistically
regular: after a consonant, a vowel is far more likely, and a model that
knows only "the current letter" predicts the next one far better than
chance. Chain such predictions and you can *generate* plausible text —
Shannon plays exactly this game in his 1948 paper (chapter 4), watching
longer contexts produce eerier English. A model that predicts the next
symbol from context: hold that thought for chapter 11, where the context
grows to thousands of words and the counting is replaced by chapter 10's
networks.

## Play 1 — a 1763 theorem filters spam

```bash
cd play
gcc -Wall -O2 -o naive_bayes naive_bayes.c -lm && ./naive_bayes
```

Six training messages, word counting, Bayes' rule — and it classifies
new messages with calibrated confidence. In C (chapter 6) the model's
nature is undisguised: the whole "vocabulary" is an array of words
with two integer counts each, and training is walking strings and
incrementing integers — learning, at this scale, is bookkeeping. Add
your own training lines, and try to fool it. This exact method
guarded inboxes for a decade.

## Play 2 — one neuron learns to read

```bash
gcc -Wall -O2 -o perceptron perceptron.c && ./perceptron
```

A perceptron with 25 inputs (the pixels of a noisy 5×5 image) learns
to tell X from O. Watch the error count fall per epoch — the weights
start random and end up *being* the knowledge. Nobody wrote an
X-detector; it condensed out of examples. And C makes the model's
true size undisguisable: the entire "brain" is `double weights[25];
double bias;` — 26 numbers, printed at the end as the 5×5 template
grid they secretly are. (That stays true when 26 becomes 175 billion
in chapter 11.) Things to try:

- Add a third letter. One neuron can't do three classes — you'll need
  one neuron per letter voting (do it! ~20 lines of C).
- Try teaching it XOR of two inputs and watch it fail forever —
  Minsky & Papert, reproduced on your laptop.
- Raise the noise from 2 flips to 6 and find the neuron's breaking
  point.

## The groundbreaking works

- **Bayes, "An Essay towards solving a Problem in the Doctrine of
  Chances" (1763)** —
  [bayes/bayes-1763-essay-doctrine-of-chances.pdf](bayes/bayes-1763-essay-doctrine-of-chances.pdf)
  (published posthumously by his friend Richard Price; also
  [at the Royal Society](https://royalsocietypublishing.org/doi/10.1098/rstl.1763.0053)).
- **Rosenblatt, "The Perceptron: A Probabilistic Model for Information
  Storage and Organization in the Brain" (1958)** —
  [rosenblatt/rosenblatt-1958-the-perceptron.pdf](rosenblatt/rosenblatt-1958-the-perceptron.pdf).
- **James, Witten, Hastie & Tibshirani, *An Introduction to Statistical
  Learning*** —
  [local PDF](james-witten-hastie-tibshirani/james-et-al-introduction-to-statistical-learning-islr.pdf)
  (newer editions free at [statlearning.com](https://www.statlearning.com/)) —
  the modern textbook when you want the full field.
- **Hastie, Tibshirani & Friedman, *The Elements of Statistical
  Learning*** — the advanced sibling,
  [free from the authors](https://hastie.su.domains/ElemStatLearn/)
  (their site requires a human-verification click, so it isn't mirrored here).

## Going deeper

- 🎬 [StatQuest](https://www.youtube.com/@statquest) — every ML concept,
  gently and rigorously.
- 🎬 [3Blue1Brown](https://www.3blue1brown.com/) — Bayes' theorem,
  visually.
- 💰 [Andrew Ng's Machine Learning Specialization](https://www.coursera.org/specializations/machine-learning-introduction) —
  the classic on-ramp course.
- 📖 Minsky & Papert, *Perceptrons* (1969) — the beautiful, notorious
  obstacle.

**Next:** [Chapter 10 — Neural networks](../10-deep-learning/), where
layers and backpropagation fix the perceptron's blindness, and your
laptop learns to read letters and recognize animals.
