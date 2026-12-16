[Index](../README.md) | Previous: [05 Code: The Ladder of Languages](../05-code/README.md) | Next: [07 Algorithms](../07-algorithms/README.md)

# Chapter 6 — The C language: power with the safety off

Chapter 5 placed C on the ladder; this chapter moves in and lives
there, because no other language earned it more. Dennis Ritchie built
C at Bell Labs (1972) so that he and Ken Thompson could rewrite their
operating system, Unix, in something better than assembly — and the
1973 rewrite proved a heresy: an *operating system* could be written
in a high-level language and carried from machine to machine. Brian
Kernighan and Ritchie then wrote *The C Programming Language* (1978) —
"K&R" — 228 pages that taught generations and set the standard for
every programming book since (its first example was a little program
that prints "hello, world"; chapter 5's ladder, and every tutorial
you've ever read, inherits from that page). Fifty years on, your
world runs on it: Linux, Windows' core, every browser engine, git,
the Python interpreter your AI chapters use, the CUDA that trains
GPT — C, or its direct descendant C++, all the way down.

Why does *this* chapter sit right before algorithms, networks and
machine learning? Because C's defining trade is the one the rest of
the course stands on: **C shows you the machine** (chapter 4's memory,
with almost nothing in between), gives you its full speed, and in
exchange checks *nothing*. Every safety net is removed. Mastering C
is learning to be your own safety net — and that precision, once
acquired, makes you better in every language, because you finally
know what the comfortable ones are protecting you from.

### The high-school bridge

Only one mental picture is needed, and you already have it from
chapter 4: **memory is a street of numbered mailboxes**, one byte
each. Every C concept in this chapter is a sentence about that
street. A variable is a few boxes with a nickname. A *pointer* is a
box whose content is *the number of another box*. An array is a row
of adjacent boxes. A string is such a row with a zero byte marking
the end. That's the entire vocabulary — the rest is practice.

## C, explained slowly

### What a variable really is

When you write `int x = 42;` in C, you are saying: *reserve four
adjacent mailboxes, remember their starting house number, nickname
them `x`, and put 42 in them.* The nickname exists only in your
source code — chapter 4 showed the compiled program; it contains no
names, only house numbers. Keep that in mind and C loses half its
mystery: **every variable has an address, and the address is just a
number.**

C lets you ask for that number with `&` ("address of"):

```c
int x = 42;
printf("%p", &x);     /* prints something like 0x7ffd9c2a1238 */
```

That hexadecimal monster is a house number on the street. Nothing
more.

### Pointers: variables that hold addresses

A pointer is a variable whose *content* is an address:

```c
int *p = &x;    /* p is a box that holds x's house number */
```

Two operators do all the work, and they are opposites:

- `&x` — *"what is x's address?"* (ask for a house number)
- `*p` — *"what is at the address p holds?"* (walk to that house and
  look inside)

So `*p` is 42 — and `*p = 99;` walks to that house and puts 99 in it,
which means **x is now 99, even though the line never mentioned x**.
One set of mailboxes, reachable by two routes. That — a value changed
through a different name — is the pointer experience in one sentence,
and `play/pointers.c` lets you watch it with real addresses printed.

Why do pointers exist at all? The honest, practical reason: **C
functions receive copies.** Call `f(x)` and `f` gets a *photocopy* of
x; nothing it does to the copy touches your original. Usually that's
what you want. But when a function *should* change your variable —
`scanf` filling in what the user typed, `swap(&a, &b)` — you hand it
the *address* instead. A photocopied address still points to the same
house. (That's the whole reason for the `&` in `scanf("%d", &x)`,
which every beginner types on faith.)

Two beginner traps, named now so they can't ambush you:

1. **The `*` means two different things.** In a *declaration*,
   `int *p` means "p is a pointer to int" (read declarations
   right-to-left: "p is a pointer to an int"). In an *expression*,
   `*p` means "the thing p points at." Same symbol, two jobs —
   everyone trips on this once; now you'll know why.
2. **A pointer must point somewhere before you use it.** `int *p;`
   alone is a box containing garbage — some random house number.
   Writing through it (`*p = 5`) mails a package to a random address.
   Point it at something real first (`p = &x`), or at `NULL`
   ("deliberately nowhere" — using it crashes immediately and
   *loudly*, which is a favor; see the memory discipline below).

### Pointer arithmetic: walking the street

Since addresses are numbers, C lets you add to them — but with one
intelligent twist. If `p` points to an `int` (4 boxes wide), then
`p + 1` is NOT one mailbox later: it's **one int later**, 4 boxes
down. The compiler scales every step by the size of the thing pointed
at. `p + i` means "i ints further down the street."

Now the secret that unifies half the language: **`a[i]` is defined
as `*(a + i)`** — "start at a, walk i elements, look inside."
Indexing *is* pointer arithmetic in a nicer costume. An array's name
is (almost everywhere it's used) just the address of its first
element. This is why arrays and pointers blur together in C, why an
array passed to a function "becomes" a pointer (only the starting
address is passed — the photocopy rule again, applied to the address
instead of the million elements), and why `play/pointers.c` can print
the same element three ways, including the absurd-but-legal `2[a]`.

And strings? `"hello"` is six mailboxes: `h e l l o \0`. That last
one — the **NUL terminator**, a zero byte — is the only way C knows
where a string ends. `printf`, `strlen`, `strcpy` all just walk
forward *until they meet the zero*. A string of N letters therefore
needs **N+1 boxes**, and forgetting the +1 is the most classic
beginner bug in the language. Lose the zero and every string function
marches off the end of your data into the neighbours' memory.

### Structs: boxes glued together

So far every variable has been one thing: an int, a char, a row of
chars. But the world comes in bundles — a point has an x *and* a y, a
bank account has a name *and* a balance. C's answer is the `struct`:

```c
struct point {
    int x;      /* 4 boxes             */
    int y;      /* the next 4 boxes    */
};

struct point p = { 10, 20 };
printf("%d", p.y);              /* the . walks to the field */
```

A struct is **not** a new kind of memory. It is a *labeled stretch*
of the same street: `p` is 8 adjacent mailboxes, and the compiler
simply remembers "x is 0 boxes in, y is 4 boxes in." That's the whole
mechanism — and it's why `bounds.c` could stage its accident: the
`name[8]` field and the `balance` field of its account struct are
*literally next-door neighbours*, so an overflowing name has nowhere
to land but the balance.

Structs meet pointers immediately, because real programs pass structs
by address (the photocopy rule again — copying an 8-byte point is
cheap, copying a 10,000-byte struct is not). Walking to a field
through a pointer is so common that C grew an abbreviation:

```c
struct point *q = &p;
(*q).y          /* walk to the struct, take its y — legal but ugly */
q->y            /* the same thing: '->' is * and . holding hands   */
```

When chapter 7 writes `node->next`, hear: *follow the pointer, then
take the `next` field.* That one idiom — a struct containing a
pointer to another struct of the same type — is how every linked
list, tree, and hash table in the next chapter exists. Structs are
the atoms; pointers are the bonds; data structures are the molecules.

### Function pointers: code lives on the street too

Chapter 4's deepest fact returns one last time, now as a gift instead
of a threat: **code is in memory, so functions have addresses too.**
And C lets you store them:

```c
int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }

int (*op)(int, int);   /* op: pointer to a function taking two
                          ints and returning an int */
op = add;  op(7, 5);   /* 12 */
op = mul;  op(7, 5);   /* 35 */
```

One call site, different behavior, decided at runtime by which
address sits in `op`. Put several in an array and you have a
*dispatch table* — chapter 4's toy CPU, which chose opcodes with
if/elif, is this idea one level up.

The place every C programmer meets a function pointer first is
`qsort`, the standard library's sorter. qsort knows *how* to sort
but has no idea what "smaller" means for *your* data — so you hand it
a comparator function, and it calls you back:

```c
qsort(nums, n, sizeof nums[0], by_value);   /* by_value is YOURS */
```

"Here is my function — call it when you need me" is the oldest
callback in computing, and the pattern behind every event handler,
signal handler, and plugin system you'll ever touch. It's also,
squinting only slightly, chapter 10 in miniature: swapping one
activation function for another is swapping which function a slot
points at. (`play/structs.c` prints all of this live — including the
addresses of the functions themselves, which you'll notice live in a
*different neighbourhood* of the street than the data. That's chapter
4's deepest fact made visible: code and data share one memory but are
kept on separate blocks.)

### The stack and the heap: who cleans up?

Your program gets two kinds of memory, with opposite cleanup rules.

**The stack** holds local variables. Enter a function and a *frame* —
a block of boxes for its locals — is stacked on top; return, and the
frame **ceases to exist**, instantly and automatically. It's fast and
you never clean up. The catch is the lifetime: a pointer to a local
variable becomes a lie the moment the function returns (the boxes get
reused by the next call). Returning `&local` from a function is
therefore a classic bug — handing someone the address of a demolished
house. `play/memory.c` prints the frames stacking up live.

**The heap** is the big open storage you rent by hand:

```c
char *buf = malloc(100);   /* rent 100 boxes; buf = their address */
...
free(buf);                 /* hand them back. YOU. Nobody else.   */
```

Heap memory survives across functions for as long as you like —
because *nothing* reclaims it but your own `free`. Every `malloc` is
a debt. The three classic sins of debt management, each a real-world
crash-and-vulnerability class (all demonstrated as patterns in
`play/memory.c`):

| sin | what it is | how it bites |
|---|---|---|
| leak | malloc, lose the pointer, never free | the program's memory grows until the machine chokes — slowly, in production, never in the demo |
| use-after-free | keep using boxes you returned | works at first (the bytes look intact), then the allocator re-rents those boxes and two parts of the program silently share them |
| double free | `free(p)` twice | corrupts the allocator's own bookkeeping |

The discipline that prevents all three fits on an index card: *every
malloc has exactly one free; after freeing, set the pointer to NULL*
(freeing NULL is defined to do nothing, and using NULL crashes
immediately at the scene of the crime instead of corrupting quietly
three functions later). And the tool that checks a whole program
automatically is `valgrind ./yourprogram` — run it once on your own
code and it will narrate every leak with a stack trace.

### The whole map: one street, six districts

You've now met addresses from several neighbourhoods — stack locals
at `0x7ffd…`, malloc'd boxes at `0x55…`, even functions themselves at
their own `0x55…` block in `structs.c`. Time to admit these aren't
scattered facts: **every address in your program lives on one map**,
and C's memory model is that map. From low house numbers to high:

| district | what lives there | rules |
|---|---|---|
| **text** | the compiled code itself | read-only; chapter 4's "program is in memory" made literal |
| **rodata** | string literals, constants | read-only — writing to `"hello"` crashes |
| **data** | globals with initial values | exists before `main` runs, for the whole program |
| **BSS** | globals that start at zero | same, but stored as "N zero boxes" — free in the file |
| **heap** | malloc land | grows **upward** as you borrow |
| *(a vast gap)* | | |
| **stack** | locals, one frame per call | grows **downward**; heap and stack advance toward each other |

Two practical consequences fall straight out of the picture. First,
names get their meaning from their district: a *stack overflow* is
the downward-growing stack hitting its limit (usually runaway
recursion — re-read `descend()` in `memory.c` and imagine no `depth <
3` brake). Second, the street is not all yours: the operating system
only grants your program certain blocks, and touching an address in
no district — a NULL pointer, a garbage pointer — is the famous
**segmentation fault**. A segfault is not C being mean; it's the OS
catching you at the city limits, and it's the *good* outcome. The bad
outcome is the bounds story below, where the stray write lands
*inside* your own districts and nothing catches it at all.

`play/memory.c`'s final act prints this entire map live, one address
per district, from your own run — and running it twice shows every
number changed while the order held. That shuffle is ASLR (from the
history section further down) doing its nightly job: an attacker who
can't predict the street layout has a far harder time aiming.

One honest footnote: this tidy picture is the convention of every
machine you're likely to touch, but the C standard itself promises
less — it defines behavior in terms of an *abstract machine* and
calls everything outside it undefined. That gap between "what my
machine happens to do" and "what C actually guarantees" is where the
deepest C bugs hide, and why the phrasebook's rules are stated as
absolutes rather than "it worked when I tried it."

### Bounds: the fence C deliberately left out

Here is the single most consequential fact in this chapter.
`char name[8]` reserves boxes 0 through 7 — and C **never checks**
that you stay inside them. Write to `name[9]` and C writes to box 9:
the mailbox of *whatever variable happens to live next door*. No
error. No exception. A neighbour, changed, silently.

`play/bounds.c` stages this in slow motion: a struct with an 8-letter
name field sitting directly before an account balance; copy an
11-letter name in with no size check, and **the balance changes to
7302753** — the overflowing letters, landing in the balance's boxes,
reinterpreted as a number. Nobody touched the balance. The program
doesn't crash. It just runs on, *wrong* — which is far more dangerous
than crashing.

The language standard calls this **undefined behavior**: out of
bounds, the standard permits literally anything, and the compiler is
allowed to assume you never do it. This is C's deal in its purest
form — the checks cost time, so they were left out, and *you* are the
bounds check. The working rule is beautifully small: **every copy
carries the destination's size.** Concretely: `snprintf(dst, sizeof
dst, ...)` instead of `sprintf`; `fgets(buf, sizeof buf, stdin)`
instead of `gets` — a function so unfixable (it takes *no size at
all*) that it holds the unique honor of having been **expelled from
the C standard**. Where truncation isn't acceptable, check the length
first and report an honest error. Visible flaws beat invisible
corruption, always.

### Why this one lesson carries fifty years of history

The reason bounds deserve a whole section is chapter 4's deepest
fact coming back with teeth: **a program's control information lives
in the same memory as its data.** The stack frame that holds your
local `name[8]` also holds, a few boxes further, the *return
address* — where the CPU should continue when the function ends.
An overflow that runs far enough overwrites it. For decades, that
mechanism — carefully crafted input overflowing a buffer and
steering the program — was the workhorse of computer attacks, from
the Morris worm that knocked out a tenth of the 1988 internet
(exploiting, among others, a `gets` call) onward. Microsoft and
Google have both reported that **~70% of their serious security
vulnerabilities are memory-safety bugs** — this chapter's sins, at
industrial scale.

The industry's forty-year response ladder, each rung a tax paid to
the missing fence: compilers now plant *stack canaries* (sentinel
values that detect frame corruption); operating systems randomize
addresses (ASLR) and forbid executing data (W^X); new systems
languages — Rust above all — build the fence into the type system
and refuse to compile the sins. And yet C remains the substrate
(the kernels, the interpreters, the firmware), because nothing else
combines its speed, its universality, and its half-century of
accumulated code. So the working answer, which is this chapter's
title: *power with the safety off* — learn to handle it precisely,
and you'll understand both why the world runs on C and why the world
is also, carefully, moving its sharpest edges away from it.

### A pocket phrasebook of C precision

The habits, collected — tape this next to your keyboard:

1. A string of N letters needs **N+1** boxes.
2. **Every copy carries the destination's size** (`snprintf`,
   `fgets`, never `gets`/`sprintf` for untrusted input).
3. Every `malloc` has exactly one `free`; after `free`, assign
   `NULL`.
4. Never return the address of a local variable.
5. Initialize pointers; a declared-but-unset pointer is a random
   house number.
6. Compile with `-Wall -Wextra` **always** and treat warnings as
   errors — the compiler is the cheapest reviewer you'll ever hire.
7. When it still goes wrong: `valgrind` for memory, `-g` and `gdb`
   for everything else.

## Play — four guided tours, heavily commented

```bash
cd play
gcc -Wall -Wextra -O2 -o pointers pointers.c && ./pointers
gcc -Wall -Wextra -O2 -o structs  structs.c  && ./structs
gcc -Wall -Wextra -O2 -o memory   memory.c   && ./memory
gcc -Wall -Wextra -O2 -o bounds   bounds.c   && ./bounds
```

Each program is a sequence of small "acts" that print what the prose
above described — with the real addresses from *your* machine's run:

- **pointers.c** — `&` and `*`; pointer arithmetic stepping 4 bytes
  for ints and 1 for chars; `a[i]` unmasked as `*(a+i)` (and the
  party trick `2[a]`); walking an array with a pointer; strings as
  char pointers; and why `swap(&a, &b)` needs the `&`s.
- **structs.c** — a struct's fields printed with their offsets (just
  adjacent mailboxes with labels); `->` unmasked as `(*q).`; the
  photocopy rule applied to structs; functions' own addresses; a
  dispatch table of four operations through one call site; and your
  first callback, handed to `qsort`.
- **memory.c** — watch stack frames pile up (addresses printed per
  call), see stack and heap live in different neighbourhoods, walk
  the malloc/use/free/NULL checklist, read the three sins as
  annotated patterns — and end with the whole memory map printed
  live, one address per district.
- **bounds.c** — the terminator rule, then the centerpiece: the
  11-letter name that silently rewrites the account balance, followed
  by the same copy done safely with `snprintf` and a length check.
  Run it twice; read `show()`'s output byte by byte.

Things to try:

- In `bounds.c`, change `name[8]` to `name[16]` and re-run — why is
  the balance safe now? Then try a 20-letter visitor — but grow the
  source buffer too (`char visitor[32]`), or the experiment lies to
  you: a 20-letter initializer in a 16-box array is truncated with
  no `\0`, and you're debugging a different bug than the one you
  meant to study.
- In `pointers.c`, add an act: two pointers into the same array,
  subtracted (`q - p`) — C answers in *elements*, not bytes.
- In `structs.c`, add a `char tag;` field between `x` and `y` and
  re-run — `sizeof` jumps to 12, not 9. The compiler inserted
  *padding* so `y` stays on a 4-box boundary; print the offsets and
  find the three invisible boxes.
- In `structs.c`, sort the array *descending* by writing a second
  comparator and changing one word at the qsort call site — that
  one-word swap is the entire point of function pointers.
- Run `./memory` twice and compare the maps: every address moved
  (ASLR), no district changed place. Then
  `echo 0 | sudo tee /proc/sys/kernel/randomize_va_space` on a
  throwaway VM shows the un-scrambled street — set it back to 2 after.
- In `memory.c`, uncomment nothing — instead run it under
  `valgrind ./memory` and read a clean bill of health; then add a
  `malloc` without `free` and watch valgrind name the exact line.
- Take chapter 5's `hello.c` and compile with `gcc -S` again — after
  this chapter, the assembly's stack pushes and pops are no longer
  scenery: you know what they manage.

## The groundbreaking works

- **Kernighan & Ritchie, *The C Programming Language* (1978; 2nd ed.
  1988, the ANSI edition you want)** — the book itself is still in
  print and still the best short introduction to any language ever
  written; no legitimate free copy exists, so this one earns its
  place on a physical shelf.
- **Ritchie, "The Development of the C Language" (1993)** —
  [ritchie/ritchie-1993-development-of-the-c-language.pdf](ritchie/ritchie-1993-development-of-the-c-language.pdf).
  The history from the source: B, BCPL, the PDP-11, why arrays decay
  to pointers (spoiler: it was B's fault), told with Ritchie's dry
  wit. Read it *after* the play programs — you'll recognize every
  design decision.
- **Ritchie & Thompson, "The UNIX Time-Sharing System" (1974)** —
  [ritchie-thompson/ritchie-thompson-1974-unix-time-sharing-system.pdf](ritchie-thompson/ritchie-thompson-1974-unix-time-sharing-system.pdf).
  The paper that announced Unix — the proof that C could carry an
  operating system, and the reason your Linux terminal behaves the
  way it does.

## Going deeper

- 🌐 Beej's [*Guide to C Programming*](https://beej.us/guide/bgc/) —
  free, friendly, complete; the gentlest full course after this
  chapter.
- 🌐 Jens Gustedt, [*Modern C*](https://gustedt.gitlabpages.inria.fr/modern-c/) —
  free PDF from the author; C as it's best written today.
- 🎬 [Harvard CS50](https://cs50.harvard.edu/x/) — weeks 1-5 are C,
  taught with showmanship, including the memory weeks.
- 🎬 [Computerphile's pointer videos](https://www.youtube.com/@Computerphile) —
  including Kernighan himself on camera.
- 🌐 [cdecl.org](https://cdecl.org/) — paste any gnarly declaration
  (`char *(*f[3])(int)`) and get it in English. A rite of passage.
- 🌐 [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c) —
  the industrial catalogue of every rule this chapter compressed into
  seven; the defensive reference.
- 📖 van der Linden, *Expert C Programming: Deep C Secrets* — the
  war stories behind the rules, hilarious and true.
- 📖 Seacord, *Effective C* (2nd ed.) — modern, security-conscious C
  from the editor of the standard's security annex.

**Next:** [Chapter 7 — Algorithms](../07-algorithms/), written
entirely in the language you now speak: data structures laid out
mailbox by mailbox, a crawler on raw sockets, and the FFT in twenty
lines of C.
