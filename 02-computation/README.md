[Index](../README.md) | Previous: [01 Math & Formal Logic](../01-math-logic/README.md) | Next: [03 Transistors & Hardware](../03-hardware/README.md)

# Chapter 2 — What "computable" means

In 1936, before any computer existed, a 24-year-old Alan Turing answered
Hilbert's question ("is there a mechanical procedure for deciding every
mathematical statement?") by *defining* mechanical procedure. His
imaginary device has:

- an infinite **tape** of symbols (memory),
- a **head** that reads and writes one symbol at a time,
- a finite set of **states**, and
- a **rule table**: `(state, symbol read) → (symbol to write, move left/right, next state)`.

That's all. Two results from the paper changed the world:

1. **The universal machine.** One fixed machine can simulate *any* other
   machine if you write that machine's rule table onto the tape. Software
   was invented here: the program is data.
2. **Undecidability.** No machine can decide, for every program, whether
   it halts. Computation has hard limits, discovered before it had hardware.

The same year, Alonzo Church reached the same boundary through the lambda
calculus (ancestor of LISP, chapter 5). And in 1937 a master's student
named Claude Shannon showed that Boole's algebra (chapter 1) could be
implemented in relay circuits — the blueprint for building any of this
out of switches, which is chapter 3.

### The high-school bridge

The only prerequisite is a number trick you already half-know. In
school notation, 234 means 2·100 + 3·10 + 4·1 — each position worth
ten times the last. **Binary** is the same idea with 2 instead of 10:
positions are worth 1, 2, 4, 8, … and the only digits are 0 and 1.
So `1011` means 1·8 + 0·4 + 1·2 + 1·1 = **11**. That's the whole
secret: binary is place value with the smallest possible digit set —
which is exactly what you want when (chapter 3) each digit will be
stored by a switch that only knows on and off. Adding 1 works like
school addition too: the rightmost digit goes up, and when a digit
overflows (1+1 = 10) you write 0 and *carry* — the carry being the
star of the machine below.

## The Turing machine, explained

### Why define "mechanical" at all?

Chapter 1 ended with Hilbert asking for a *mechanical procedure* to
decide mathematical questions. To prove such a procedure exists you just
exhibit one; but to prove **none exists** — Gödel's and Turing's goal —
you must first pin down what "mechanical procedure" means, so you can
survey all of them. Turing's move was psychological: watch a human
*computer* (in 1936 that was a job title — a person doing calculations)
and strip away everything inessential. The person reads symbols from
paper, writes symbols, looks back and forth, and keeps a little in mind
("I'm mid-carry"). Paper can be one long strip of squares; "a little in
mind" can be one of finitely many *states*; looking back and forth can
be one square at a time. Nothing a person with unlimited paper and
patience can calculate needs more than that — that claim (the
**Church-Turing thesis**) has survived 90 years of attempts to exceed it.

### The machine itself

So a Turing machine is a rule table. Each rule says:

> **If** you are in state S and the square under the head reads symbol
> X, **then** write symbol Y, move one square left or right, and enter
> state S′.

That's the entire programming language. Here is a complete, real
machine — the one in this chapter's code — that **adds 1 to a binary
number**. The head starts on the rightmost digit, in state `carry`:

| state | reads | → writes | moves | new state |
|---|:-:|:-:|:-:|---|
| carry | `1` | `0` | left | carry |
| carry | `0` | `1` | left | **done** |
| carry | blank | `1` | left | **done** |

(A Turing machine moves on *every* step by definition — in the two
`done` rows the move simply no longer matters, but the code writes
`"L"` there and so does this table, so you can compare them line by
line.)

Why does this work? Adding 1 in binary is exactly school addition with a
carry: the rightmost `1`s turn into `0`s (carry propagates) until you
hit a `0` or run off the end, which turns into `1` (carry absorbed).
Trace it yourself on the tape `1 0 1 1` (eleven), head on the right:

```text
1 0 1 1      state carry, read 1 → write 0, move left
      ^
1 0 1 0      state carry, read 1 → write 0, move left
    ^
1 0 0 0      state carry, read 0 → write 1, DONE
  ^
1 1 0 0      = twelve. 11 + 1 = 12.
```

Work through that trace once by hand — it is the whole concept. There is
no arithmetic unit anywhere: *the machine does not know what numbers
are*. There are only marks, and rules for marks. Meaning is in the eye
of the reader; the mechanism is blind. That is what "mechanical" means,
and every computer since is this plus engineering.

And "every computer" is not a figure of speech — here is the entire
machine from this chapter's code, the part that does all the work:

```python
while state != halt_state:
    symbol = tape.get(head, "_")                 # read the square
    write, move, state = rules[(state, symbol)]  # look up the rule
    tape[head] = write                           # write
    head += {"L": -1, "R": +1}[move]             # move one square
```

Read it slowly: read, look up, write, move, repeat. Four lines, and
the *only* thing that varies between an adder, a parity checker and
(in principle) a web browser is the `rules` table handed in. Keep
those four lines in mind in chapter 4 — the fetch-decode-execute
cycle of a real CPU is this loop wearing work clothes.

Two instincts to recalibrate:

- **The tape is infinite, the machine is not.** The rule table is finite
  and fixed; the tape just never runs out. Infinite memory is what makes
  the *theory* clean; real machines approximate it (and chapter 4's toy
  CPU has 100 cells instead).
- **It never sees the whole tape.** One square at a time, no peeking.
  Anything global (compare two numbers, find a pattern) must be done by
  shuttling back and forth leaving little marks as reminders. Doing the
  exercises below will convince you this is merely *slow*, never
  *impossible* — that's the thesis again.

### The universal machine: software is born here

Each rule table above is one special-purpose machine: an adder, a
copier, whatever. Turing's first bombshell: the rule table itself is
just a finite string of symbols — **so it can be written on a tape**.
He then constructed one fixed machine **U** that, given on its tape (1)
the rule table of any machine M and (2) M's input, simulates M step by
step: U shuttles between the description of M (to look up "what would M
do now?") and a scratch region (tracking M's tape and state), doing
exactly what the rules dictate.

Pause on what that means. Before this, "machine" meant hardware whose
function was fixed in its gears: a loom weaves, an adder adds. U is a
single piece of hardware whose function is **whatever the tape says**.
The distinction between machine and program — hardware and software —
enters the world in this construction. Your laptop is a universal
machine; the apps on it are tapes. And note the quiet corollary, which
becomes chapter 4's headline: *the program and the data sit on the same
tape*, as the same kind of marks. A program is data. (It can therefore
be the **output** of another program — that's what a compiler is,
chapter 5 — or the thing a search engine indexes, chapter 8, or the
thing a model learns to write, chapter 11.)

### The halting problem: what no machine can do

Second bombshell. Since every machine is a finite string, you can ask a
machine questions *about machines*. The most useful one would be: given
machine M and input x, will M ever finish, or loop forever? A reliable
answerer — call it **HALTS(M, x)**, always answering in finite time —
would be the perfect debugging tool. Turing proved it cannot exist, and
the proof fits in a paragraph.

Suppose HALTS exists. Build from it a spiteful machine **D** that, given
any machine description M, does this: ask HALTS(M, M) — "does M halt
when fed *its own description*?" — and then **do the opposite**: if the
answer is "halts," loop forever; if "loops," halt at once. D is easy to
build once you have HALTS (a wrapper and one loop). Now the lethal
question: what does D do when fed **D**? If D(D) halts, then HALTS said
it loops — so D, doing the opposite, loops. If D(D) loops, HALTS said it
halts — so D halts. Both cases contradict. The only unproven assumption
was HALTS, so HALTS is impossible. ∎

(Recognize the shape? "This statement is unprovable" from chapter 1,
rebuilt out of machinery — self-reference weaponized, again.)

This is not a statement about weak computers: no computer, present or
future, with any amount of memory or time, decides halting for all
programs. Undecidability radiates outward from this point to whole
families of questions ("do these two programs do the same thing?",
"does this program ever crash?") — all undecidable in general, which is
why your IDE *warns* and *heuristically checks* but can never fully
verify. Computation was born with its limits already mapped.

### What Shannon added

A Turing machine's rule table is a finite lookup: (state, symbol) in,
(symbol, move, state) out. A state is one of finitely many options — so
it can be encoded in bits; same for symbols. So each step is a function
from bits to bits. Shannon's 1937 thesis showed every such function is
realizable as a circuit of Boolean gates (chapter 1 proved NAND alone
suffices). Bolt that circuit to something that stores the bits between
steps (memory — chapter 3 builds the cross-coupled switch that does it)
and the abstract machine has a wiring diagram. Theory done; next,
matter.

## Play

```bash
python3 play/turing_machine.py          # watch it compute 11 + 1 = 12 in binary
python3 play/turing_machine.py 111111   # bring your own number
```

The script runs three acts:

- **Act 1** — `INCREMENT` computing 11 + 1 = 12, every step and head
  position printed (the trace from the prose, live).
- **Act 2** — a *different* rule table, `PARITY` (stamps `E` or `O`
  on the tape for an even/odd count of 1s), pushed through the
  **unchanged** `run()`. One mechanism, two machines: the moment
  software separates from hardware. (To be precise: `run()` plays
  U's part from *outside* the model; Turing's bombshell was that one
  fixed rule table *inside* the model can do `run()`'s job, reading
  the other machine's table off the tape.)
- **Act 3** — the `LOOPER` table, which provably never halts, run
  with a 1000-step budget. The budget gives up; it does not *decide*.
  The gap between "gave up" and "knows" is the halting problem, made
  tactile.

Things to try:

- Predict before running: how many steps does `INCREMENT` take on
  `111111`? (Count the carries: six 1s flip, then one final write —
  the chapter claims 7.) Check with
  `python3 play/turing_machine.py 111111`.
- Write `DECREMENT` (borrow instead of carry). Mirror image of
  `INCREMENT` — three rules.
- Write a machine that tests whether the input *ends in 0* (i.e. is
  even). One state suffices — compare that with `PARITY`'s two, and
  you've discovered that states are the machine's only memory.
- Change `LOOPER`'s budget to a million. Feel how the answer doesn't
  improve, only the wait — that's undecidability from the inside.
- Hard mode: binary **addition** of two numbers separated by a `+`
  symbol on the tape. You will feel *why* the definition captures all
  computation — and why nobody programs this way (chapter 5 exists
  for a reason).

## The groundbreaking works

- **Turing, "On Computable Numbers, with an Application to the
  Entscheidungsproblem" (1936)** —
  [turing/turing-1936-on-computable-numbers.pdf](turing/turing-1936-on-computable-numbers.pdf).
  Section 1-2 define the machine you just played with, almost
  recognizably. Scans of his other papers: [Turing Archive](https://turingarchive.kings.cam.ac.uk/).
- **Shannon, "A Symbolic Analysis of Relay and Switching Circuits"
  (1938)** —
  [shannon/shannon-1938-symbolic-analysis-relay-switching.pdf](shannon/shannon-1938-symbolic-analysis-relay-switching.pdf).
  Called the most influential master's thesis ever written: chapter 1's
  algebra turned into circuit design rules.
- **Church (1936)** — the lambda-calculus route to the same results;
  context at [SEP: The Church-Turing Thesis](https://plato.stanford.edu/entries/church-turing/).

## Going deeper

- 🎬 [Computerphile](https://www.youtube.com/@Computerphile) — Turing
  machines, the halting problem, and busy beavers.
- 📖 Petzold, *The Annotated Turing* — the 1936 paper reprinted in full
  with a guided tour around every paragraph. The single best companion to
  this chapter.
- 📖 Sipser, *Introduction to the Theory of Computation* — the standard
  textbook when you want proofs.

**Next:** [Chapter 3 — Transistors](../03-hardware/), where the switch
Shannon reasoned about shrinks from a relay to a grain of silicon — and
you get the soldering iron out.
