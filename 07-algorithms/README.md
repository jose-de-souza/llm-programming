[Index](../README.md) | Previous: [06 The C Language](../06-c-language/README.md) | Next: [08 Networks & the Web](../08-internet/README.md)

# Chapter 7 — Algorithms: the cost of computation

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
And Knuth began *The Art of Computer Programming* (vol. 1, 1968), the book
that made "analysis of algorithms" a science with theorems instead of
folklore.

One deliberate choice before we start: **everything in this chapter is
written in C** — the language chapter 6 just taught you, nothing beyond
the C standard library and the operating system's own system calls. Not
nostalgia: data structures are *arrangements of memory*, and C is the
language where memory is visible — every `malloc` is a plot of chapter
4's numbered cells, every pointer is an address you can print. Python
would hide exactly the thing this chapter is about. (From here to the
end of the course, everything that is not modern AI stays in C; the
neural chapters 10-11 return to Python, the field's de facto
language.) (It's also the chapter where you'll feel why the FAANG
companies interview the way they do — an essay on that below.)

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
machine; and the gap grows with n — at this chapter's measured
~20 ns per comparison, a million items cost quicksort about half a
second and the naive method about three hours; at twenty million it's
seconds against *weeks* (Play 2 lets you time exactly this). Notice
the recursion: the method is *defined in terms of itself on smaller
inputs* — chapter 5's LISP made that style of thought a programming
language.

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
chapter 8 follow Dijkstra-descended routes), and in every video-game
character that walks around a wall. It is also this chain's first
taste of **optimization** — finding the minimum of something — which
from chapter 9 onward becomes the only game in town: training a neural
network is nothing but descending toward a minimum, step by locally
best step.

Walk the first three steps on this chapter's own map (Play 3's
numbers), starting in Lisboa, and the proof shows itself. **Step 1:**
Lisboa is settled at 0; its neighbours receive offers — Setúbal 50,
Santarém 80, Évora 130, Leiria 130. **Step 2:** the nearest offer is
Setúbal at 50; settle it. Setúbal now relays offers through itself:
Évora via Setúbal would cost 50 + 100 = **150 — rejected**, because
Évora already holds a direct offer of 130; Beja via Setúbal costs
50 + 140 = 190, its first offer, accepted. **Step 3:** nearest
unsettled is Santarém at 80; settle it (its relay to Évora,
80 + 120 = 200, is also rejected). Next would come Évora itself,
settled at 130 — and notice *why* 130 is now beyond doubt: any
not-yet-considered route into Évora would have to leave through some
unsettled city, and every unsettled city is already ≥ 130 away. The
greedy rule isn't hopeful; it's airtight. That rejected 150 is the
entire algorithm in one number — hold onto the feeling, because
"keep the best offer seen so far, discard the rest" returns in
chapter 9 as the inner loop of machine learning.

### Graphs: exploring a world you don't have a map of

Dijkstra's map was *given*. The more common situation — the web, a
social network, a maze, the possible moves of a puzzle — is a **graph**
(things, and connections between things) that you discover only by
standing on a node and seeing its edges. Exploring one needs just two
pieces of bookkeeping: a **to-visit** collection and a **seen** set
(so you never process the same node twice — on a graph with cycles,
forgetting the seen-set means running forever; it is the single most
instructive bug in programming).

Everything else is the choice of *which* known-but-unvisited node to
take next, and that one choice changes the search's character:

- Take the **oldest** (a queue, first in first out) and you get
  **breadth-first search** (BFS): exploration spreads like a ripple —
  everything 1 link away, then everything 2 away… BFS therefore finds
  the *fewest-links* path to anything, free of charge. "Six degrees of
  separation" is a BFS fact; LinkedIn computes your "2nd-degree"
  connections with exactly this.
- Take the **newest** (a stack) and you get **depth-first search**:
  dive down one path until it dead-ends, back up, dive again — the way
  you solve a maze, and the natural recursive style (chapter 5 again).
- Take the **cheapest so far** (a heap) and you're back at Dijkstra —
  BFS's grown-up sibling for when links have costs.

Same skeleton, three data structures, three different algorithms:
nowhere is "algorithm and data structure are two sides of one design"
plainer than here.

A **web crawler** — the machine that feeds a search engine
(chapter 8) and harvests LLM training data (chapter 11) — is BFS
wearing work clothes: frontier queue, seen-set (a hash table of URLs),
and "edges" that are discovered by *fetching the page over HTTP and
reading its links*. Plus manners: a politeness delay per host, and
`robots.txt`, the 1994 convention by which a site asks crawlers to
keep out of parts of it. One consequence deserves a highlight: a
crawler can only find what something links to. Orphan pages are
invisible — a bias baked into every search index and every
web-trained model before any human choice enters.

### Routing: Dijkstra without the map

The internet's routers face a *distributed* version of the problem:
deliver a packet along a good path when **no router has the whole
map** and cables fail without notice. Two families of answer, both in
service:

- **Link-state** (OSPF): every router floods its neighbourhood
  ("these are my cables, these costs") to everyone; each router
  assembles the full map and runs Dijkstra *locally*.
- **Distance-vector** (RIP, and the spirit of BGP between providers):
  routers gossip only with neighbours, trading summaries — "I can
  reach F at cost 3." Each router updates by the **Bellman-Ford**
  rule: *my cost to X = the best of (link to neighbour + neighbour's
  cost to X)*. A few rounds of gossip and every table is globally
  optimal, though nobody ever saw the network.

The elegant part is what the packet itself carries: **only a
destination address** (and a TTL — a hop counter that, hitting zero,
kills the packet, so a transient routing loop can't circulate one
forever). No route, no reservation. Each router makes one local
table-lookup and throws the packet at the next hop; the global path
*emerges* from local decisions. Cut a cable and the gossip
reconverges around the damage — the self-healing that chapter 8
celebrates, seen here at the algorithmic bottom. Run `traceroute
google.com` after playing with the simulator and watch your real
packets hop.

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
*inside every device you own*. (It also matters to this course's
destination: the same "change representation until the problem gets
easy" instinct is what chapter 10's networks automate, and GPU
libraries lean on FFTs to make convolution cheap.)

The knitting fits on the back of an envelope for four samples — the
signal `[1, 1, 0, 0]` (a step: on, on, off, off). Split by position:
evens `[1, 0]`, odds `[1, 0]`. Each half's 2-point transform is just
sum-and-difference: E = [1+0, 1−0] = `[1, 1]`, and likewise O =
`[1, 1]`. Now knit with the twiddle factor w = −i (a quarter turn,
since the fundamental wave of 4 samples steps a quarter cycle per
sample):

```
X[0] = E[0] + w⁰·O[0] = 1 + 1    = 2        (the DC term: the total)
X[1] = E[1] + w¹·O[1] = 1 − i
X[2] = E[0] − w⁰·O[0] = 1 − 1    = 0        (no "alternate every
X[3] = E[1] − w¹·O[1] = 1 + i                sample" ingredient)
```

Recipe: `[2, 1−i, 0, 1+i]`. The two halves cost 2 operations each,
the knit 4 — and the same split applies to each half recursively,
which is the whole 1965 paper. The complex numbers are doing honest
work, not decoration: each X[k] holds *how much* of frequency k
(its magnitude) and *where the wave starts* (its angle — the
"phase" whose strange power act 3 of the play demonstrates).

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
database finds a row, and how chapter 11's tokenizer finds "trans" in
its vocabulary in constant time. Algorithm and data structure are two
sides of one design: Dijkstra's method is only fast *because* a heap
(a tree arranged so the minimum is always on top) hands it "nearest
unsettled city" in log n; Quicksort is only fast *because* arrays make
swapping distant items free. Knuth's *TAOCP* is, at bottom, the
systematic catalogue of these pairings — begun in 1962 and, in the
best tradition of the field, still not finished. The four core
structures are built in this chapter, one commented C file each, in
[play/c/](play/c/) — Play 1 below.

## Play — all of it in C

Everything compiles with plain `gcc`, no libraries to install
(`sudo apt install gcc` if you don't have it; only the FFT needs
`-lm`, the math library that ships with it).

### Play 1 — the data structures, one file each

(Each play's commands start from the chapter folder.)

```bash
cd play/c
gcc -Wall -Wextra -O2 -o dynamic_array dynamic_array.c && ./dynamic_array
gcc -Wall -Wextra -O2 -o linked_list   linked_list.c   && ./linked_list
gcc -Wall -Wextra -O2 -o hash_table    hash_table.c    && ./hash_table
gcc -Wall -Wextra -O2 -o binary_tree   binary_tree.c   && ./binary_tree
```

Four structures, four short heavily-commented files, each printing the
experiment that proves its character:

- **dynamic_array.c** — the structure behind Python's `list`: watch
  the capacity double at 1, 2, 4, 8, 16 and work out why that makes
  `append` O(1) *on average* (the amortization argument, live).
- **linked_list.c** — each node prints its own memory address: *see*
  the structure scattered across the heap, then splice and unsplice a
  node in two pointer writes.
- **hash_table.c** — twelve city names thrown into eight buckets by
  djb2; collisions chain visibly, and `get("faro")` jumps straight to
  its bucket. This file is, at scale, a Python dict, a database
  index, DNS, and chapter 11's tokenizer lookup.
- **binary_tree.c** — numbers inserted shuffled come out sorted (the
  in-order walk), search takes 4 comparisons where a scan takes 15 —
  and then the same values inserted *in order* collapse the tree into
  a 15-deep stick: the balance lesson every database learned.

Things to try: make the hash function *actually* bad — `return
strlen(s);` — and watch the 12 cities clump into the few buckets
that short names reach, chains growing to 3 and 4. (A subtler
experiment: change `h*33` to `h*3` and almost nothing happens — and
the reason is sobering: with 8 buckets, `mod 8` keeps only the last
3 bits, and ×33 ≡ ×1 (mod 8), so the celebrated multiplier was
contributing *nothing* here. The spread you saw came from the `+`
alone. That's why real tables avoid power-of-two bucket counts or
add a final mixing step — the whole art of hashing is making every
input bit reach the bits the modulo keeps.)

### Play 2 — feel big-O with a stopwatch

```bash
cd play
gcc -Wall -Wextra -O2 -o big_o_race big_o_race.c && ./big_o_race
```

Linear vs binary search with live step counters (10,000,000 items:
24 steps), then bubble sort vs Quicksort with comparison counts and an
extrapolation: bubble-sorting 100 million items on your machine comes
out in **years**; Quicksort does it in under a minute. Things to try:

- Make binary search lose: how big must n be before *sorting first*
  (n log n) plus one binary search beats one linear scan? (Answer:
  never, for one search. Now 1,000 searches. That's why indexes exist.)
- Change Quicksort's pivot from the middle to the first element and
  feed it an already-sorted array — the famous O(n²) worst case,
  hiding in the "easiest" input.
- Graduation exercise: re-implement chapter 4's `toy_cpu.py` in C —
  you now know everything it needs (an array for memory, a loop for
  fetch-decode-execute), and the machine simulating itself one
  language-level down is this course's whole plot in one program.

### Play 3 — shortest paths, like a GPS

```bash
gcc -Wall -Wextra -O2 -o dijkstra dijkstra.c && ./dijkstra
./dijkstra Faro Braga      # one route, end to end
./dijkstra --trace         # watch the frontier settle
```

A dozen Portuguese cities, road distances, and the exact 1959
algorithm. The `--trace` output *is* the proof of correctness: cities
settle strictly nearest-first, and none is ever revisited. Add a
motorway in `build_map()`, delete Porto, watch everything reroute.

### Play 4 — a real web crawler, on sockets

```bash
gcc -Wall -Wextra -O2 -o crawler crawler.c && ./crawler
```

The program forks: the child becomes a tiny web server (30 generated
pages on a random localhost port), and the parent crawls it over
**genuine HTTP spoken through raw sockets** — `socket`, `connect`,
`write "GET /page7.html"`, `read` — the chapter 4 syscall story, now
with networking. The crawl is BFS exactly as in the prose above:
frontier queue, hash-table seen-set (imported conceptually from
`c/hash_table.c`), robots.txt honoured (watch it refuse `/private/`),
indentation showing the ripple of depths. At the end it names the
pages it never found — the orphans — and hands off, morally, to
chapter 8's PageRank, whose input is exactly this crawl's output.
(One manner is deliberately missing: there's no politeness delay,
because both ends of this conversation are your own machine. Point
a crawler at anyone else's server and the delay stops being
optional — a crawler without one is indistinguishable from an
attack.)

### Play 5 — packet routing: Dijkstra without a map

```bash
gcc -Wall -Wextra -O2 -o packet_routing packet_routing.c && ./packet_routing
./packet_routing --trace
```

Nine routers, none of which ever sees the network map, gossip their
way to globally optimal routing tables (distance-vector/Bellman-Ford,
~6 rounds). Then a packet goes A→I carrying nothing but its
destination and a TTL, forwarded hop by hop on purely local lookups —
and then the cable it used **gets cut**, the tables reconverge, and
the next packet detours. The internet's self-healing (chapter 8),
reproduced in ~125 lines. Run a real `traceroute google.com` next to
it and recognize everything.

### Play 6 — morph an image with the FFT

```bash
gcc -Wall -Wextra -O2 -o fft_morph fft_morph.c -lm && ./fft_morph
```

The full Cooley-Tukey FFT is **20 lines of C** in this file — the
even/odd split and the twiddle knitting, exactly as in the 1965
paper. Three acts, right in your terminal:

1. **The race.** The transform computed from its definition (O(n²))
   against the FFT (O(n log n)) on the same 4,096 samples: printed
   disagreement 0.000000000, hundreds of times faster (700-1000× on
   a typical laptop) — and the gap *widens* with n. The chapter's
   entire thesis in one printout.
2. **The crossfade.** Mix the two images' spectra linearly, transform
   back… and get an ordinary pixel crossfade (the program prints the
   worst-case difference: zero). A theorem materializing: the Fourier
   transform is *linear*, so mixing recipes is exactly mixing pixels.
3. **The morph.** Mix *magnitude* and *phase* separately — a
   non-linear act — and the X genuinely melts into the O through
   ghostly hybrids no crossfade can produce. Frames animate as ASCII
   and land in `morph_frames/*.pgm` — an image format so simple this
   file implements it in four lines (`write_pgm`): read it once and
   know a complete image format forever.

Things to try: edit `letter_X` into your own initial; zero all but
the lowest 5% of frequencies before inverting and discover you've
invented blur — and most of JPEG (one hint, or this experiment
produces garbage: after `fft2`, "low frequencies" live at *both
ends* of each axis — index k and SIZE−k are the same ingredient —
so keep the corners, not just the top-left block); keep phase from image A throughout
(magnitude from B) and learn the classic lesson that **phase carries
the shape**.

## Why Big Tech interviews are an algorithms exam

Every FAANG candidate asks it sooner or later, usually bitterly:
*my day job is wiring APIs together — why am I being asked to balance
a tree on a whiteboard?* Having walked this chapter, you can see the
honest answer, which has three parts and one admission.

**Scale turns constants into catastrophes.** At a billion users, the
gap between O(n) and O(n log n) is not style — it's the electricity
bill, and sometimes the product. A feed, a search box, a friend
recommender that quietly does n² work doesn't fail in the demo; it
fails at exactly the moment the company succeeds. The cautionary tale
is everywhere once you can see it: *GTA Online* shipped with a loading
screen that took six minutes, and for seven years the cause was an
accidentally quadratic parser — rediscovered in 2021 by one impatient
player with a profiler, fixed, load time cut 70%. Nobody at a planet-
scale company wants to be that anecdote, so they filter for people who
flinch at hidden n²s. These firms exist *because* of this chapter:
Google's founding artifact is a graph algorithm (chapter 8), and its
crawl, index and ranking are the structures in `play/c/` at planetary
size.

**It's the shared vocabulary of systems.** Behind every component an
engineer touches at scale sits a named structure from this chapter:
the database index is a B-tree (binary_tree.c with discipline), the
cache is a hash table with an eviction policy, the message queue is
the crawler's frontier, the load balancer is hashing, the router is
Bellman-Ford. Engineers who share this vocabulary can discuss a
design in minutes — "that's a heap, not a sorted list" is a complete
argument. The interview checks you speak the language the design
reviews are conducted in.

**It's a testable proxy.** A 45-minute window can't observe what
actually makes a good engineer (judgment over months, taste, debugging
patience). Companies with millions of applicants need something
short, language-neutral, and comparable across candidates — and a
small algorithmic problem is the *least bad* such probe anyone has
found: it shows reasoning under constraints, live, on a problem with
a checkable answer.

**The admission:** the system is gameable and partly games itself —
an industry of pattern-memorization ("grind 300 LeetCode problems")
has grown around it, measuring preparation as much as insight. Even
insiders concede the absurdity: the author of Homebrew, software
installed on millions of Macs, famously flunked a Google interview
for not inverting a binary tree on a whiteboard. Both things are
true: the exam is imperfect, *and* the material is the real,
load-bearing core of the field — as this chapter has tried to show by
building, not listing. If the interviews are in your future, the
standard training ladder is: this chapter's code until it's yours,
then [NeetCode's roadmap](https://neetcode.io/) /
[LeetCode](https://leetcode.com/) organized by pattern (two pointers,
sliding window, BFS/DFS, heaps — you now know why those are the
patterns), with CLRS or Skiena below as reference. But notice what
the grind optimizes for, and keep the difference in view: the
companies are testing for the thing this chapter *is*, through a
keyhole.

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
  perfectly with Play 6.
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

**Next:** [Chapter 8 — Networks & the web](../08-internet/), where
Dijkstra's routes start carrying packets, and the machines wire
themselves into one network — accidentally generating the training data
for chapter 11.
