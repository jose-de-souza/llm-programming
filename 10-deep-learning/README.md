[Index](../README.md) | Previous: [09 Probability Learns](../09-statistics-ml/README.md) | Next: [11 Transformers & LLMs](../11-transformers-llms/README.md)

# Chapter 10 — Layers: the perceptron grows up

The perceptron's XOR blindness (chapter 9) has a simple cure — stack
neurons in **layers** — with a hard catch: how do you train the middle
layers, whose "right answer" nobody knows? The answer is calculus's chain
rule applied backwards through the network: **backpropagation**
(Rumelhart, Hinton & Williams, 1986 — the idea has earlier roots, but this
paper made the field believe it).

McCulloch & Pitts had modelled neurons as logic gates back in **1943** —
before ENIAC — closing the loop to chapters 1-3. After 1986 the field
simmered until three ingredients aligned in 2012: big labelled data
(ImageNet), GPUs (gaming hardware moonlighting as matrix multipliers), and
convolutional networks (LeCun, 1989). AlexNet cut nearly in half the error rate of
everything before it, and the deep learning era began. Language joined in
2003 (Bengio's neural language model) and 2013 (word2vec: words as vectors,
where `king − man + woman ≈ queen`).

### The high-school bridge

Backprop is the chain rule: if `y = f(g(x))` then `dy/dx = f'(g(x))·g'(x)`.
A network is just a long chain of such functions, so the derivative of the
error with respect to *every* weight can be computed by one backward sweep.
"Training" = nudge each weight against its derivative. That's the whole
religion: **follow the slope downhill.**

## Neural networks, explained

### Layers: why stacking fixes XOR

Chapter 9 left the perceptron unable to learn XOR: one weighted vote
draws one straight line, and XOR's yes-cases can't be fenced off by one
line. But *you* built XOR in chapter 1 out of simpler operations — and
the same works here. Let one neuron learn "x OR y," let another learn
"x AND y," and let a third neuron take *those two outputs* as its
inputs and compute "first but not second." Each of the three draws only
a straight line, yet the composite is XOR. That's a **layered network**:
the first layer re-describes the input in new terms, and the next layer
draws its line in *that* new space, where the problem has become
linearly separable. Stack more layers and each one gets to re-describe
the output of the last — from pixels, to edges, to shapes, to "cat."
Depth is a hierarchy of re-descriptions, which is why the field is
called *deep* learning.

One technicality makes the stack worth more than one layer: between
layers, each neuron's weighted sum is passed through a simple bent
function (the favorite, **ReLU**, couldn't be humbler: negatives become
0, positives pass through). Without the bend, algebra collapses any
stack of weighted sums into one weighted sum — a deep *linear* network
is secretly a perceptron. The kink is what the entire representational
power hangs on.

### Loss: one number to say how wrong you are

To improve, you must measure. A **loss function** compares the
network's outputs over training examples with the right answers and
produces a single number — big when wrong, small when right (the
simplest: sum of squared differences between output and target). This
turns learning into something cold and precise: **find the weights that
minimize the loss.** Nothing else in the process knows or cares what
the task "means" — recognizing letters, filtering spam and (chapter 11)
speaking English are all the same activity, pushing one number
downhill.

### Gradient descent: feel your way downhill

Picture the loss as a landscape — one altitude for every possible
combination of weights. With thousands of weights it's a landscape in
thousands of dimensions, unvisualizable, but the move is the same as on
a foggy hill: feel the slope under your feet, step downhill, repeat.
"Slope" has an exact name — the **derivative** of the loss with respect
to each weight: *if I nudged this one weight up a hair, would the loss
rise or fall, and how steeply?* Compute that number for every weight,
then move every weight a small step against its slope:

> new weight = old weight − (learning rate × slope)

The **learning rate** is the step size, and it is a genuine dial, not a
detail: too small and training crawls; too large and you leap across
valleys and the loss *climbs*. (Play 1 lets you break it both ways.)
Repeat the step thousands of times and the weights roll downhill into
a valley of the landscape — a weight-setting that gets the training
examples largely right. The perceptron rule from chapter 9 was this in
disguise, for one neuron; gradient descent is the generalization that
needs no cleverness about the task, only slopes.

### Backprop: getting every slope for the price of one pass

The remaining problem is bookkeeping: a weight buried in layer 1
influences the loss only *through* everything downstream — how do you
get its slope? High-school calculus answers it. The **chain rule** says
that for chained functions, rates multiply: if y changes 3× as fast as
u, and u changes 2× as fast as x, then y changes 6× as fast as x. A
network is nothing but chained functions (weighted sums and bends), so
the slope of the loss with respect to any weight is a **product of the
local rates along the path** from that weight to the loss.

Feel it with numbers. Suppose some weight feeds a neuron, and three
facts hold: the input flowing through that weight is 2 (so nudging the
weight by δ nudges the neuron's sum by 2δ); the neuron's ReLU is in its
pass-through region (rate 1); and the loss rises 0.5 per unit of that
neuron's output. Chain them: 2 × 1 × 0.5 = **1.0** — the loss rises 1.0
per unit increase of that weight, so training will push it *down*,
scaled by the learning rate. That multiplication is all backprop ever
does.

Now do one complete training step, every number written down, on the
smallest network that can be called one: input → one hidden neuron →
output.

```
x = 1  --w1 = 0.5-->  h = ReLU(w1·x)  --w2 = 0.8-->  y = w2·h
target t = 1,  loss L = (y − t)²
```

**Forward.** h = ReLU(0.5 · 1) = 0.5; y = 0.8 · 0.5 = 0.4;
L = (0.4 − 1)² = **0.360**. Too low, and we're 0.6 short.

**Backward** (rates multiply, rightmost first):

- dL/dy = 2(y − t) = −1.2 — "the loss falls 1.2 per unit y rises."
- w2's slope: y rises h = 0.5 per unit of w2, so
  dL/dw2 = −1.2 × 0.5 = **−0.6**.
- h's rate: dL/dh = −1.2 × w2 = −0.96; the ReLU is in pass-through
  (its input 0.5 > 0, rate 1), so that −0.96 flows through intact.
- w1's slope: the sum rises x = 1 per unit of w1, so
  dL/dw1 = −0.96 × 1 = **−0.96**.

**Nudge** (learning rate 0.1, downhill = minus the slope):
w2 = 0.8 − 0.1·(−0.6) = 0.86; w1 = 0.5 − 0.1·(−0.96) = 0.596.

**Forward again**, to see what we bought: h = 0.596,
y = 0.86 × 0.596 = 0.513, L = (0.513 − 1)² = **0.238**. The loss
fell from 0.360 to 0.238 in one step, both weights moving at once,
each by exactly its own responsibility for the error. Run this with
a pencil once in your life; after that, "training a 175-billion-
parameter model" parses as *this, wider, repeated*.

The 1986 insight is about *efficiency and sharing*: compute the slopes
**backwards**, from the loss toward the input. First get each output
neuron's effect on the loss (easy, it's direct); step back one layer —
each neuron there affects the loss only via the outputs, so its rate is
a short sum of already-computed numbers times the connecting weights;
step back again, reusing those; and so on to the first layer. One
forward pass (compute outputs), one backward pass (propagate rates),
and *every* weight's slope is in hand — whether there are hundreds or,
in chapter 11's models, billions. The whole algorithm is six lines of
code, labeled `BACKPROP` in Play 1, and it is the training loop of
every neural network in production today, GPT included: **forward,
loss, backward, nudge, repeat.**

So why did the 2012 revolution wait 26 years? Because each nudge is
tiny and the passes are matrix multiplications by the million. Three
scarcities had to lift: labeled examples by the million (the web,
chapter 8, via ImageNet), hardware that multiplies matrices in bulk
(GPUs — built to shade game pixels, which is *also* matrix math), and a
network shape that didn't waste its weights on images. That last one:

### Convolution: one idea about images

Feed a photo to a plain layered network and every pixel gets its own
weight to every neuron — millions of weights that must *separately*
learn that a cat in the left half looks like a cat in the right half. A
**convolutional** layer (LeCun, 1989) builds the symmetry in: instead
of one weight per pixel, learn one tiny **filter** — say 3×3 weights, a
little template — and *slide it across the whole image*, recording at
each position how strongly the patch underneath matches. A filter whose
9 weights happen to form "dark-light boundary" becomes an
edge-detector, firing wherever an edge sits; the sliding means an edge
is an edge *anywhere*, learned once. A convolutional layer learns a few
dozen such filters; the next layer slides filters over the *outputs* of
the first, detecting arrangements of edges (corners, stripes, eyes);
the next detects arrangements of those. The hierarchy you were promised
by "depth" becomes concrete and visual — and nobody designs the
filters; backprop sculpts them out of random noise, and edge-detectors
*emerge*, every time, in layer 1 (AlexNet's figure 3 shows them —
they look like what neuroscientists had found in cat visual cortex in
1959, which is either a deep truth about vision or a very good joke).

The lesson AlexNet taught the field in one week of 2012: hand-crafted
features — 40 years of them, from the cleverest people in computer
vision — lost to features *learned from data*, the moment data and
compute sufficed. "Stop engineering the knowledge; engineer the
learning" is the sentence chapter 11 is built on.

### Words become vectors: the chatbot returns

Chapter 9's roadmap, item 2: the counting chatbot learned *nothing*
about "glad" from a thousand sentences about "happy," because in a
counting table every word is just a separate row. This chapter's
machinery dissolves that problem, and the move (Bengio, 2003) is
worth stating slowly because it's the move of modern AI:

**Stop treating a word as a symbol. Represent it as a learned point
in space** — a short list of numbers called an **embedding**, say 12
of them, and let those numbers be *weights like any others*, nudged
by backprop. The network that predicts the next word from the
previous words' points will, in sheer self-interest, push words that
behave alike toward each other — if "happy" and "glad" occupy nearly
the same point, then everything learned about sentences containing
one is *automatically* knowledge about the other. Nobody defines
similarity; it precipitates out of next-word prediction, the way the
perceptron's X-template precipitated out of error correction.

Scaled up (word2vec, 2013: 300 dimensions, billions of words), the
space develops *geometry you can do arithmetic on* — the famous
`king − man + woman ≈ queen` — directions that mean gender, tense,
country-of. And one honest caution, visible even in our toy: "sad"
lands near "happy," because the space learns *how a word is used*,
not whether it's nice. Distributional similarity is role, not
sentiment — remember that when chapter 11's models say something
fluent and wrong.

`play/chatbot_v2.c` runs the whole argument in pure C with a staged
experiment: a sentence deliberately held out of training, so the old
counting model's answer is a zero *forever* — and the embedding
model answers it anyway.

### Epilogue: the recurrent decade

One chapter of history sits between this chapter and the next, and
it deserves a paragraph so the next one makes sense. Chatbot v2
predicts from a fixed two-word window; the obvious upgrade is a
network that reads a sentence **one word at a time, carrying a
memory** — a hidden vector, updated at each word, that summarizes
everything read so far. That's a **recurrent neural network** (RNN),
and its refinement, the **LSTM** (Hochreiter & Schmidhuber, 1997,
which added trainable gates deciding what the memory keeps and
forgets), owned sequence modeling for twenty years — Google
Translate ran on LSTMs in 2016. But the design has two built-in
taxes: the whole past must squeeze through one fixed-size memory
(by word forty, word one is a rumor), and each word must wait for
the previous word's update, so training can't spread across a
thousand GPUs. The 2017 paper that opens chapter 11 is titled
"Attention Is All You Need" — the pointed claim being that the
*recurrence* can go, and with it both taxes.

## Play 1 — watch backprop read letters (numpy, 2 minutes)

```bash
pip install numpy
python3 play/letters_nn.py
```

A 35→16→6 network learns the letters A C E H L T from noisy 7×5 images.
It scores itself *before* training first — ~19%, guessing level for six
letters — then climbs to ~99% in 30 epochs; the before-line is there so
the climb means something. The six lines marked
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
parts. Don't take the parenthesis on faith: after training the script
**prints the first six layer-1 filters as raw 3×3 numbers** (and
`--filters` re-prints them anytime from the saved `animals.pt`). Look
for a filter whose left side is positive and right side negative —
that's an edge detector, sculpted out of random noise by backprop
because edges pay. This learned hierarchy is what beat 40 years of
hand-engineered vision — and "don't hand-engineer, learn it" is the
lesson chapter 11 takes to its conclusion.

## Play 3 — chatbot v2: the same bot, now with a brain (pure C)

```bash
gcc -Wall -Wextra -O2 -o chatbot_v2 chatbot_v2.c -lm && ./chatbot_v2
```

Chapter 9's chatbot, rebuilt on this chapter: 6,247 parameters of
pure C — an embedding table (every word is 12 learned numbers), one
hidden layer, **softmax** over the vocabulary (exponentiate every
score, divide by their sum: any list of numbers becomes honest
probabilities that add to 1), trained by the same
forward-loss-backward-nudge loop as Play 1, in seconds. Four acts:

1. **Training** — watch the loss descend from the random-guessing
   baseline; the `BACKPROP` regions in the source are chapter 10's
   four moves, hand-written, including the step Play 1 doesn't have:
   the *embeddings themselves* get nudged, which is how words acquire
   positions.
2. **The map nobody drew** — nearest neighbours in the learned space:
   "happy" finds "sad" and "worried" (role, not sentiment — see the
   caution above).
3. **The sentence that was never there** — the corpus deliberately
   omits "i feel glad today". Count of `glad → today` in chapter 9's
   table: **0, mute forever**. This model: **P(today | feel glad) =
   99%** (the training seed is fixed, so your run prints the same),
   transferred through the neighbourhood of "happy" and "sad" — and
   the act measures that neighbourhood directly: cosine(glad, happy)
   and cosine(glad, sad) print positive, cosine(glad, brain) strongly
   negative. The pull is diffuse (the top-3 list in act 2 may not
   show it) but real.
   One printed line, and it's the entire reason deep learning ate
   the counting era. The act closes with the **yardstick** chapter
   9's bot laid down: average surprise on the whole held-out
   sentence — infinite there, **~2.0 per word here**. Finite, by
   geometry instead of memory; chapter 11 runs the same ruler.
4. **Talk to it** — replies are generated by the network seeded with
   your last two words; a `[surprise]` figure shows the model's loss
   on *your* line (watch it drop as it learns you — your sentences
   get 30 gradient passes each, so new words are born as random
   points and sculpted mid-conversation).

Things to try: hold out a different sentence and see if the transfer
still works (it needs surviving neighbours); set `D` to 2 and print
the embeddings as a scatter plot — 2 dimensions is too few, watch
the clusters smear; then try to raise `CTX` to 3 — and
notice the constant alone does nothing, because the 2-word window is
*hardwired* into `forward(int c1, int c2)`, `train_step`, and every
call site. Widening a fixed context window means touching every
place the assumption lives; feel that friction, because it is the
failure that remains (roadmap item 1: memory) and exactly what
chapter 11's attention dissolves — attention has no window to widen.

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

**Next:** [Chapter 11 — Transformers & LLMs](../11-transformers-llms/),
where the network learns the one task that contains all tasks — predict
the next word — and the chatbot gets its final upgrade: attention,
in pure C.
