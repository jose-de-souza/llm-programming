[Index](../README.md) | Previous: [06 Networks & the Web](../06-internet/README.md) | Next: [08 Neural Networks](../08-deep-learning/README.md)

# Chapter 7 — Programs that are trained, not written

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
chapter 8. Markov had already shown in 1913, counting letter pairs in
*Eugene Onegin*, that language yields to probability — the oldest ancestor
of the language models in chapter 9.

### The high-school bridge

Everything here is counting and the multiplication rule for probabilities.
`P(A and B) = P(A)·P(B|A)` rearranged twice gives Bayes' theorem; take
logarithms (so products become sums) and you have the spam filter below.
The perceptron is even simpler: a weighted sum, like a grade average, and
a threshold.

## Play 1 — a 1763 theorem filters spam

```bash
python3 play/naive_bayes.py
```

Six training messages, word counting, Bayes' rule — and it classifies new
messages with calibrated confidence. Add your own training lines, and
try to fool it. This exact method guarded inboxes for a decade.

## Play 2 — one neuron learns to read

```bash
python3 play/perceptron.py
```

A perceptron with 25 inputs (the pixels of a noisy 5×5 image) learns to
tell X from O. Watch the error count fall per epoch — the weights start
random and end up *being* the knowledge. Nobody wrote an X-detector; it
condensed out of examples. Things to try:

- Print the trained weights as a 5×5 grid: you'll see a ghostly X of
  positive weights. The neuron learned a template.
- Add a third letter. One neuron can't do three classes — you'll need one
  neuron per letter voting (do it! ~10 lines).
- Try teaching it XOR of two inputs and watch it fail forever —
  Minsky & Papert, reproduced on your laptop.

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

**Next:** [Chapter 8 — Neural networks](../08-deep-learning/), where
layers and backpropagation fix the perceptron's blindness, and your
laptop learns to read letters and recognize animals.
