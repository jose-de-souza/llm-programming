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

## Play

```bash
python3 play/turing_machine.py          # watch it compute 11 + 1 = 12 in binary
python3 play/turing_machine.py 111111   # bring your own number
```

The entire "CPU" is the three-line rule table `INCREMENT`. Things to try:

- Write `DECREMENT` (borrow instead of carry).
- Write a machine that tests whether its input has an even number of 1s.
- Hard mode: binary **addition** of two numbers separated by a `+` symbol
  on the tape. You will feel *why* the definition captures all computation
  — and why nobody programs this way (chapter 5 exists for a reason).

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
