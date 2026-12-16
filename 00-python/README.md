[Index](../README.md) | Next: [01 Math & Formal Logic](../01-math-logic/README.md)

# Chapter 0 — The Python language: power with the safety on

This chapter is numbered 0 because Python counts from 0 — and because
it comes before the story begins. Chapters 1 through 5 speak Python
whenever they want to show you an idea without ceremony, and chapters
10 and 11 return to it to drive PyTorch; this is where you learn to
read and speak it yourself — all of it that the course uses, so that
nothing later slows you down and nothing later is left to an outside
tutorial. If you already write Python daily, skim the high-school
bridge below, run the plays once (at least one surprise is waiting in
each), and move on.

The language has a founding legend, and it happens to be true. In
December 1989, Guido van Rossum — a programmer at CWI, the Dutch
national research institute in Amsterdam — found himself with a quiet
Christmas break and started a hobby project: a scripting language for
the distributed operating system his group was building, taking the
best ideas from ABC, a teaching language he'd helped build at the same
institute (indentation for structure, powerful built-in data types)
and fixing what had doomed it (ABC was a closed world; Python would be
open and extensible). He named it after *Monty Python's Flying
Circus*, not the snake. The first public release went out in February
1991, and Python's first appearance in print came that same year — a
CWI Quarterly paper by van Rossum and Jelke de Boer, included in this
chapter, which presents the newborn language in a sentence as modest
as origins get: *"Python is a versatile interpreted language
developed by the first author."* Thirty-five years later, the
versatile interpreted language runs the AI era: PyTorch, which
trains the models of chapters 10 and 11, is driven from Python by
essentially everyone in the field.

Why does the course need both Python *and* C (chapter 6)? Because they
sit at opposite ends of the same bargain, and the course's whole method
is to walk you from one end to the other. **Python hides the machine
and checks everything**: you think in objects and names, mistakes stop
the program loudly at the exact line, and you pay for the comfort in
speed — a plain Python loop runs tens to hundreds of times slower
than the same loop in C. **C shows you the machine and checks
nothing**: you think in bytes and addresses, you get the hardware's
full speed, and mistakes corrupt silently. Python is power with the
safety on. That is exactly what you want while the *ideas* — logic,
Turing machines, toy CPUs — are the hard part. When the machine
itself becomes the subject, chapter 6 takes the safety off.

One more thing to know before you start: the Python interpreter —
the program that reads your `.py` file and makes it happen — **is
itself a C program**. Every list you append to is C managing memory
on your behalf; every loud `TypeError` is a check C was paid to run.
This course's two languages aren't rivals; they're the same tower seen
from the top and from the basement, and by chapter 11 you'll have
visited both floors of the AI era's actual workshop: Python
orchestrates, C (and its descendant CUDA) executes.

### The high-school bridge

One mental picture carries the whole language: **values are objects
floating in one big space, and names are sticky labels tied to them
with string.** `x = 42` does not fill a box named x with 42; it ties
the label `x` onto the object `42`. `y = x` ties a *second* label
onto the *same* object — nothing is copied. A list, a function, a
number: all objects; anything can be labeled, and one object can wear
any number of labels. Keep asking "which object is this label on,
and does anything else share it?" and Python has no mysteries left —
only consequences, which the plays below print live. (Chapter 6 will
hand you the opposite picture — memory as a street of numbered
mailboxes — and the contrast between the two is the most instructive
thing in the whole course's tooling.)

## Python, explained slowly

### A conversation, not a ceremony

Type `python3` in a terminal and you get a prompt — the REPL
(read-evaluate-print loop). Type an expression; Python answers:

```
>>> 2 + 3
5
>>> "ha" * 3
'hahaha'
>>> len("transformer")
11
```

No files, no compiling, no main function: the shortest distance
between a question and its answer of any tool in this course. The REPL
is where Python is *learned* — every claim in this chapter can be
checked there in five seconds, and the habit of checking is worth
more than the chapter. Two helpers live there: `help(len)` explains
anything, and `dir("abc")` lists everything a string can do. (When
you're done, `exit()` — or Ctrl-D — hands the terminal back; everyone
gets trapped in their first REPL once.) A `.py` file is nothing more
than the same statements saved for replay: `python3 names.py` runs
them top to bottom.

### Names are labels, not boxes

Here is the sentence that prevents years of confusion: **assignment
never copies an object — it ties on another label.** Watch what that
means when the object can change:

```python
a = [1, 2, 3]
b = a            # second label, SAME list
b.append(4)
print(a)         # [1, 2, 3, 4]  — "a" changed, though no line mentioned a
```

A value changed through a different name. In C this is the pointer
experience, achieved with `&` and `*` and visible in the syntax; in
Python it is the *default*, invisible, every time two names share one
mutable object. The cure, when you want an independent copy, is to
ask for one explicitly: `b = list(a)` (or the slice `a[:]`).

Since one object can wear many labels, Python offers two different
equality questions. `a == b` asks *do these contain the same
values?*; `a is b` asks *are these literally the same object?* Two
separately built `[1, 2, 3]` lists are `==` but not `is`. Behind
`is` sits `id(obj)` — a number identifying the object (in the
standard interpreter, in fact, its memory address: chapter 6's
street, peeking through the floorboards).

The second load-bearing distinction: **mutation vs rebinding.**
`b.append(4)` *mutates* — changes the object, visibly through every
label tied to it. `b = b + [4]` *rebinds* — builds a new list and
moves the label `b` onto it, leaving `a` behind on the old one.
Nearly every "spooky action at a distance" bug in Python is these
two confused, and `play/names.py` stages both side by side
(including the booby trap that `b += [4]` mutates while `b = b + [4]`
rebinds).

And who cleans up? Nobody — visibly. The interpreter counts the
labels on every object, and when the count falls to zero the object
is reclaimed automatically (`names.py` act 5 watches the count move
with `sys.getrefcount`). Compare chapter 6, where every `malloc` is
a debt and forgetting a `free` is a leak: Python's garbage collector
is that entire discipline, done for you, at a price in speed and
control. Safety on.

### The shapes of data

Five built-in shapes, plus three bit players waiting at the end of
the section, cover this course and most of all Python ever written.
The first is an old friend behaving strangely: **int**.
C's `int` will be a fixed row of mailboxes — 32 bits, silent
overflow past ~2.1 billion. Python's int simply *grows*:

```python
>>> 2 ** 100
1267650600228229401496703205376
```

Exact, to the last of its 31 digits, and `2 ** 1000` (302 digits)
is just as happy. Chapter 1 leans on this immediately: Gödel
numbering encodes whole statements as single integers of absurd
size, and Python doesn't blink. One habit of the arithmetic to note:
`/` always answers in float — `7 / 2` is `3.5` — so whole-number
division has its own sign, `//`, which floors: `7 // 2` is `3`.
Chapter 1's Gödel decoder peels primes off a number with exactly
that (`g //= p`, divide in place), and chapter 11 sizes its
attention heads with `C // N_HEAD`.

**str** holds text — and refuses to be edited. `s.upper()` returns
a *new* string; `s[0] = "H"` raises `TypeError: 'str' object does
not support item assignment`. Mark the failure mode: a loud, named
error at the exact line. Chapter 6 shows you the alternative —
a C string edited out of bounds answers with silence and a changed
bank balance.

**list** is the workhorse row: `primes.append(11)` grows it forever,
no size declared; `primes[1:3]` slices a copy; `primes[-1]` counts
from the end. In chapter 7 you will build this exact object in C —
`dynamic_array.c` — and discover what `append` really costs:
malloc, copy, free, by hand.

**dict** is Python's crown jewel: look up by *name* instead of
position, near-instantly, at any size.

```python
age = {"ada": 36, "alan": 41}
age["grace"] = 85
"alan" in age          # True
```

The language itself runs on it — every module and object keeps its
names in one. (And a miss needn't be an error: `age.get("alonzo", 0)`
answers 0 instead of raising when the name is absent — chapter 2's
Turing machine reads its infinite tape exactly this way, every
untouched cell just an absent key answering blank.) It will also be
the single most useful tool in your early chapters (counting words,
mapping states to actions), and
chapter 7 builds the machine itself in C (`hash_table.c`) to show
why the lookup is fast.

**tuple** is a frozen list, `(3, 4)`, whose party trick is
unpacking: `x, y = point`, and the no-temporary swap `a, b = b, a`
(chapter 6 does that job with two pointers and three lines).

And the three bit players. **float** holds decimal numbers —
`loss = 2.303` — as binary fractions that cannot quite say 1/10
(the Things to try below stages the famous demonstration); it is
what every neural network in chapters 10-11 computes in. **bool**
is just `True` and `False`, what every comparison returns.
**set** is a dict with no values — only keys, only uniqueness:
`sorted(set(text))` is how chapter 11's mini_gpt.py discovers its
alphabet, every distinct character of the corpus, in one move.

Underneath them all, one uniformity: **everything is an
object.** `type(42)` is `int`, `type(len)` is a function type, and
`type(type(42))` is `type` — even types are objects. File that fact
away: it falls due twice below, when functions turn out to be values
you can label and store, and when classes close the case.

### Indentation is the syntax

Where C will use `{ braces }`, Python uses the indentation itself:

```python
def classify(n):
    if n % 2 == 0:
        print(n, "is even")
    else:
        print(n, "is odd")
```

The colon announces a block; the indented lines *are* the block; the
block ends where the indentation does. This came straight from ABC,
on an observation that still holds: readers parse programs by their
layout anyway, so the layout may as well be the truth. The practical
rules are two: pick one indent (four spaces is the universal
convention) and never mix tabs with spaces. In exchange, every piece
of Python you'll ever read — including every Python play in
chapters 1-5 — is shaped the same way.

The rest of the control vocabulary reads almost as English, so a
glance is enough: `for item in items:` walks any collection
directly (no index ceremony — and when you *do* want numbers,
`range(5)` counts 0..4, from 0 like the chapter); `while cond:`
repeats; `def name(args):` makes a function; `return` hands back a
value. A longer decision is a chain — `if` … `elif` … `else`, each
arm its own block — and `break` jumps out of the nearest loop:
`while True:` with a `break` at the finish line is how chapters 1
and 11 write "loop until done" (chapter 4's toy CPU escapes its own
`while True:` with a `return` instead — the fetch-execute loop runs
until the HALT instruction says stop). Conditions are built with the
plain words `and`, `or` and
`not` (no symbols), and each condition is itself a value — a `bool`
from the shapes section, storable like any other. For the small
cases there is even a one-line fork, an *expression* with a
condition in the middle — `label = "even" if n % 2 == 0 else "odd"`
— which the later chapters use freely mid-line.

### The everyday grammar

Six small constructions carry nearly every Python file in this course;
none is deep, all are load-bearing, and `play/everyday.py` stages all
six. Four of them fit in this section; the other two — errors and
files — earn sections of their own just below. First, **f-strings**
— sentences with holes in them:

```python
name = "ada"; score = 19 * 8
f"{name} scored {score}"      # 'ada scored 152'
loss = 2.302585; step = 7
f"{loss:.3f}"                 # '2.303'  — 3 decimals
f"step {step:5}"              # 'step     7' — aligned, width 5
```

The `f` before the quote turns `{braces}` into holes; any expression
may stand in a hole, and after a colon come width and precision.
One more hole-mark earns its keep: `!r` shows a value as Python
would write it, quotes and all — with `word = "ada"`, `f"{word!r}"`
is `"'ada'"` — which is how this chapter's plays print strings
unambiguously. Every training loop in chapters 10-11 prints its
progress with exactly this grammar.

**Slices** fetch any piece of a sequence by address: with
`s = "transformer"`, `s[:5]` is `'trans'` (the end index is
excluded), `s[-6:]` is `'former'` (negatives count from the end),
`s[::2]` takes every second letter and `s[::-1]` reverses. A slice
always *builds a new object* — which is why `a[:]` doubled as the
explicit-copy spell back in the names-are-labels section.

**Comprehensions** fold a loop into one readable line:

```python
[n * n for n in range(6)]              # [0, 1, 4, 9, 16, 25]
[n for n in range(10) if n % 2 == 0]   # [0, 2, 4, 6, 8]
words = ["attention", "is", "all"]
{w: len(w) for w in words}             # {'attention': 9, 'is': 2, 'all': 3}
```

Read them left to right — *build n·n, for each n, keeping those
where…* — and you can read half the course's Python at a glance.
Drop the brackets when the result feeds straight into a function
call and you have a *generator expression* — `all(n % p for p in
found)` is how chapter 1 tests a prime — the same shape, handing
over items one at a time instead of building the whole list first.
Finally, **enumerate and zip** walk collections with company:
`for i, w in enumerate(words):` hands you index and item together,
`for a, b in zip(xs, ys):` walks two lists in lockstep, and the
paired names in the `for`-line are tuple unpacking doing the work.

### When it goes wrong: errors are objects

The chapter's title promises a safety; here is the mechanism. A
failure in Python is an **exception** — a real object, with a type
and a message, that flies up through the program until something
catches it or it reaches the top and prints the traceback:

```python
try:
    n = int("ten")
except ValueError as e:
    print("not a number:", e)
```

`try:` guards the risky lines; `except ValueError:` catches exactly
that error and no other — a typo'd name or a broken list index would
still fly, loudly, as they should. And your own code can *refuse* bad
input the same way: `raise ValueError(f"rate must be 0-100, got
{r}")` stops the program at the lie instead of three screens past it.
That one verb is the "safety on" of the chapter title: chapter 6's C
will accept the bad value, corrupt something, and say nothing.

### Files, modules, and the batteries

Reading and writing files rides one idiom, worth copying exactly:

```python
with open("notes.txt") as f:
    for line in f:
        ...
```

`with` opens the file, ties the label `f`, and **guarantees the
close** when the block ends — even if an exception flies through the
middle. Chapter 11's `mini_gpt.py` opens its training text inside
this exact `with` — reading it in one gulp, `f.read()`, instead of
line by line.

An `import` ties a label to a whole file of code: `import sys` makes
`sys.getrefcount` reachable; `import torch.nn as nn` (chapter 11's
actual line) ties a shorter label of your choosing; and `from
itertools import product` (chapter 1's actual line) reaches inside a
module and ties a label to one name only. Python ships with a
famously large standard library ("batteries included" is the
community's own slogan) — `math`, `random`,
`argparse` (which gives the course's bigger plays their `--flags`) —
and `import` is also how your own files see each other. One idiom in
every play deserves decoding now:

```python
if __name__ == "__main__":
    main()
```

A file being *run* is named `"__main__"`; a file being *imported* is
named after itself. So this line means "run the show only when I'm
the script, not when someone borrows my functions" — it is why
chapter 1's prover can be imported by your own experiments without
the whole play performing itself first.

### Functions are values

A `def` does two things: builds a function object and ties a label
to it. Everything from the names-are-labels section therefore
applies to *code*:

```python
def add(a, b): return a + b
def sub(a, b): return a - b
def mul(a, b): return a * b

plus = add          # second label on the same function
plus(7, 5)          # 12

ops = {"+": add, "-": sub, "*": mul}
ops["+"](7, 5)      # 12 — code chosen by data, at runtime
```

That dict of functions is a **dispatch table** — one call site,
many behaviours, selected by a key. Chapter 4's toy CPU does this
job with a chain of `if`/`elif` — turning it into a dispatch dict
is a lovely exercise once you've met it — and chapter 6 builds the
same table from raw function addresses (`int (*op)(int, int)` —
Python's `plus = add` with the safety off). And handing a function
*to* a function is the **callback**: `sorted(words, key=len)` hands
`sorted` your notion of what matters, exactly as chapter 6 hands
`qsort` a comparator. (`lambda w: w[-1]` is just a def too small to
deserve a name.)

Function arguments follow the label rule too, and it settles a
question that confuses every newcomer in every language: *will the
function change my variable?* Python copies neither the object
(C's photocopy rule) nor an address you can see — it ties the
parameter name, as a new label, onto the argument object. So:
**mutation inside the function is visible outside; rebinding never
is.** `grow(lst)` doing `lst.append(4)` changes your list;
`replace(lst)` doing `lst = [9]` just moves a local label.
`play/functions.py` runs both, then springs the chapter's other
booby trap: a default value like `def register(name, roster=[])`
is built *once*, at `def` time, and shared by every call that omits
it — the roster remembers. The idiom that fixes it (`roster=None`,
make the fresh list inside) is in the same act.

One more verb a `def` can learn: swap `return` for **yield** and the
function becomes a *generator* — it hands over one value, pauses with
all its labels intact, and resumes from that exact spot when asked
for the next. `for p in primes():` can therefore walk a sequence
with no end: chapter 1 draws an unlimited supply of primes from one
for Gödel numbering, and chapter 11's mini_gpt streams its generated
text out of one, a character at a time. A generator expression (the
bracketless comprehension of the everyday grammar) is the same idea
without the ceremony.

And three small marks you'll meet on later `def`s, so that none
surprises you: a **type hint** — `def godel_number(formula: str) ->
int:` (chapter 1's actual line) — annotates what goes in and what
comes out, documentation the interpreter reads right past; `*args`,
as in chapter 3's `def cost(f, *args):`, collects however many
arguments arrive into one tuple — and the same star at a call site
scatters it back out: `f(*args)`, the very next line of that file,
passes them along separately; and `global CALLS` (the same file)
declares that a name assigned inside a function belongs to the whole
file — Python making an unusual choice loud.

### Classes: the sixth shape

The five built-in shapes run out the moment your data has structure
of its own — an account is an owner *and* a balance *and* the verbs
that fit them. A **class** adds a sixth shape: data plus its
functions, under one name.

```python
class Account:
    def __init__(self, owner):      # runs at birth
        self.owner = owner
        self.balance = 0

    def deposit(self, amount):
        if amount <= 0:
            raise ValueError("deposit must be positive")
        self.balance += amount

ada = Account("ada")
ada.deposit(100)
```

Three facts demystify the whole syntax. **One**: `__init__` runs at
the object's birth, and `self` *is* the object — not magic, just the
first argument, which the dot syntax fills in (`ada.deposit(100)` is
literally `Account.deposit(ada, 100)`; `play/objects.py` runs one
deposit each way, and both land in the same balance). **Two**:
methods whose names wear double underscores — **dunders** — are how
your shape plugs into the language itself: define `__repr__` and
`print` shows your object properly; define `__len__` and
`__getitem__` and your shape speaks `len()`, `[]`, slices and `for`,
exactly like the built-ins — because the built-ins are classes too,
and `"abc".upper()` was a method call all along.
**Three**: `class Savings(Account):` **inherits** — a
Savings *is* an Account, keeps every verb it doesn't rewrite, and
adds its own. When the child needs its own `__init__`, its first
line is `super().__init__(...)` — run the parent's birth first, then
add my part — and `play/objects.py` acts that out too.

That third fact is the key that opens chapters 10 and 11. PyTorch
ships a base class, `nn.Module`, with the training machinery built
in; you write `class MiniGPT(nn.Module):`, fill `__init__` with your
layers (its first line that same `super().__init__()`) and
`forward()` with your arithmetic, and inherit the rest.
When you meet it, there will be no new syntax left to learn — only
ideas. (You'll also meet exactly one **decorator** in the course,
`@torch.no_grad()`: a function wrapped around a function, readable as
"run this one with gradient-tracking off." That's the entire story.)

### The deal, stated honestly

Python's side of the bargain, collected: every operation checked at
runtime, every failure a loud named exception with a line number
(read tracebacks bottom-up — the last line names the error, the
lines above it name the path there), memory reclaimed automatically,
and data structures of professional quality built into the syntax.

The price, in the same honesty: **speed**. Every `+` must first ask
"what types are these?", every name must be looked up, every object
carries bookkeeping. A plain Python loop typically runs tens to
hundreds of times slower than its C twin. Why doesn't the AI
industry care? Because of the two-language pattern this course walks
you into: the *orchestration* — load data, build the model
description, run the training loop — is a few thousand slow,
readable Python decisions, while the *arithmetic* — billions of
multiplications per second — happens inside compiled C/CUDA that
Python merely points at. PyTorch in chapter 11 is precisely this:
Python as the cockpit, C as the engine. When a chapter of this course
needs the ideas fast, it uses Python; when it needs you to *see the
machine*, it uses C; when it needs both, Python holds the wheel and
C does the driving.

### A pocket phrasebook of Python

1. Names are labels; assignment ties one on and never copies.
2. `==` compares values; `is` asks "same object?" — use `is` only
   for that question (and `is None`).
3. Mutation shows through every label on the object; rebinding
   moves one label and leaves the rest behind.
4. Want an independent copy? Say so: `list(a)` or `a[:]`.
5. Never use a mutable default argument; use `None` and build
   inside.
6. Four spaces, no tabs; the layout is the program.
7. Read tracebacks bottom-up; the last line is the headline.
8. Catch errors by name (`except ValueError:`); refuse bad input
   with `raise`.
9. Files travel inside `with open(...) as f:` — the close is
   guaranteed.
10. `self` is the first argument; the dot fills it in.
11. Two dunders (`__len__`, `__getitem__`) buy your class the whole
    sequence grammar.
12. A child class's `__init__` opens with `super().__init__(...)`:
    the parent's birth runs first.
13. The REPL is free: when unsure, open `python3` and *ask*.

## Play — five guided tours

```bash
cd play
python3 names.py
python3 shapes.py
python3 everyday.py
python3 functions.py
python3 objects.py
```

Each is a sequence of printed "acts" staging the prose above live:

- **names.py** — labels tied and shared; the aliased list that
  changes under two names; `==` vs `is` with `id()` printed;
  mutation vs rebinding side by side (including the `+=` booby
  trap); and the interpreter's label-count moving as `b = a` and
  `del b` run.
- **shapes.py** — `2**100` exact; the string that refuses editing
  (a `TypeError` caught in the act); the list growing and slicing;
  the dict as a lookup machine; tuple unpacking and the
  no-temporary swap; and `type(type(42))` closing the "everything
  is an object" case.
- **everyday.py** — f-strings with widths and precisions (the
  training-loop printout, foretold); slices taken apart on
  `"transformer"`; comprehensions in list and dict form; enumerate
  and zip; a `ValueError` caught and one raised on purpose; and a
  guestbook written and read back inside `with` (then tidied away).
- **functions.py** — a function labeled and re-labeled; the
  dispatch table running three behaviours through one call site;
  mutation-vs-rebinding applied to arguments; the mutable-default
  trap sprung and then fixed; and `sorted(..., key=...)` — your
  first callback.
- **objects.py** — an `Account` born, two instances keeping separate
  balances; `self` unmasked (`acc.deposit(50)` and
  `Account.deposit(acc, 25)`, the same call); `__repr__`, `__len__`
  and `__getitem__` plugging a homemade `Sentence` into `len`, `[]`
  and `for`; `Savings(Account)` opening its `__init__` with
  `super().__init__` and inheriting the rest — with the `nn.Module`
  payoff stated; and the case of "everything is an object" closed
  with `acc.__dict__`.

Things to try:

- Predict, then check: how many digits has `2 ** 1000`?
  (`len(str(2 ** 1000))` — the chapter claims 302.)
- In `names.py` act 3, change `int("1000")` to `int("7")` — suddenly
  `n is m` is `True`! The interpreter pre-builds the small integers
  (−5..256) once and reuses them, so tiny equal ints really are the
  same object. A peek behind the curtain, and the reason `is` on
  numbers is a bug, not a question.
- Type `0.1 + 0.2` at the REPL. The answer
  (`0.30000000000000004`) is the float demonstration the shapes
  section promised — binary fractions that can't quite say 1/10, the
  number format every neural network in chapters 10-11 computes in.
  Corollary: `0.1 + 0.2 == 0.3` is `False`; compare floats with a
  tolerance, never `==`.
- A tuple is frozen — but try `t = (1, [2, 3])` then
  `t[1].append(4)`. It works! The tuple froze its *labels*, not the
  objects they're tied to. Explain it with the bridge picture and
  you've understood the chapter.
- Fix act 2 of `names.py`: change `b = a` to `b = list(a)` and
  re-run — the spooky action disappears.
- Run `python3 -i names.py` — the `-i` drops you into the REPL
  *after* the script, with every object still alive to poke at.
- One line, no loop: build `{word: word[::-1] for word in
  ["attention", "is", "all"]}` at the REPL — a comprehension, a
  slice and a dict shaking hands.
- Predict, then check: does `"you" in s` work on `objects.py`'s
  `Sentence` as written? It already does — given `__getitem__`,
  Python walks the sequence itself. Now teach it the direct route:
  a `__contains__(self, w)` method (`return w in self.words`), and
  you've told the `in` operator exactly what membership means for
  your shape.
- Make `Account.deposit` reject non-numbers too (`isinstance(amount,
  (int, float))` — `raise TypeError` otherwise). Safety on is a
  habit, not a feature.
- Paste any play into [pythontutor.com](https://pythontutor.com) and
  step through it: it literally draws the labels-and-objects
  picture, arrow by arrow.

## The groundbreaking works

- **van Rossum & de Boer, "Interactively Testing Remote Servers
  Using the Python Programming Language" (1991)** —
  [van-rossum/van-rossum-de-boer-1991-python-debut.pdf](van-rossum/van-rossum-de-boer-1991-python-debut.pdf).
  Python's first appearance in the literature (*CWI Quarterly*,
  December 1991): the language presented as a handy tool for testing
  Amoeba, the distributed OS it was built to script. Read section 2,
  "An Overview of Python" — lists, dicts, indentation-as-grouping,
  all already there, recognisably the Python on your machine — and
  don't miss footnote 2, settling the name question at the source:
  *"Named after the funny TV show, not the nasty reptile."*
- **van Rossum, "Python Tutorial" (CWI Report CS-R9526, 1995)** —
  [van-rossum/van-rossum-1995-python-tutorial.pdf](van-rossum/van-rossum-1995-python-tutorial.pdf).
  The creator teaching his own language, four years in — the
  document that grew into the official tutorial every Python
  programmer since has started from. This chapter is, knowingly, a
  descendant.

## Going deeper

- 🌐 [The official Python tutorial](https://docs.python.org/3/tutorial/) —
  the direct descendant of the 1995 report above; still the best
  single next read.
- 🌐 Al Sweigart, [*Automate the Boring Stuff with Python*](https://automatetheboringstuff.com/) —
  free online; the gentlest practical course, aimed at making the
  computer do your chores.
- 🌐 Allen Downey, [*Think Python*](https://greenteapress.com/wp/think-python-3rd-edition/) —
  free online; the computer-science-minded introduction, closest in
  spirit to this course.
- 🎬 [Harvard CS50P](https://cs50.harvard.edu/python/) — Python with
  CS50's showmanship, a full course of it.
- 🌐 [pythontutor.com](https://pythontutor.com) — paste code, watch
  the labels-and-objects diagram execute step by step; the
  high-school bridge, animated.

**Next:** [Chapter 1 — Math becomes mechanical](../01-math-logic/),
where Boole turns logic into arithmetic — in Python you can now
read, with integers Gödel couldn't have printed.
