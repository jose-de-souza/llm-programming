[Index](../README.md) | Previous: [04 The Stored-Program Computer](../04-computers/README.md) | Next: [06 Networks & the Web](../06-internet/README.md)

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

## Play — the same program on every rung

All five versions print the same greeting. Climb the ladder and feel the
ceremony drop away:

```bash
cd play

# rung 0: raw machine code (from chapter 4)
xxd -r -p ../../04-computers/play/hello.hex > hello0 && chmod +x hello0 && ./hello0

# rung 1: assembly — human names for machine instructions, one-to-one
as -o hello.o hello.s && ld -o hello1 hello.o && ./hello1

# rung 2: C — the compiler chooses registers and instructions for you
gcc -o hello2 hello.c && ./hello2

# rung 3: LISP — garbage collection, recursion, code-as-data (1960!)
sbcl --script hello.lisp          # sudo apt install sbcl

# rung 4: Python — same ideas, 60 years of ergonomics later
python3 hello.py
```

Worth doing once in your life:

```bash
gcc -S hello.c -o hello_generated.s   # see the assembly GCC writes for you
objdump -d hello2 | less              # see the machine code inside the binary
```

Compare `hello_generated.s` with the hand-written `hello.s`, and the
`objdump` output with `hello.hex` — the whole chapter is in that diff.
Notice `hello0` is 174 bytes while `hello2` is ~16 KB: you are paying for
portability, linkers and the C runtime. Abstraction has a price tag, and
it's usually worth it.

In `hello.lisp` and `hello.py`, note the last stunt: the program builds a
piece of code as a data structure, then runs it. That loop — code is data
— came from Turing via McCarthy, and it is why a 2020s language model
(chapter 9) can *write programs*: to a computer, code was always just more
text.

## The groundbreaking works

- **McCarthy, "Recursive Functions of Symbolic Expressions and Their
  Computation by Machine" (1960)** —
  [mccarthy/mccarthy-1960-recursive-functions-lisp.pdf](mccarthy/mccarthy-1960-recursive-functions-lisp.pdf).
  Defines LISP — and on page 13 defines a LISP interpreter *in LISP*, in
  half a page. Alan Kay called it "the Maxwell's equations of software."
  (McCarthy also coined the term "artificial intelligence", 1955.)
- **Backus et al., FORTRAN (1957)** and **Hopper's compilers (1952)** —
  the history is well told in the Computer History Museum's
  [software gallery](https://computerhistory.org/).
- **Knuth, *The Art of Computer Programming* (1968-)** — algorithms as a
  discipline; [his TAOCP page](https://www-cs-faculty.stanford.edu/~knuth/taocp.html).
- **Abelson & Sussman, *SICP*** — [free full text](https://mitpress.mit.edu/sites/default/files/sicp/index.html);
  the languages-and-abstraction course, in Scheme (LISP's child).

## Going deeper

- 🎬 [Harvard CS50](https://cs50.harvard.edu/x/) — free; C and Python,
  taught with showmanship.
- 🎬 [MIT 6.006](https://ocw.mit.edu/courses/6-006-introduction-to-algorithms-spring-2020/) —
  algorithms, free on OpenCourseWare.
- 🌐 [Teach Yourself CS](https://teachyourselfcs.com/) — the curated map
  for everything in this chapter.
- 📖 Kernighan & Ritchie, *The C Programming Language* — still the model
  of technical writing.
- 📖 Knuth, *TAOCP* — the reference shelf.

**Next:** [Chapter 6 — Networks](../06-internet/), where the computers
start talking to each other, and accidentally generate the training data
for chapter 9.
