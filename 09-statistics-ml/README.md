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

### Turning the world into numbers

One step was quietly skipped, and it's half of all practical machine
learning: before anything can be counted or weighted, **the world has
to become numbers**. The spam filter never sees "a message" — it sees
which vocabulary words occur in it. The perceptron below never sees
"a letter" — it sees 25 numbers, one per pixel, each 0 or 1. These
chosen numbers are called **features**, and choosing them is a human
act with consequences: count *words* and the filter can't tell "free
beer" from "beer free"; feed *pixels* and the perceptron doesn't know
that two neighbouring pixels are neighbours. Whatever the features
throw away, no amount of learning can recover. (A whole era of AI —
roughly the 1990s and 2000s — was experts hand-crafting ever-cleverer
features; one of deep learning's revolutions, in chapter 10, is making
the machine *learn its own features* from raw input.)

And notice what training actually produces. Not rules, not code — **a
block of numbers**. The spam filter's entire knowledge is an array of
words with two integer counts each; the perceptron's is 26 doubles.
The program is a dozen generic lines that read that block; swap the
block, swap the behavior. Keep this picture: when chapter 11 says a
language model "has 175 billion parameters," it means exactly this —
a block of 175 billion learned numbers, read by a comparatively tiny
generic program.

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
the whole machine. The weights are the knowledge — and they start
**knowing nothing** (zeros, in Play 2).

Now training. Show it an example whose true answer you know, and apply
one rule:

> **If the output was correct, change nothing. If it said *no* when the
> truth was *yes*, raise the weight of every input that was active. If
> it said *yes* when truth was *no*, lower them.**

Watch one mistake happen, in full, on a committee of three pixels
(learning step 0.1, weights starting at zero like Play 2's). An X-ish
example arrives — pixels `(1, 0, 1)`, true answer *yes*. The vote:
0·1 + 0·0 + 0·1 + bias 0 = 0, not positive, so the machine says *no*.
Wrong — so every **active** input gets raised by 0.1: weights become
`(0.1, 0, 0.1)`, bias 0.1 (pixel 2 sat out the vote and is left
alone). Now an O-ish example, pixels `(0, 1, 1)`, true answer *no*.
The vote: 0·1 + 0.1·1 + bias 0.1 = 0.2, positive, says *yes* — wrong the
other way, so the active inputs drop by 0.1: weights `(0.1, −0.1, 0)`,
bias 0. Read the final line slowly: pixel 1 (only ever in X) is
positive, pixel 2 (only in O) negative — and pixel 3, which appeared
in *both*, was pushed up and then straight back down to zero. Two
mistakes, and the machine has already sorted the pixels into
X-evidence, O-evidence, and noise. Nobody told it which was which.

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

### The exam must have new questions

Here is the deepest cultural break in the whole paradigm, and it hides
in one detail of Play 2 that's easy to read past: the perceptron is
trained on noisy images, and then tested on **freshly generated noisy
images it has never seen**. Why insist on that? Because a trained
program faces a danger no written program has: **memorizing instead of
learning**. A student who memorizes last year's exam answers scores
perfectly on last year's exam and knows nothing; you find out only by
asking *new* questions. Same here: score a model on its own training
data and you measure its memory; score it on held-out data and you
measure what it actually learned — its **generalization**. The failure
mode even has a name you'll meet everywhere, **overfitting**: a model
with enough capacity to memorize every training example, fitting the
noise instead of the pattern, brilliant in rehearsal and useless on
opening night. Every serious ML result you will ever read is quoted on
held-out data, and now you know why.

And notice what happened to the word "correct." Chapter 7 would call
one wrong answer in 200 a bug to be fixed; Play 2 ends by cranking
the noise until its score slides — 200/200, then 192, 167, 117 — and
every one of those is reported as a *result*, not a failure. That
redefinition —
from **correctness** (provable, binary, chapter 2's world) to
**accuracy** (statistical, measured on new questions) — is the real
price of the paradigm. You give up certainty; you buy behavior nobody
knows how to write by hand. Whether that trade is acceptable depends
on the job — fine for ranking spam, graver for driving cars — and
learning to *measure* the trade honestly is most of practical ML.

### Markov: the counting machine that talks

Everything above *classifies* — spam or ham, X or O. The chapter's
last idea *generates*, and it starts, improbably, in 1913 with Andrei
Markov counting letter pairs in Pushkin's *Eugene Onegin* by hand.
His finding: language is statistically regular — after a consonant, a
vowel is far more likely than another consonant — so the "next
letter" is predictable from the current one, far better than chance.

Turn that observation into a machine with the only two moves this
chapter owns:

- **Training is counting.** Read text; build one table:
  `bigram[a][b]` = how many times word `b` followed word `a`. That
  table is the entire model.
- **Generation is rolling a weighted die.** Start a sentence, look up
  the current word's row, and pick the next word *at random, in
  proportion to the counts* — if "rabbit" followed "the" twice and
  "book" twice, each gets rolled at 2-in-N odds. Append, move, roll
  again; stop when the die lands on "end of sentence."

Two things about that die deserve a pause. First, **sampling, not
choosing the maximum**: always picking the most frequent follower
produces the same sentence forever; rolling in proportion to the
counts produces fresh, plausible variety — and this exact knob (how
boldly to roll) survives all the way to chapter 11, where it's called
*temperature*. Second, and bigger: **the program's output is now
random on purpose.** Run it twice, get different sentences, and
neither is a bug. Determinism — the property this course spent eight
chapters building — was just traded away deliberately, which is why
the same prompt gives a modern chatbot different answers on different
days.

Shannon played this exact game in his 1948 paper (chapter 4), watching
longer contexts produce eerier English. A model that predicts the next
word from context: that *is* chapter 11's job description — the
context will grow from one word to thousands, and the counting table
will be replaced by chapter 10's networks, but the game never changes.
`play/markov_babble.c` builds the 1913 version in 150 lines of C.

## Play 1 — a 1763 theorem filters spam

```bash
cd play
gcc -Wall -Wextra -O2 -o naive_bayes naive_bayes.c -lm && ./naive_bayes
```

Six training messages, word counting, Bayes' rule — and it classifies
new messages with calibrated confidence. In C (chapter 6) the model's
nature is undisguised: the whole "vocabulary" is an array of words
with two integer counts each, and training is walking strings and
incrementing integers — learning, at this scale, is bookkeeping. The
last act takes the close call ("win the project", P_spam = 0.21) and
**itemizes the verdict word by word**: `win` has history 2-spam,
0-ham, so it tips the scale +1.12 toward spam; `the` (0 vs 3) tips
−1.37 back; `project` −1.08 more; sum the tips and the scale reads
HAM. No word is special and no rule was written — the verdict is
counting, added up. Add your own training lines, and try to fool it.
This exact method guarded inboxes for a decade.

## Play 2 — one neuron learns to read

```bash
gcc -Wall -Wextra -O2 -o perceptron perceptron.c && ./perceptron
```

A perceptron with 25 inputs (the pixels of a noisy 5×5 image) learns
to tell X from O. Watch the error count fall per epoch — the weights
start at zero, no opinions at all, and end up *being* the knowledge. Nobody wrote an
X-detector; it condensed out of examples. And C makes the model's
true size undisguisable: the entire "brain" is `double weights[25];
double bias;` — 26 numbers, printed at the end as the 5×5 template
grid they secretly are. (That stays true when 26 becomes 175 billion
in chapter 11.) Note the exam protocol: every score is measured on
**freshly generated noisy images the training never contained** —
new questions, per the generalization section above. And the final
act turns the noise dial from 2 *distinct* flipped pixels to 12 and
prints the score at each setting: 200/200 holds through 6 flips,
then slides gracefully — 192, 167, 117 — where chapter 2's
correctness was a cliff. Degrading *gracefully* under bad input is
the paradigm's compensation for giving up certainty.

Things to try:

- Add a third letter. One neuron can't do three classes — you'll need
  one neuron per letter voting (do it! ~20 lines of C).
- Try teaching it XOR of two inputs and watch it fail forever —
  Minsky & Papert, reproduced on your laptop.
- Before running, predict where the degradation curve crosses 50%:
  X and O disagree on 21 of 25 pixels, so flipping ~10 of those
  erases the evidence — the curve should hit coin-flip territory
  around 13 flips. Extend the loop to 16 flips and check — and watch
  it keep falling *below* 50%: at 16 flips you haven't confused the
  letter, you've mostly *drawn the other one*, and the neuron is
  confidently, correctly reading your accidental forgery.
- `noisy()` insists on *distinct* pixels (the `do…while`). Remove
  that care — flip with replacement — and re-run: the whole curve
  flattens, because duplicate picks un-flip each other and "12
  flipped" quietly becomes ~8. A measurement that mislabels its own
  x-axis is the first bug of experimental science, reproduced in
  two lines.

## Play 3 — 1913: a counting machine babbles

```bash
gcc -Wall -Wextra -O2 -o markov_babble markov_babble.c && ./markov_babble
```

A word-level Markov chain trained on the opening of *Alice in
Wonderland* (1865, public domain). It first shows you the model —
literally prints the table rows for "the" and "down" — then rolls
five sentences. Expect output like *"alice was beginning to an end"*:
**locally plausible, globally drunk**, because every adjacent pair
came from real text but the model remembers exactly one word back.
Run it twice and the sentences differ — your first program whose
randomness is a feature. Things to try: paste in more sentences (more
data visibly helps — then visibly stops helping); change the chain to
remember *two* words back and watch fluency jump while the output
turns into direct quotation — the memorization trap from the
generalization section, live.

## Play 4 — the chatbot: this whole chapter, talking

```bash
gcc -Wall -Wextra -O2 -o chatbot chatbot.c -lm && ./chatbot
```

A chatbot in ~350 lines of pure C, no libraries, built from nothing
but this chapter: **naive Bayes** (Play 1's algorithm, unchanged)
reads your line and decides what *kind* of thing you said — greeting,
feelings, question, farewell — and prints its confidence; a **Markov
chain per kind** (Play 3's algorithm, four times) rolls the reply
word by word; and — the best part — **it learns while you talk**:
every line you type is folded back into the counts, so keep chatting
and the bot's phrasing audibly drifts toward yours. Training and
inference in the same loop, which is more than most "real" systems
do. The architecture deserves a long look, because it is the
architecture of every AI product you have used: *a deterministic
shell* (the REPL — chapters 1 through 8) *around learned behavior*
(the counts — this chapter onward). Also look at what isn't there:
the training sentences at the top of the file are most of the
program. Edit them — give it a new intent, new phrases — and you've
changed the bot without touching an algorithm.

Before the conversation starts, the program lays down a **yardstick**
that chapters 10 and 11 will measure themselves against: the held-out
sentence *"i feel glad today"*, scored by average surprise −ln P per
word. For a counting model the table is brutal — `P(feel | i) = 0/3`,
and "glad" isn't in the vocabulary at all — so the loss is
**infinite**: a single zero count anywhere and the sentence is
impossible, not merely unlikely. The upgrades in the next two
chapters are, concretely, the story of making that number finite and
then driving it down.

A 1966 footnote it deserves: the first famous chatbot, Joseph
Weizenbaum's **ELIZA**, was the *old* paradigm in a chatbot costume —
hand-written pattern rules ("if the line contains 'mother', say
'Tell me about your family'"). No counts, no learning, pure chapter-5
determinism — yet people poured their hearts out to it, to
Weizenbaum's lasting horror (he spent the rest of his career warning
about the *ELIZA effect*: our reflex to read understanding into
anything that talks). Keep that in mind at chapter 11; the paper is
below, and its transcripts are still eerie.

### What would make the chatbot smarter?

Talk to it for two minutes and its failures sort themselves into a
list — and the list is the rest of this course. This bot will return,
upgraded, in each remaining chapter; here is the roadmap, failure by
failure:

1. **It forgets everything after one word.** Play 3's "alice was
   beginning to an end" is grammatical pair-by-pair and senseless as
   a whole — and the bot's replies wander the same way. Brute-force fix: remember 2, 3, 4 words back. Try it —
   the table explodes (every context you'll ever meet becomes rarer,
   most have been seen zero times, and the model falls silent or
   quotes verbatim). **Counting cannot reach long context. Attention
   can — chapter 11.**
2. **It doesn't know that words resemble each other.** Teach it
   "i feel happy" and it has learned *nothing* about "i feel glad" —
   "happy" and "glad" are just different rows in a table. Fix: stop
   treating words as table rows and represent each word as a *learned
   vector of numbers* (an **embedding**), where similar words land
   near each other, so evidence about one flows to its neighbours.
   That takes a trainable network — **chapter 10.**
3. **More data?** Helps — genuinely, try it, both plays improve —
   but for a counting model the help flattens fast, because language
   has effectively infinite *combinations* and counting only knows
   the exact combinations it saw. The honest answer to "more data or
   smarter techniques?" is: **it alternates.** Each breakthrough
   architecture unlocks the ability to *benefit* from vastly more
   data, then data and size do the heavy lifting until the next wall
   (that's chapter 11's scaling laws — and the reason the technique
   and the dataset always share the headline).
4. **It has no goal.** It predicts plausible words; it doesn't try to
   be *helpful*, *honest*, or even consistent. Turning a predictor
   into an assistant is training of a different kind — feedback on
   whole answers, not next words: **RLHF, chapter 11's last act.**

Hold on to the shape of this list: *memory, meaning, scale, intent*.
Those four words are, in order, attention, embeddings, scaling laws,
and RLHF — the rest of the course, derived from a toy's failures.

## The groundbreaking works

- **Bayes, "An Essay towards solving a Problem in the Doctrine of
  Chances" (1763)** —
  [bayes/bayes-1763-essay-doctrine-of-chances.pdf](bayes/bayes-1763-essay-doctrine-of-chances.pdf)
  (published posthumously by his friend Richard Price; also
  [at the Royal Society](https://royalsocietypublishing.org/doi/10.1098/rstl.1763.0053)).
- **Rosenblatt, "The Perceptron: A Probabilistic Model for Information
  Storage and Organization in the Brain" (1958)** —
  [rosenblatt/rosenblatt-1958-the-perceptron.pdf](rosenblatt/rosenblatt-1958-the-perceptron.pdf).
- **Weizenbaum, "ELIZA — A Computer Program For the Study of Natural
  Language Communication Between Man And Machine" (1966)** —
  [weizenbaum/weizenbaum-1966-eliza.pdf](weizenbaum/weizenbaum-1966-eliza.pdf).
  The first famous chatbot — rules, not learning (the perfect foil for
  Play 4) — including the transcripts that convinced Weizenbaum the
  danger wasn't the machine but how readily we believe it.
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
layers and backpropagation fix the perceptron's blindness, words
become vectors that know their neighbours, and your laptop learns to
read letters and recognize animals. (The chatbot will be back for its
first upgrade.)
