[Index](../README.md) | Previous: [07 Probability Learns](../07-statistics-ml/README.md) | Next: [09 Transformers & LLMs](../09-transformers-llms/README.md)

# Chapter 8 — Layers: the perceptron grows up

The perceptron's XOR blindness (chapter 7) has a simple cure — stack
neurons in **layers** — with a hard catch: how do you train the middle
layers, whose "right answer" nobody knows? The answer is calculus's chain
rule applied backwards through the network: **backpropagation**
(Rumelhart, Hinton & Williams, 1986 — the idea has earlier roots, but this
paper made the field believe it).

McCulloch & Pitts had modelled neurons as logic gates back in **1943** —
before ENIAC — closing the loop to chapters 1-3. After 1986 the field
simmered until three ingredients aligned in 2012: big labelled data
(ImageNet), GPUs (gaming hardware moonlighting as matrix multipliers), and
convolutional networks (LeCun, 1989). AlexNet halved the error rate of
everything before it, and the deep learning era began. Language joined in
2003 (Bengio's neural language model) and 2013 (word2vec: words as vectors,
where `king − man + woman ≈ queen`).

### The high-school bridge

Backprop is the chain rule: if `y = f(g(x))` then `dy/dx = f'(g(x))·g'(x)`.
A network is just a long chain of such functions, so the derivative of the
error with respect to *every* weight can be computed by one backward sweep.
"Training" = nudge each weight against its derivative. That's the whole
religion: **follow the slope downhill.**

## Play 1 — watch backprop read letters (numpy, 2 minutes)

```bash
pip install numpy
python3 play/letters_nn.py
```

A 35→16→6 network learns the letters A C E H L T from noisy 7×5 images,
going from 17% (chance) to ~99% in 30 epochs. The four lines marked
`BACKPROP` are the 1986 algorithm, unabridged. Things to try:

- Set `n_hidden = 2` — too narrow to represent six letters; watch it cap out.
- Raise `noise_flips` to 8 and find the network's breaking point.
- Add letters that look alike (`O` and `Q`); look at which pairs it
  confuses. It fails the way *you* would squinting — that's features, not
  memorization.

## Play 2 — recognize animals in photographs (pytorch, ~15 min)

```bash
pip install torch torchvision
python3 play/animals_cnn.py              # 5 epochs, ~75-85% on real photos
python3 play/animals_cnn.py --epochs 1   # 2-minute taste
```

A small convolutional network — AlexNet's direct descendant — trains on
the six animal classes of CIFAR-10 (real 32×32 photos of birds, cats,
deer, dogs, frogs, horses; the dataset auto-downloads, ~170 MB). It
prints a confusion matrix at the end: look at the cat↔dog cell before
judging the machine.

The architecture is three `Conv2d` blocks: sliding learned filters. Layer
1 learns edge detectors (nobody told it to), layer 2 textures, layer 3
parts. This learned hierarchy is what beat 40 years of hand-engineered
vision — and "don't hand-engineer, learn it" is the lesson chapter 9
takes to its conclusion.

## The groundbreaking works

- **McCulloch & Pitts (1943), "A Logical Calculus of the Ideas Immanent
  in Nervous Activity"** —
  [mcculloch-pitts/mcculloch-pitts-1943-logical-calculus.pdf](mcculloch-pitts/mcculloch-pitts-1943-logical-calculus.pdf)
- **Rumelhart, Hinton & Williams (1986), "Learning Representations by
  Back-propagating Errors"** —
  [rumelhart-hinton-williams/rumelhart-hinton-williams-1986-backpropagation.pdf](rumelhart-hinton-williams/rumelhart-hinton-williams-1986-backpropagation.pdf)
  — four pages; you just ran every equation in it.
- **Hochreiter & Schmidhuber (1997), "Long Short-Term Memory"** — the
  pre-transformer workhorse for sequences;
  [PDF at JKU](https://www.bioinf.jku.at/publications/older/2604.pdf)
  (that host's TLS certificate was broken at mirror time, so link only).
- **Krizhevsky, Sutskever & Hinton (2012), AlexNet** —
  [krizhevsky-sutskever-hinton/krizhevsky-2012-alexnet.pdf](krizhevsky-sutskever-hinton/krizhevsky-2012-alexnet.pdf)
- **Bengio et al. (2003), "A Neural Probabilistic Language Model"** —
  [bengio/bengio-2003-neural-probabilistic-language-model.pdf](bengio/bengio-2003-neural-probabilistic-language-model.pdf)
- **Mikolov et al. (2013), word2vec** —
  [mikolov/mikolov-2013-word2vec.pdf](mikolov/mikolov-2013-word2vec.pdf)

## Going deeper

- 🎬 3Blue1Brown, [Neural networks](https://www.3blue1brown.com/topics/neural-networks) —
  the canonical visual explanation of exactly the code in play 1.
- 🎬 Karpathy, [*Neural Networks: Zero to Hero*](https://karpathy.ai/zero-to-hero.html) —
  builds backprop, then GPT, from empty files.
- 🌐 Nielsen, [*Neural Networks and Deep Learning*](http://neuralnetworksanddeeplearning.com/) — free book at this chapter's level.
- 🌐 [Goodfellow, Bengio & Courville](https://www.deeplearningbook.org/) — the free graduate text.
- 🌐 [fast.ai](https://www.fast.ai/) and [d2l.ai](https://d2l.ai/) — free courses.
- 💰 [Deep Learning Specialization](https://www.coursera.org/specializations/deep-learning) (Coursera).

**Next:** [Chapter 9 — Transformers & LLMs](../09-transformers-llms/),
where the network learns the one task that contains all tasks: predict
the next word.
