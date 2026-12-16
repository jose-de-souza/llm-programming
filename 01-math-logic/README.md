[Index](../README.md) | Previous: [00 The Python Language](../00-python/README.md) | Next: [02 Theory of Computation](../02-computation/README.md)

# Chapter 1 — Math becomes mechanical

> *"On the principle of a true classification, we ought no longer to
> associate Logic and Metaphysics, but Logic and Mathematics."*
> — Boole, *The Mathematical Analysis of Logic* (1847), the program his
> 1854 *Laws of Thought* completed.

### The high-school bridge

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

## Boolean algebra, explained

### Propositions and truth values

Boole's starting observation is that a sentence like *"it is raining"* is
either true or false, and that this is the **only** property of the
sentence that logic cares about. Its topic, its grammar, its poetry — all
irrelevant. So replace every sentence by a single symbol, say `x`, whose
value is **1 if the sentence is true and 0 if it is false**. A sentence
reduced this way is called a *proposition*, and the 0-or-1 value is its
*truth value*.

This is a brutal compression, and that is the point. Once sentences are
numbers, *reasoning about sentences* becomes *calculating with numbers* —
and calculation, unlike reasoning, does not require understanding.

### The three operations

Compound sentences are built from simple ones with the words **not**,
**and**, **or**. Each of these becomes an operation on truth values:

**NOT** (written `¬x`, or in Boole's arithmetic style `1 − x`) flips the
value. If *"it is raining"* is true (1), *"it is **not** raining"* is
false (0), and vice versa. There is nothing more to it:

| `x` | `¬x` |
|:-:|:-:|
| 0 | 1 |
| 1 | 0 |

**AND** (written `x ∧ y`, arithmetically `x·y`) is true only when *both*
parts are true. *"It is raining **and** it is cold"* commits you to both;
one false part sinks the whole sentence. Notice the arithmetic actually
works: the only way a product of 0s and 1s equals 1 is if every factor
is 1.

| `x` | `y` | `x ∧ y` |
|:-:|:-:|:-:|
| 0 | 0 | 0 |
| 0 | 1 | 0 |
| 1 | 0 | 0 |
| 1 | 1 | 1 |

**OR** (written `x ∨ y`) is true when *at least one* part is true —
including when both are. This trips people up because everyday "or" is
often exclusive ("soup or salad" means not both). Logic's OR is
inclusive; the exclusive version gets its own name below.

| `x` | `y` | `x ∨ y` |
|:-:|:-:|:-:|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 1 |

These little tables are called **truth tables**, and they are the
central tool of the whole subject: a truth table *is* the meaning of an
operation. Two expressions with the same truth table are the same thing
in logic, no matter how differently they are written — just as `2+2`
and `2·2` are the same number.

One more operation deserves a name now because the rest of the course
leans on it. **XOR** (exclusive or, `x ⊕ y`) is true when the parts
*differ* — "one or the other but not both":

| `x` | `y` | `x ⊕ y` |
|:-:|:-:|:-:|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 0 |

Look at that table again: it is **one-bit addition**. 1+1 = 2, which in
binary is `10` — a 0 in this column, carry the 1. XOR gives the sum bit
and AND gives the carry bit, and that observation (Shannon's, chapter 2)
is why a pile of logic gates can do arithmetic (chapter 3). Addition is
not something extra a computer knows; it *is* logic.

### Proving things by exhaustion

Here is a claimed law of logic, one of **De Morgan's laws**:

> *not (x and y)* is the same as *(not x) or (not y)*.

In words: "they're not both guilty" means "at least one of them is
innocent." Plausible — but in logic you never have to settle for
plausible. There are two variables, each 0 or 1, so there are exactly
**four** possible worlds. Check them all:

| `x` | `y` | `x ∧ y` | `¬(x ∧ y)` | | `¬x` | `¬y` | `¬x ∨ ¬y` |
|:-:|:-:|:-:|:-:|---|:-:|:-:|:-:|
| 0 | 0 | 0 | **1** | | 1 | 1 | **1** |
| 0 | 1 | 0 | **1** | | 1 | 0 | **1** |
| 1 | 0 | 0 | **1** | | 0 | 1 | **1** |
| 1 | 1 | 1 | **0** | | 0 | 0 | **0** |

The two bold columns are identical, so the two expressions are equal —
**proved**, with no cleverness, no insight, no flash of genius. Keep
the picture that comes with this: each row of a truth table is one
*possible world*, and with n propositions there are exactly 2ⁿ of
them. A theorem is a sentence that holds in every world; a false law
is convicted by naming the one world where it fails — which is
exactly what the play's prover prints when you lie to it. Any
proposed law with *n* variables can be settled the same way by checking
2ⁿ rows. Contrast school geometry, where a proof had to be *found*;
here a proof can be *ground out*. This is the first mathematics in
history where a machine with no understanding whatsoever can verify
every theorem — remember that when you reach chapter 9, where machines
start *finding* the patterns too.

### Calculating with logic: the useful laws

Because Boolean expressions are just expressions, they can be
*rearranged* like school algebra, and most of the familiar rules carry
over (every one of these is provable by the truth-table method above):

| law | AND form | OR form |
|---|---|---|
| commutative | `x ∧ y = y ∧ x` | `x ∨ y = y ∨ x` |
| associative | `(x ∧ y) ∧ z = x ∧ (y ∧ z)` | same with ∨ |
| distributive | `x ∧ (y ∨ z) = (x ∧ y) ∨ (x ∧ z)` | `x ∨ (y ∧ z) = (x ∨ y) ∧ (x ∨ z)` ← no ordinary-algebra analogue! |
| identity | `x ∧ 1 = x` | `x ∨ 0 = x` |
| annihilator | `x ∧ 0 = 0` | `x ∨ 1 = 1` |
| **idempotence** | `x ∧ x = x` | `x ∨ x = x` |
| complement | `x ∧ ¬x = 0` (contradiction) | `x ∨ ¬x = 1` (excluded middle) |
| De Morgan | `¬(x ∧ y) = ¬x ∨ ¬y` | `¬(x ∨ y) = ¬x ∧ ¬y` |

Idempotence is the law Boole himself made the cornerstone: written
arithmetically it says `x·x = x`, i.e. **x² = x** — an equation that
ordinary numbers satisfy only for 0 and 1. Boole read that backwards:
the algebra of thought *is* ordinary algebra, restricted to exactly the
numbers for which `x² = x` holds. That one equation is why this chapter
could open with a high-school bridge at all.

What are the laws *for*? Simplification. Take this condition:

> alarm = (door open AND night) OR (door open AND night AND motion)

Let `d` = door open, `n` = night, `m` = motion: `(d ∧ n) ∨ (d ∧ n ∧ m)`.
Factor out `d ∧ n` using distributivity: `(d ∧ n) ∧ (1 ∨ m)`. But
`1 ∨ m = 1` (annihilator), and `(d ∧ n) ∧ 1 = d ∧ n` (identity). So the
whole thing is just **`d ∧ n`** — the motion sensor was logically
irrelevant, and the algebra found that out mechanically. This law, by
the way, has a name — **absorption**: `x ∨ (x ∧ y) = x`. Do this with
three symbols and it's a party trick; do it with the millions of gate
expressions in a CPU design and it is an industry (it's called *logic
synthesis*, and it is how chips are designed today — by exactly these
rewrite rules, applied by programs).

### One operation to rule them all

A striking consequence of the laws: you don't need all three operations.
De Morgan lets you build OR out of AND and NOT (`x ∨ y = ¬(¬x ∧ ¬y)`),
so {AND, NOT} suffices. One can go further. Define **NAND** ("not and"):
`x NAND y = ¬(x ∧ y)`. Then:

- `¬x = x NAND x` — (by idempotence, `x ∧ x = x`, so NANDing a thing
  with itself just negates it);
- `x ∧ y = ¬(x NAND y) = (x NAND y) NAND (x NAND y)`;
- and OR follows via De Morgan: `x ∨ y = (¬x) NAND (¬y)`.

So **every logical expression whatsoever can be written using only
NAND**. This sounds like a curiosity and is actually the economic
foundation of the computer industry: a factory that can mass-produce
*one* reliable two-input device can build anything (a NAND is two
transistors — you will solder the equivalent in chapter 3, and build an
adder from nothing but `nand()` in chapter 3's code).

### Where it cracked: Frege, Hilbert, Gödel

Boole mechanized the logic of *whole propositions*, but can't express
the inner structure of "**every** number has a successor" — the word
*every* ranges over infinitely many cases, so no finite truth table can
check it. Frege (1879) fixed that by adding **quantifiers** (∀ "for
all", ∃ "there exists"), producing a symbolic language strong enough to
state all of mathematics. Hilbert then asked the natural question
(1928): is there a mechanical procedure — truth-table-like, no insight
required — that decides *every* statement in such a language?

Gödel (1931) shattered the larger hope behind that question, with a
trick you can run yourself in this chapter's second script: assign
every symbol a number, then encode a whole formula as a single
(enormous) integer, so that *statements about numbers can refer to
statements* — including themselves.

The encoding is small enough to do at the kitchen table. Give each
symbol a code — say `S` (successor, "+1") is 2 and `0` is 1 — then
write the codes as *exponents on the primes in order*. The numeral
`S0` (that is, 1) becomes

```
g("S0") = 2^code(S) · 3^code(0) = 2² · 3¹ = 12
```

and 12 is recoverable: factor it (12 = 2·2·3), read off the
exponents (2, 1), look up the codes — `S`, `0`. School's unique-
factorization theorem guarantees the trip back is never ambiguous.
Scale the same move up and the full statement `S0+S0=SS0` ("1+1=2")
becomes 2²·3¹·5⁴·7²·11¹·13³·17²·19²·23¹ = 21,311,448,365,707,500 —
one integer that *is* the statement. And now the payoff: questions
about formulas become arithmetic about numbers. The script's
`is_equation(g)` decides whether a formula contains `=` using
nothing but division and remainders on g — it never sees a string.
Gödel pushed the same move to its limit ("this number encodes a
formula that has a proof" is also, monstrously, just arithmetic),
then built a statement that, decoded, says "this statement is
unprovable," and the trap snaps shut: if it's provable the system
proves a falsehood, and if it's
unprovable it is a truth the system cannot reach. So no consistent
axiom system can prove everything true — **completeness** is dead.

But Hilbert's question proper — is there a mechanical *decision
procedure*? — survived Gödel by five years. Answering it required
something nobody had: a precise definition of "mechanical procedure."
Church and Turing supplied one in 1936 and proved the answer is no —
and Turing's definition turned out to be a design for a computer.
That is chapter 2.

## Play

```bash
python3 play/boolean_algebra.py   # logic as algebra: prove De Morgan by brute force
python3 play/godel_numbering.py   # encode "1+1=2" as one integer and decode it back
```

Each script is a sequence of printed "acts" staging the prose above:

- **boolean_algebra.py** — the three operations as arithmetic, with
  truth tables printed; De Morgan, idempotence and distributivity
  proven by exhausting all worlds; a *false* law caught, with the
  exact counterexample world printed; NOT/AND/OR rebuilt from NAND
  alone and verified; and a one-bit adder — carry = AND, sum = XOR —
  computing 1+1 = 10.
- **godel_numbering.py** — the `2² · 3¹ = 12` encoding done by hand;
  "1+1=2" turned into one 17-digit integer and factored back; and
  `is_equation(g)`, a question about a *formula* answered with
  nothing but arithmetic on its *number*.

Things to try:

- In `boolean_algebra.py`, add the **absorption law**
  `x OR (x AND y) = x` and prove it. Then invent your own plausible
  lie and watch the prover name the world that kills it.
- Build **XOR from NAND alone** and prove it equal to `(x + y) mod 2`.
  (Chapter 3's adder builds XOR from NANDs too, spending six; the
  minimal recipe needs only four — finding it is the exercise.)
- Predict, then check: the Gödel number of `SS0+SS0=SSSS0` ("2+2=4",
  13 symbols) has how many digits? Encode it and count —
  `len(str(godel_number("SS0+SS0=SSSS0")))`. The chapter claims 29.
  Then reflect that your laptop's RAM is one unimaginably large
  Gödel number, decoded billions of times per second.
- Write `is_sum(g)` in the style of `is_equation` (does the formula
  mention `+`?) — one line, and you've reproduced the move Gödel
  industrialized.

## The groundbreaking works

- **Boole, *An Investigation of the Laws of Thought* (1854)** —
  [boole/boole-1854-laws-of-thought.pdf](boole/boole-1854-laws-of-thought.pdf).
  Chapters I–III are readable with the bridge above; watch him derive
  `x² = x` on page 49 of the scan. (One honest note: Boole's own `+`
  was *exclusive* — he only allowed adding things that can't overlap,
  and patched the gaps with subtraction. The clean inclusive OR used
  in this chapter is the polish of his successors, Jevons and Peirce.
  The scan shows a system being born, not the finished textbook.)
- **Frege, *Begriffsschrift* (1879)** — the first complete formal logic.
  Notation is alien; read *about* it at the
  [Stanford Encyclopedia of Philosophy](https://plato.stanford.edu/entries/frege/).
- **Gödel, "On Formally Undecidable Propositions" (1931)** — the
  incompleteness theorems. Start with the
  [SEP walkthrough](https://plato.stanford.edu/entries/goedel-incompleteness/);
  the numbering trick you just ran is its engine.

## Going deeper

- 🎬 Veritasium, [*Math's Fundamental Flaw*](https://www.youtube.com/watch?v=HeQX2HjkcNo) —
  Hilbert, Gödel and Turing in one superb half-hour.
- 📖 Doxiadis & Papadimitriou, *Logicomix* — the foundations crisis as a
  graphic novel; the gentlest possible on-ramp.
- 📖 Hofstadter, *Gödel, Escher, Bach* — the classic deep dive into
  self-reference.
- 📖 Gleick, *The Information* — this chapter through chapter 8 as
  narrative history.

**Next:** [Chapter 2 — Theory of computation](../02-computation/), where
"mechanical procedure" gets a precise definition and a universal machine.
