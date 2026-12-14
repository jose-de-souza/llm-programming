[Index](../README.md) | Previous: [05 Code: The Ladder of Languages](../05-code/README.md) | Next: [07 Networks & the Web](../07-internet/README.md)

# Chapter 6 — Algorithms: the cost of computation

Chapter 2 settled what machines *can* compute; chapter 5 made it
pleasant to tell them to. This chapter is the discipline born the moment
people noticed that two correct programs for the same task can differ in
cost by *more than the age of the universe* — and that the difference
lives not in the code or the computer but in the **method**: the
algorithm. Dijkstra found the shortest path through any network (1959,
three pages, famously worked out in twenty minutes at a café). Hoare
invented Quicksort (1961) and with it the industry's favorite trick,
divide and conquer. Cooley & Tukey published the fast Fourier transform
(1965) — by many measures the most consequential algorithm of the
century, hiding inside every JPEG, MP3, phone call and WiFi packet.
And Knuth began *The Art of Computer Programming* (1968), the book
that made "analysis of algorithms" a science with theorems instead of
folklore.

### The high-school bridge

Everything here is **counting steps**, plus two functions you already
know. The parabola `n²` grows by *multiplying*: double the input,
quadruple the work. The logarithm `log₂ n` is just "how many times can I
halve n before reaching 1?" — the inverse of doubling, and it grows
absurdly slowly: log₂ of a billion is 30. The whole field is the art of
moving a task's step count from the first kind of curve to the second.

## Algorithms, explained

### Recipes, independent of cooks

An **algorithm** is a finite recipe guaranteed to finish: a precise
procedure that takes inputs to outputs. The idea is far older than
computers — Euclid's method for the greatest common divisor is 2,300
years old, and the word itself is the mangled name of al-Khwarizmi, the
9th-century Persian mathematician whose arithmetic textbook taught
Europe to calculate with decimal digits. Those digit-by-digit recipes
you learned in primary school — long addition, long multiplication —
*are* algorithms, and you executed them exactly as a Turing machine
would: mechanically, one symbol at a time, no understanding required
(chapter 2 was the formalization of precisely this).

The computer made one property of recipes suddenly urgent. A human
doing a recipe a hundred times cares about elegance; a machine doing it
a billion times a second cares about **how the number of steps grows
when the input grows**. That growth rate turns out to be a property of
the method itself — stable across programming languages, compilers and
hardware — which is what makes it mathematics rather than engineering.

### Counting steps: big-O

Take a task: *find a name in a directory of n entries.* The obvious
method — check entry 1, entry 2, … — takes up to n steps. Computer
scientists write that **O(n)** ("order n"): the step count grows *in
proportion to* n. The notation deliberately throws away everything
else — whether a step is 2 nanoseconds or 10, whether it's really n or
3n + 7 steps — because those factors depend on the machine, and the
machine is the one thing that keeps changing (chapter 3's curve).
What survives the discarding is the *shape* of the growth, and the
shapes form a ladder:

| shape | name | double the input and the work... | feels like |
|---|---|---|---|
| O(1) | constant | stays the same | looking up your own birthday |
| O(log n) | logarithmic | grows by one step | finding a word in a dictionary |
| O(n) | linear | doubles | reading a book |
| O(n log n) | linearithmic | slightly more than doubles | sorting a deck by splitting piles |
| O(n²) | quadratic | **quadruples** | everyone at a party shaking every hand |
| O(2ⁿ) | exponential | **squares** | trying every combination on a lock |

The gaps between rungs are not comfort, they are feasibility. At a
billion operations per second: n² for n = one million is ~17 minutes;
for n = one billion it is **32 years**. n log n for that same billion
is ~30 seconds. And everything from O(2ⁿ) down is effectively a wall:
exponential methods stop working around n = 50 *no matter what
hardware arrives next year*, because doubling computer speed adds just
**one** to the n an exponential method can handle. Where chapter 2
mapped the boundary between computable and uncomputable, this chapter
maps the one that actually bites in practice: between computable *in
principle* and computable *before the sun burns out*.

### The two master moves

Nearly every escape down the ladder uses one of two tricks.

**Halving.** To find a name in a *sorted* directory, don't scan — open
to the middle. Too far? The name is in the left half; you just
discarded half a directory in one step. Repeat: a million entries
yields in 20 steps, all of Earth's population in 33. This is **binary
search**, O(log n), and it explains a deep trade everywhere in
computing: scanning needs no preparation but costs n *every time*;
sorting once (costly) buys near-free lookups *forever*. Keeping data
organized is an investment with compound interest — that's why
databases index, why dictionaries alphabetize, and why "sorted" is the
most valuable adjective in the field.

**Divide and conquer.** To sort a big pile, don't nibble at it — split
it into two half-piles, sort each (by splitting again…), and combine.
Hoare's Quicksort picks a *pivot* value, throws everything smaller to
its left and everything bigger to its right — one pass, the pivot now
exactly where it belongs — then recurses on the two sides. Each level
of splitting touches all n items once, and halving reaches
single-item piles in log₂ n levels: **O(n log n)** total, against the
O(n²) of the naive swap-neighbours methods. Same answer, same
machine; a million items in seconds instead of four days (Play 1 lets
you time exactly this). Notice the recursion: the method is *defined
in terms of itself on smaller inputs* — chapter 5's LISP made that
style of thought a programming language.

### Greed that happens to be correct: Dijkstra

Some problems add a twist: the answer must be *best*, not just
correct. Shortest route from Lisboa to Braga, over a map where roads
have lengths: trying all routes is exponential (each junction
multiplies the possibilities). Dijkstra's 1959 observation: grow a
region of *settled* cities — cities whose shortest distance is
finalized — by always absorbing next the **nearest unsettled city**.
That city's distance can never be beaten later, because any other way
to reach it would have to pass through somewhere *even farther*. So a
simple greedy rule — always take the locally nearest — is provably
globally optimal, and the whole map is solved in roughly n log n
steps. It runs today in every GPS, in internet routing (the packets of
chapter 7 follow Dijkstra-descended routes), and in every video-game
character that walks around a wall. It is also this chain's first
taste of **optimization** — finding the minimum of something — which
from chapter 8 onward becomes the only game in town: training a neural
network is nothing but descending toward a minimum, step by locally
best step.

### The algorithm of the century: the FFT

The deepest example deserves the full story, because you'll play with
it below. Fourier's claim (1807, scandalous then, bedrock now): **any
signal — sound wave, radio wave, row of pixels — can be written as a
sum of pure waves** (sines) of different frequencies and strengths.
The **Fourier transform** computes the recipe: feed it a second of
audio, get back *how much of each frequency* it contains. This changes
representation, not content — the same information, viewed from
"what is the value at each instant?" to "how much of each ingredient?"
— and an enormous amount of engineering is easy in exactly one of the
two views. Noise lives at frequencies the signal doesn't use: transform,
delete, transform back. An image's visually negligible fine detail is
its high frequencies: transform, keep only the strong ingredients —
that *is* JPEG and MP3, at the chapter-README level of truth. WiFi and
4G pack data onto hundreds of simultaneous frequencies: the receiver
un-mixes them with a Fourier transform, millions a second.

Computed from its definition, the transform costs O(n²): each of n
frequencies requires a weighted sum over all n samples. Cooley &
Tukey's 1965 paper (anticipated, it later turned out, by Gauss in
1805, in a notebook, in Latin) is divide and conquer again: a
transform of n samples splits into two transforms of n/2 (the
even-position and odd-position samples), whose results knit together
with n multiplications. Halving, log n levels, n work per level:
**O(n log n)**. For a million samples that is the difference between
a million-times-a-million and twenty-million — the difference between
digital signal processing being a lecture-hall curiosity and being
*inside every device you own*. (It also matters to this book's
destination: the same "change representation until the problem gets
easy" instinct is what chapter 9's networks automate, and GPU
libraries lean on FFTs to make convolution cheap.)

### Data structures: the shape of memory

One last idea completes the toolkit. Chapter 4 showed memory as a
featureless row of numbered cells; a **data structure** is a
deliberate arrangement of that row so that the *operations you care
about* are cheap — and every choice is a trade. An **array** (items
shoulder to shoulder) reaches item #500,000 in one step of address
arithmetic, but inserting into the middle means shoving half a million
items over. A **linked list** (each item stores the address of the
next — chapter 5's LISP is built of these) inserts in two pointer
writes, but reaching the middle costs a walk. A **hash table** runs a
scrambling function on the key to *compute* where the value sits —
O(1) lookup without even sorting; it's what a Python `dict` is, how a
database finds a row, and how chapter 10's tokenizer finds "trans" in
its vocabulary in constant time. Algorithm and data structure are two
sides of one design: Dijkstra's method is only fast *because* a heap
(a tree arranged so the minimum is always on top) hands it "nearest
unsettled city" in log n; Quicksort is only fast *because* arrays make
swapping distant items free. Knuth's *TAOCP* is, at bottom, the
systematic catalogue of these pairings — begun in 1962 and, in the
best tradition of the field, still not finished.

## Play 1 — feel big-O with a stopwatch

```bash
python3 play/big_o_race.py
```

Linear vs binary search with live step counters (watch 10,000,000
items take 24 steps), then bubble sort vs Quicksort with comparison
counts and an extrapolation of bubble-sorting a million items on your
machine (≈ 4 days; Quicksort: seconds). Things to try:

- Make binary search lose: how big must n be before *sorting first*
  (n log n) plus one binary search beats one linear scan? (Answer:
  never, for one search. Now 1,000 searches. That's why indexes exist.)
- Count Quicksort's comparisons when the input is *already sorted* and
  the pivot is the first element instead of the middle one — the famous
  O(n²) worst case, hiding in the "easiest" input.

## Play 2 — shortest paths, like a GPS

```bash
python3 play/dijkstra.py                 # all shortest routes from Lisboa
python3 play/dijkstra.py Faro Braga      # one route, end to end
python3 play/dijkstra.py --trace         # watch the frontier settle
```

A dozen Portuguese cities, real-ish road distances, and the exact 1959
algorithm in ~30 lines. The `--trace` output *is* the proof of
correctness: cities settle strictly nearest-first, and none is ever
revisited. Add a motorway, delete Porto, and watch the routes reroute.

## Play 3 — morph an image with the FFT

```bash
pip install numpy
python3 play/fft_morph.py                  # built-in: X melts into O
python3 play/fft_morph.py me.png you.png   # your own images (pip install pillow)
```

Three acts, right in your terminal:

1. **The race.** The transform computed from its definition (O(n²))
   against the FFT (O(n log n)) on the same 4,096 samples: identical
   output (the script asserts it), ~500× speed difference — and the
   gap *widens* with n. This chapter's entire thesis in one assert.
2. **The crossfade.** Mix the two images' spectra linearly,
   transform back… and get an ordinary pixel crossfade. That's a
   theorem materializing: the Fourier transform is *linear*, so mixing
   recipes is exactly mixing pixels. (The script asserts this too —
   the strongest kind of comment.)
3. **The morph.** Mix *magnitude* and *phase* separately — a
   non-linear act — and the shapes genuinely melt: the X's energy
   redistributes itself into a ring, passing through ghostly hybrids
   a plain crossfade can't produce. Frames are animated as ASCII and
   written to `morph_frames/*.pgm` (a 3-line-header image format —
   open them in any viewer, or read `write_pgm` and know a complete
   image format forever).

Things to try: morph two face photos (pass two files); keep only the
lowest 5% of frequencies and discover you've invented blur — and most
of JPEG; swap act 3's interpolation to magnitude-only (phase from image
A throughout) and learn the classic lesson that **phase carries the
shape** — A stays stubbornly recognizable under B's "texture."

## The groundbreaking works

- **Dijkstra, "A Note on Two Problems in Connexion with Graphs"
  (1959)** —
  [dijkstra/dijkstra-1959-note-on-two-problems-in-connexion-with-graphs.pdf](dijkstra/dijkstra-1959-note-on-two-problems-in-connexion-with-graphs.pdf).
  Three pages, no word "algorithm" in the title, two of the most-run
  algorithms in history (the second problem is the minimum spanning
  tree). You just ran every line of it.
- **Hoare, "Quicksort" (1962)** — *The Computer Journal* 5(1):10-16,
  [free at Oxford Academic](https://academic.oup.com/comjnl/article/5/1/10/395338)
  (their site blocks automated downloads, so it isn't mirrored here;
  the 1961 CACM "Algorithm 64" is the original half-page). Invented,
  Hoare says, while learning Russian on a machine-translation project,
  to sort words before dictionary lookup — a binary-search story too.
- **Cooley & Tukey, "An Algorithm for the Machine Calculation of
  Complex Fourier Series" (1965)** —
  [cooley-tukey/cooley-tukey-1965-machine-calculation-of-complex-fourier-series.pdf](cooley-tukey/cooley-tukey-1965-machine-calculation-of-complex-fourier-series.pdf).
  Six pages. Motivated in part by detecting Soviet nuclear tests from
  seismometer data — n² was too slow for the Cold War.
- **Knuth, *The Art of Computer Programming* (1968-)** — the book(s)
  that founded the analysis of algorithms;
  [Knuth's TAOCP page](https://www-cs-faculty.stanford.edu/~knuth/taocp.html).
  Not a PDF and not a sitting-down read: a mountain range with a
  reputation. Climb a section of volume 3 (sorting) after this chapter.

## Going deeper

- 🎬 Veritasium, [*The Most Important Algorithm of All Time*](https://www.youtube.com/watch?v=nmgFG7PUHfo) —
  the FFT, its Cold War birth, and the Gauss prequel.
- 🎬 3Blue1Brown, [*But what is the Fourier Transform?*](https://www.youtube.com/watch?v=spUNpyF58BY) —
  the winding-a-signal-around-a-circle visual that makes it click.
- 🎬 [Reducible](https://www.youtube.com/@Reducible) — algorithm
  explanations in the 3Blue1Brown style; its FFT episode pairs
  perfectly with Play 3.
- 🌐 [VisuAlgo](https://visualgo.net/) — animated visualizations of
  every structure and algorithm in this chapter.
- 🌐 Jeff Erickson, [*Algorithms*](https://jeffe.cs.illinois.edu/teaching/algorithms/) —
  a complete, rigorous, *free* textbook.
- 🎬 [MIT 6.006 Introduction to Algorithms](https://ocw.mit.edu/courses/6-006-introduction-to-algorithms-spring-2020/) —
  the canonical course, free on OpenCourseWare.
- 📖 Cormen, Leiserson, Rivest & Stein, *Introduction to Algorithms*
  ("CLRS") — the standard reference and doorstop.
- 📖 Skiena, *The Algorithm Design Manual* — the practitioner's
  war-stories companion.
- 💰 Sedgewick's [Algorithms I & II](https://www.coursera.org/learn/algorithms-part1)
  (Coursera, free to audit) — Princeton's course, in Java.

**Next:** [Chapter 7 — Networks & the web](../07-internet/), where
Dijkstra's routes start carrying packets, and the machines wire
themselves into one network — accidentally generating the training data
for chapter 10.
