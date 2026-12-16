[Index](../README.md) | Previous: [04 The Stored-Program Computer](../04-computers/README.md) | Next: [06 The C Language](../06-c-language/README.md)

# Chapter 5 — The ladder of languages

Machine code works (you ran it in chapter 4) but humans can't think in it.
The 1950s invention is **translation**: let the machine translate a
human-friendly notation into its own bytes. Grace Hopper built the first
compiler (A-0, 1952) against the explicit advice that "computers can only
do arithmetic." Backus's team shipped FORTRAN (1957), proving compiled
code could rival hand-written machine code. McCarthy's LISP (1960) showed
a language could be built from seven primitives and treat its own code as
data. Ritchie's C (1972) hit the enduring sweet spot: high-level enough to
think in, low-level enough to write operating systems in — including the
one you're using.

### The high-school bridge

You already do what a compiler does. When a word problem says "three
more than twice the price" and you write `2p + 3`, you are
*translating* a human notation into a stricter one with the same
meaning — and you obey precedence (twice first, then three more)
without being told. A compiler is that skill, mechanized, applied in
the other direction: from a notation made for your head to the
numbers chapter 4 ran. The whole chapter is variations on that one
move, and the test of every rung is the same as in algebra class:
*did the meaning survive the translation?*

## Translation, explained

### Rung 1 — the assembler: names for numbers

The first and simplest mercy. Chapter 4 made you write `b8 01 00 00 00`
and remember that `b8` means "load into register 0." An **assembler**
lets you write `mov eax, 1` instead and does the byte-packing for you.
It also replaces *addresses* with **labels**: instead of computing that
your message will end up at address `0x4000a0` (and recomputing it every
time you edit!), you write `msg:` in front of the data and `mov rsi,
msg` in the code, and the assembler does the arithmetic.

Understand what assembly is *not*: it is not a different language from
machine code. Every line assembles to exactly one instruction; the
translation is a dictionary lookup plus address bookkeeping. A human
with the CPU manual can do it by hand (early programmers did, and
called it "hand assembly"). The leap is conceptual anyway: **the
program is now written for humans and translated for the machine** —
and the translator is itself just a program, reading text bytes and
writing instruction bytes in the same memory. Von Neumann's design made
it possible; it still took until the 1950s for people to accept that
spending precious machine time on mere *translation* wasn't waste.

### Rung 2 — the compiler: say what, not how

Assembly still forces machine-sized thoughts: *which register holds the
total? did I save it before reusing?* A **compiler** accepts a notation
of human-sized thoughts — `total = price * qty + tax;` — and *invents*
the machine-sized ones. That is much harder than the assembler's
lookup, and it happens in recognizable stages:

1. **Parsing.** The text is checked against the language's grammar and
   turned into a tree — for `total = price * qty + tax;`:

   ```
           =
          / \
     total   +
            / \
           *   tax
          / \
     price   qty
   ```

   The flat text was for you; the tree is the program's real shape.
   Operator precedence — the "multiply before add" you learned in
   school — is nothing but the rule for *which node sits lower in
   the tree*, and once the tree is built the question never comes up
   again.
2. **Optimization.** The compiler rewrites the tree under one oath:
   *never change the program's observable meaning.* It folds constants
   it can compute now, deletes code that can't be reached, hoists work
   out of loops, and hundreds more — exactly the spirit of chapter 1's
   algebra, where `(d ∧ n) ∨ (d ∧ n ∧ m)` collapsed to `d ∧ n` by
   mechanical rewriting. Modern compilers optimize better than nearly
   any human; Backus's 1957 team had to prove that on day one, or
   programmers would not have surrendered control.
3. **Code generation.** The tree is walked bottom-up, emitting
   instructions: registers get assigned (there are only 16 —
   juggling them is a famous algorithmic problem), instructions get
   chosen and ordered, and out comes assembly, handed to rung 1.

Run `gcc -S hello.c` below and you can *read* stage 3's output. The
heart of it, on this course's machine (yours will be near-identical):

```asm
main:
    pushq   %rbp              # bookkeeping: save the old stack frame
    movq    %rsp, %rbp        # ...and start a new one (chapter 6 explains)
    leaq    .LC0(%rip), %rax  # rax = address of "Hello, world!"
    movq    %rax, %rdi        # 1st argument goes in rdi (the convention)
    call    puts@PLT          # puts?! we wrote printf!
    movl    $0, %eax          # return value 0
    popq    %rbp
    ret
```

Two discoveries hide in those eight lines. First, `call puts` —
you wrote `printf("Hello, world!\n")`, and the compiler noticed the
format string has no `%` codes and ends in a newline, so it swapped
in the simpler, faster `puts`. That is stage 2 caught red-handed:
your program's *meaning* survived; its *text* did not. Second,
there's no `syscall` anywhere — the compiled program delegates to
the C library (`puts` eventually makes chapter 4's write syscall for
you). Comfort is layers.

A compiler buys more than comfort: it buys **portability**. C has no
registers and no x86 in it, so the same source compiles for an ARM
phone or a RISC-V board by swapping the code generator. Programs
outlive the machines they were written for — software becomes a
literature, not a wiring diagram.

### Rung 3 — the interpreter: skip the translation entirely

A compiler translates the whole program *ahead of time* and steps
aside. An **interpreter** never produces a machine-code file: it is a
program that reads yours one piece at a time and *performs* it,
immediately — a simulation of a machine whose "machine code" is your
language. (Chapter 2 again: it's the universal machine, with your
program as the tape. Chapter 4's `toy_cpu.py` was an interpreter for an
invented instruction set.) The costs and gains are symmetrical:
interpreted code runs slower (every statement pays the
read-and-dispatch overhead, roughly 10-100×), but there is no
compile step, errors can be reported in the language's own terms
mid-run, and a program can build new code as a string — *data* — and
feed it straight back to the interpreter. Python and LISP live here.
(Real systems now blur the line: Python compiles to an internal
*bytecode*, and "JIT" engines like the one in your browser compile the
hot parts to machine code while the program runs.)

### McCarthy's twist: code as data, officially

LISP (1960) made the interpreter's secret into the language's public
religion. A LISP program is written as lists — `(+ 1 2)` is a list
whose first element is the operation — and lists are LISP's native
*data structure*. So a program can construct a list and then **execute
it**: code that writes code is not a trick, it's Tuesday. McCarthy's
paper shows the consequence: the interpreter for LISP, written *in*
LISP, takes half a page (the `eval` function). The language contains
its own definition — the linguistic sibling of the universal machine,
and the reason Alan Kay called it "the Maxwell's equations of
software."

Hold the chain in one hand: machine code is bytes in memory (ch. 4);
bytes in memory are data; therefore programs can be assembled,
compiled, interpreted, and *generated* by programs. Sixty years later a
language model (ch. 11), trained on the web's accumulated text (ch. 8),
emits Python — and nothing in the stack below it needs to change,
because to the machine, code was always just more text.

## Play — the same program on every rung

All five versions print the same greeting. Climb the ladder and feel the
ceremony drop away:

```bash
cd play

# rung 0: raw machine code (from chapter 4)
# (no xxd? chapter 4 has a python3 -c fallback — point it at the
#  ../../04-computers/play/hello.hex path and name the output hello0)
xxd -r -p ../../04-computers/play/hello.hex > hello0 && chmod +x hello0 && ./hello0

# rung 1: assembly — human names for machine instructions, one-to-one
as -o hello.o hello.s && ld -o hello1 hello.o && ./hello1

# rung 2: C — the compiler chooses registers and instructions for you
gcc -Wall -Wextra -o hello2 hello.c && ./hello2

# rung 3: LISP — garbage collection, recursion, code-as-data (1960!)
sbcl --script hello.lisp          # sudo apt install sbcl

# rung 4: Python — same ideas, 60 years of ergonomics later
python3 hello.py
```

Worth doing once in your life:

```bash
gcc -Wall -Wextra -S hello.c -o hello_generated.s   # the assembly GCC writes for you
objdump -d hello2 | less              # see the machine code inside the binary
```

Compare `hello_generated.s` with the hand-written `hello.s`, and the
`objdump` output with `hello.hex` — the whole chapter is in that diff.
In the `objdump` of `main` you will find this line:

```
114c:  b8 00 00 00 00    mov $0x0,%eax
```

(The `114c:` address may differ on your machine — hunt for the `b8`.)
`b8` — the exact opcode you hand-wrote in chapter 4 (`b8 01 00 00
00`, "load a constant into eax"), now emitted by the compiler, with
0 instead of 1. The ladder's rungs really do stand on each other:
rung 2 writes rung 0's bytes. Notice also `hello0` is 174 bytes
while `hello2` is ~16 KB: you are paying for portability, linkers
and the C runtime. Abstraction has a price tag, and it's usually
worth it.

In `hello.lisp` and `hello.py`, note the last stunt: the program builds a
piece of code as a data structure, then runs it. That loop — code is data
— came from Turing via McCarthy, and it is why a 2020s language model
(chapter 11) can *write programs*: to a computer, code was always just more
text. (One honest asymmetry: Python's `eval` takes a *string* — flat
text it must re-parse — while LISP's code-as-data is the parse tree
itself, lists all the way down, editable with the same functions that
edit any list. Python has the trick; LISP has the religion.)

Things to try:

- `python3 -m dis hello.py` (from inside `play/`) — Python, the
  "interpreted"
  language, has a compiler inside: `dis` shows the **bytecode** it
  compiles to (`LOAD_NAME print`, `CALL 1`, …) — a chapter-4-style
  instruction set for a machine that doesn't exist in silicon. The
  ladder has rungs *inside* the rungs.
- In `hello.c`, change the string to `"Hello, %s!\n"` with an
  argument, re-run `gcc -S`, and watch the compiler switch back from
  `puts` to `printf` — the optimization only fires when meaning is
  provably preserved.
- Paste `hello.c` into [godbolt.org](https://godbolt.org/), switch
  the compiler to ARM gcc, and watch the same five lines of C become
  a *different* machine's instructions — portability, live.
- Count the ceremony: rung 0 took 174 hand-crafted bytes, rung 4
  takes one line. Now read the file sizes the other way and ask what
  grew: `ls -la` in `play/` after building everything.

One more thing to carry forward. Every rung of this ladder — the
assembler's lookup, the compiler's oath-bound rewrites, even LISP's
self-definition — is still **rules written by a human**: somewhere, a
person decided exactly what every input becomes. Hold that fact up
and look at it, because it is about to stop being true: in chapter 9
the rules start being *learned from data*, and nobody writes them at
all. The ladder ends at a cliff.

## The groundbreaking works

- **McCarthy, "Recursive Functions of Symbolic Expressions and Their
  Computation by Machine" (1960)** —
  [mccarthy/mccarthy-1960-recursive-functions-lisp.pdf](mccarthy/mccarthy-1960-recursive-functions-lisp.pdf).
  Defines LISP — and in section 3f ("The Universal S-Function apply",
  pages 16-17 of this copy) defines a LISP interpreter *in LISP*, in
  half a page. Alan Kay called it "the Maxwell's equations of software."
  (McCarthy also coined the term "artificial intelligence", 1955.)
- **Backus et al., FORTRAN (1957)** and **Hopper's compilers (1952)** —
  the history is well told in the Computer History Museum's
  [software gallery](https://computerhistory.org/).
- **Abelson & Sussman, *SICP*** — [free full text](https://mitpress.mit.edu/sites/default/files/sicp/index.html);
  the languages-and-abstraction course, in Scheme (LISP's child).

## Going deeper

- 🎬 [Harvard CS50](https://cs50.harvard.edu/x/) — free; C and Python,
  taught with showmanship.
- 🌐 Nystrom, [*Crafting Interpreters*](https://craftinginterpreters.com/) —
  free full text; build a real language, twice, and rungs 2-4 become
  muscle memory.
- 🌐 [Compiler Explorer (godbolt.org)](https://godbolt.org/) — paste C
  on the left, watch the assembly change live on the right as you
  type; this chapter's `gcc -S` exercise as a playground.
- 🌐 [Teach Yourself CS](https://teachyourselfcs.com/) — the curated map
  for everything in this chapter.
- 📖 Kernighan & Ritchie, *The C Programming Language* — still the model
  of technical writing (chapter 6 is built around it).

**Next:** [Chapter 6 — The C language](../06-c-language/), where the
ladder's crucial rung gets a chapter of its own — pointers, manual
memory, and the exacting discipline that rewards precision and punishes
everything else.
