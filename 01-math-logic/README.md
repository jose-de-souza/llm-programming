[Index](../README.md) | Next: [02 Theory of Computation](../02-computation/README.md)

# Chapter 1 — Math becomes mechanical

> *"We ought no longer to regard Logic as a part of Philosophy; it belongs
> to Mathematics."* — the program Boole started in 1854.

## The bridge from high school

Everything in this chapter is high-school algebra with one twist. You know
how to work with equations like `x·y` and `1 − x` over ordinary numbers.
Now restrict every variable to just two values, **0 and 1**, and reread:

| you already know | restricted to {0,1} it means |
|---|---|
| `x·y` (multiplication) | **AND** — 1 only when both are 1 |
| `1 − x` (subtraction) | **NOT** — flips 0 and 1 |
| `x + y − x·y` | **OR** — 1 when at least one is 1 |
| `x² = x` has solutions 0 and 1 | Boole's "fundamental law of thought": only truth values satisfy it |
| checking an identity by plugging in all values | a **truth table** — a complete proof, because there are only finitely many cases |

That last row is the deepest change. In ordinary algebra you can't prove
`(a+b)² = a²+2ab+b²` by plugging in numbers — there are infinitely many.
In Boole's algebra **every theorem can be proven by exhaustive checking**,
which means a machine with no understanding can do mathematics. That is
the seed of everything else in this repository.

Two generations later the stakes rose. Frege (1879) built a complete
symbolic language for *all* mathematical reasoning; Hilbert asked (1928)
whether a mechanical procedure could decide every mathematical question;
and Gödel (1931) proved it cannot — using the trick of encoding statements
as numbers, so arithmetic could talk about itself. Gödel's negative answer
required making "mechanical procedure" precise, and that job (chapter 2)
accidentally invented computer science.

## Play

```bash
python3 play/boolean_algebra.py   # logic as algebra: prove De Morgan by brute force
python3 play/godel_numbering.py   # encode "1+1=2" as one integer and decode it back
```

Things to try:

- In `boolean_algebra.py`, add the **absorption law** `x OR (x AND y) = x`
  and "prove" it. Then state a *false* theorem and watch the checker catch it.
- Implement NAND as `1 − x·y` and convince yourself every other operation
  can be written using only it (chapter 3 depends on this).
- In `godel_numbering.py`, encode a longer formula. Watch the number
  explode — then reflect that your laptop's RAM is one unimaginably large
  Gödel number, decoded billions of times per second.

## The groundbreaking works

- **Boole, *An Investigation of the Laws of Thought* (1854)** —
  [boole/boole-1854-laws-of-thought.pdf](boole/boole-1854-laws-of-thought.pdf).
  Chapters I–III are readable with the bridge above; watch him derive
  `x² = x` on page 49 of the scan.
- **Frege, *Begriffsschrift* (1879)** — the first complete formal logic.
  Notation is alien; read *about* it at the
  [Stanford Encyclopedia of Philosophy](https://plato.stanford.edu/entries/frege/).
- **Gödel, "On Formally Undecidable Propositions" (1931)** — the
  incompleteness theorems. Start with the
  [SEP walkthrough](https://plato.stanford.edu/entries/goedel-incompleteness/);
  the numbering trick you just ran is its engine.

## Going deeper

- 🎬 Veritasium, [*Math's Fundamental Flaw*](https://www.youtube.com/watch?v=HeQX2HjkcNo) —
  Hilbert, Gödel and Turing in one superb hour.
- 📖 Doxiadis & Papadimitriou, *Logicomix* — the foundations crisis as a
  graphic novel; the gentlest possible on-ramp.
- 📖 Hofstadter, *Gödel, Escher, Bach* — the classic deep dive into
  self-reference.
- 📖 Gleick, *The Information* — this chapter through chapter 6 as
  narrative history.

**Next:** [Chapter 2 — Theory of computation](../02-computation/), where
"mechanical procedure" gets a precise definition and a universal machine.
