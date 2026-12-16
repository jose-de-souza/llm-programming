[Index](../README.md) | Previous: [03 Transistors & Hardware](../03-hardware/README.md) | Next: [05 Code: The Ladder of Languages](../05-code/README.md)

# Chapter 4 — The stored-program computer

Babbage designed a *programmable* machine in the 1830s and Ada
Lovelace wrote about programming it — though its program lived
outside the machine, on punched cards, which is exactly the
difference this chapter adds; Turing proved one machine could run
them all (chapter 2); but the
blueprint everyone built is von Neumann's 1945 EDVAC report: **put the
instructions in the same memory as the data.** A program is then just
numbers — loadable, copyable, writable by other programs (that's what a
compiler is). Three years later Shannon's information theory named the
unit all of it is measured in: the bit.

### The high-school bridge

Two notations carry this chapter, and both are place value (chapter
2's bridge). **Binary** you have: positions worth 1, 2, 4, 8, … and
digits 0/1, because each digit is one of chapter 3's switches. The
new one is **hexadecimal** — base 16, digits `0-9` then `a-f` (10-15)
— and it exists purely for human comfort: one hex digit is *exactly*
four bits (`b` = 11 = `1011`), so one byte is exactly two hex digits.
`b8` means `1011 1000` — same bits, a third the typing, and after a
page of it you read bytes the way you read clock faces. A prefix
like `0x` (as in `0x400078`) just announces "hex ahead." That's all
the math this chapter needs; the rest is one idea from 1945.

## The stored-program computer, explained

### Memory: one long street of numbered mailboxes

Strip away everything and a computer's memory is a single enormous
street of **mailboxes**, each holding one byte (8 bits — a number
from 0 to 255), each with an **address**: box 0, box 1, box 2, …
Nothing else. Not
files, not pictures, not programs — those are all *interpretations*
imposed on patterns of bytes. The byte `01000001` is the number 65, or
the letter `A` (by the ASCII convention), or part of a machine
instruction, depending entirely on *who reads it and why* — exactly the
lesson of chapter 2's blind tape marks.

### The processor: an extremely fast, extremely dim clerk

The CPU attached to this memory has a small set of private scratch
cells called **registers** (x86-64 has 16 general ones, with awkward
historical names: `rax`, `rdi`, `rsi`, …) and one special register, the
**program counter**, holding an address: *where in memory the next
instruction lives*. The machine's whole life is one loop, the
**fetch-decode-execute cycle**:

1. **Fetch** the bytes at the address in the program counter.
2. **Decode** them: the first byte or two (the *opcode*) selects an
   operation from the CPU's fixed menu — copy memory to a register, add
   two registers, compare, jump — and the following bytes supply its
   operands.
3. **Execute** it, advance the program counter past the instruction,
   and go to step 1. Forever, billions of times per second.

That is all a computer does. There is no comprehension anywhere in the
loop — decode is a lookup, execute is a burst of chapter 3's gates —
and yet everything your laptop has ever done to you was this loop,
running.

Two kinds of instruction give the loop its power. **Jumps** overwrite
the program counter, so execution can loop and branch; a *conditional*
jump ("jump only if that last subtraction gave zero") is `if` — and is
the only reason programs can make decisions. And **arithmetic** is done
by the gate circuits you counted in chapter 3's `nand_computer.py`:
XOR for sum bits, AND for carries, widened to 64 bits and wrapped in a
menu entry called `add`.

### Von Neumann's point: instructions live in the same memory

Here is the 1945 decision that defines "computer" to this day. The
instructions are bytes; the data are bytes; **put them in the same
memory**. The program counter starts at some address, and whatever
bytes it walks through *are the program*.

The alternative was real: ENIAC's program was patch cables and switch
settings — rewiring the machine took days, and the "program" wasn't
data at all. Turing's universal machine (chapter 2) had already shown
program-as-tape-marks in theory; the EDVAC report made it the
engineering blueprint, and everything followed from it:

- programs can be **loaded** like any data — from tape, disk, network —
  so one machine runs anything (that's the universal machine, shipped);
- programs can be **produced by programs** — a compiler (chapter 5) is
  just a program whose output bytes happen to be instructions;
- programs can be **studied and indexed** like text (chapter 8), and
  **learned and generated** like text (chapter 11);
- and the same door swings the dark way: a program can overwrite
  another, or itself — most computer security is this one property,
  exploited.

### What the operating system adds

One honest complication between you and the raw loop. You are never
alone on the machine: Linux shares memory and CPU among hundreds of
processes. So executing a program is a negotiation: the file you run
must open with a little manifest — on Linux, the **ELF header** — that
tells the kernel *load these bytes at this address, and start the
program counter there*. And once running, your program has no authority
to touch the screen or disk on its own; it must ask the kernel, by
putting a request number in a register and executing the `syscall`
instruction ("system call" — write to a file is #1, exit is #60).
That's why the 174-byte file below is 120 bytes of manifest and why its
code ends by *asking* to exit. With those two facts, every byte of it
will make sense.

### Reading one real instruction

Machine instructions are not mystical; they are packed fields, like a
postal code. Take the five bytes `b8 01 00 00 00` from the program
below. The first byte, `b8`, is in binary `10111 000`: the pattern
`10111` is x86 for "load the following constant into a register," and
the final three bits `000` name the register (`rax`/`eax` is register
number 0). The next four bytes `01 00 00 00` are the constant itself —
the number 1, stored *least significant byte first* (x86 is
"little-endian"; read multi-byte numbers back to front). Whole meaning:
**put 1 into register eax**. Every instruction in the table below
decomposes the same way, and the binary column shows it. Decoding a few
by eye, once, is the point of Play 1: after that, "the machine runs
bytes" stops being a metaphor.

## Play 1 — write an executable with no tools at all

`play/hello.hex` is a complete, working Linux program written **byte by
byte**. No compiler, no assembler, no libraries — the file *is* the
machine code, plus the 120-byte ELF header Linux needs to agree to run it.

```bash
cd play
xxd -r -p hello.hex > hello    # hex text -> the actual 174 raw bytes
chmod +x hello                 # tell Linux "these bytes may run"
./hello                        # Hello, world!
```

(No `xxd`? Same thing in Python:
`python3 -c "open('hello','wb').write(bytes.fromhex(open('hello.hex').read()))"`)

### What every byte means

The file has three parts. Bytes 0-119 are bureaucracy: the **ELF header**
(`7f 45 4c 46` = "␡ELF", 64-bit, x86-64, entry point 0x400078) and one
**program header** ("load this file into memory at 0x400000, readable and
executable"). Then comes the part the CPU executes — here is all of it,
in hex, in binary, and in meaning:

| hex | binary | what the CPU does |
|---|---|---|
| `b8 01 00 00 00` | `10111000` +32-bit 1 | `mov eax, 1` — "I want syscall #1" (write). `10111 000` = "load immediate into register 000" = eax |
| `bf 01 00 00 00` | `10111111` +32-bit 1 | `mov edi, 1` — 1st argument: file descriptor 1 = stdout |
| `48 be a0 00 40 00 00 00 00 00` | `01001000 10111110` +64-bit addr | `mov rsi, 0x4000a0` — 2nd argument: the address where our text lives. `48` is the prefix meaning "this is a 64-bit operation" |
| `ba 0e 00 00 00` | `10111010` +32-bit 14 | `mov edx, 14` — 3rd argument: write 14 bytes |
| `0f 05` | `00001111 00000101` | `syscall` — hand control to the Linux kernel, which performs the write |
| `b8 3c 00 00 00` | `10111000` +32-bit 60 | `mov eax, 60` — "I want syscall #60" (exit) |
| `31 ff` | `00110001 11111111` | `xor edi, edi` — zero out edi: exit status 0. (XORing a register with itself is the classic 2-byte way to write 0 — compare chapter 1!) |
| `0f 05` | `00001111 00000101` | `syscall` — goodbye |

After the code, at offset 0xa0, sit the 14 bytes of data:
`48 65 6c 6c 6f 2c 20 77 6f 72 6c 64 21 0a` — `Hello, world!\n` in ASCII.
**Code and text sit side by side in the same file and the same memory:**
you are looking at von Neumann's idea with your own eyes.

Things to try:

- Change the message (fix the length byte `0e` in `mov edx` and *both*
  size fields at offsets 0x60 and 0x68 — filesz and memsz; miss the
  second and the kernel kills the program before it can print a thing:
  a segfault with no output — or just make the message the same
  length).
- Change the exit code and check it: `./hello; echo $?`
- Corrupt one opcode byte and run it — meet your first segfault, raw.

## Play 2 — a CPU you can read in one screen

```bash
python3 play/toy_cpu.py           # computes 1+2+...+10 = 55
python3 play/toy_cpu.py --trace   # watch every fetch-decode-execute cycle
```

Same architecture as above, shrunk to 8 instructions and 100 memory
cells — and the cells hold **plain integers**: an instruction is
stored as the single number `opcode × 100 + argument`, so `LOADI 10`
sits in memory as 410 and `STORE 90` as 190. Decoding is one
`divmod`. Here are the first cycles of the trace, read aloud:

```
cycle   1  pc= 0  [410] LOADI  10   acc=   0  counter=  0 sum=   0
cycle   2  pc= 1  [190] STORE  90   acc=  10  counter=  0 sum=   0
cycle   3  pc= 2  [400] LOADI   0   acc=  10  counter= 10 sum=   0
```

Cycle 1: the cell at address 0 holds 410; split it — opcode 4
(`LOADI`), argument 10 — and execute: the accumulator becomes 10
(visible one line later: the trace prints state as the cycle
*starts*). Cycle 2: 190 splits into `STORE 90` — the 10 lands in
cell 90, the `counter` column picks it up next line. Fetch a
number, split it, act, advance — chapter 2's four-line Turing loop,
wearing work clothes.

The script runs three acts:

- **Act 1** — 1+2+…+10 = 55 in 97 fetch-decode-execute cycles
  (`--trace` shows every one).
- **Act 2** — a raw **memory dump** after the run: cells 0-13 hold
  410, 190, 400, … and cell 91 holds the answer 55 — and *nothing
  in memory marks which is which*. Von Neumann's idea, stared at
  directly.
- **Act 3** — a program that **rewrites itself**: instructions 0-2
  compute 99 + 400 = 499 and store it at address 4, overwriting the
  instruction the listing shows (`LOADI 11`, stored as 411) before
  the program counter gets there. The program that ran is not the
  program that was written. Loaders, JIT compilers and
  self-patching viruses all walk through this door — chapter 6's
  `bounds.c` shows it opened by accident.

Things to try:

- Make it compute 10! (keep multiplying by repeated ADDition — you
  will discover why real CPUs grew a `mul` instruction).
- Predict, then check: change act 3's constant in cell 95 from 400
  to 100 and re-decode — what instruction does 99 + 100 = 199 spell,
  and what does the program do now? (Consult the opcode table:
  199 = opcode 1, argument 99.)
- In act 1's program, change the `JUMP 4` at address 12 to `JUMP 0`
  and predict the behaviour before running. Trace it: each pass
  resets the counter to 10 right after decrementing it, so JZERO
  never sees 0 — you've rebuilt chapter 2's LOOPER by accident, on a
  machine with no step budget. Ctrl-C is your halting oracle.

## The groundbreaking works

- **von Neumann, "First Draft of a Report on the EDVAC" (1945)** —
  [von-neumann/von-neumann-1945-first-draft-edvac.pdf](von-neumann/von-neumann-1945-first-draft-edvac.pdf).
  (Built on the unsung engineering of Eckert and Mauchly's ENIAC team.)
- **Lovelace, "Notes" on Menabrea's sketch of the Analytical Engine
  (1843)** —
  [lovelace/lovelace-1843-notes-on-analytical-engine.pdf](lovelace/lovelace-1843-notes-on-analytical-engine.pdf).
  Note G contains what is usually called the first published program, and
  her remark that such an engine "might compose elaborate and scientific
  pieces of music" — the first prediction of chapter 11, made 180 years
  early.
- **Shannon, "A Mathematical Theory of Communication" (1948)** —
  [shannon/shannon-1948-mathematical-theory-of-communication.pdf](shannon/shannon-1948-mathematical-theory-of-communication.pdf).
  Defines the bit, channel capacity — and, in section 3, models English
  as a probabilistic sequence of symbols. Hold that thought until chapter 11.

## Going deeper

- 🎬 [Crash Course Computer Science](https://www.youtube.com/playlist?list=PL8dPuuaLjXtNlUrzyH5r6jN9ulIgZBpdo) —
  episodes 5-10 cover exactly this chapter.
- 🌐 [Computer History Museum](https://computerhistory.org/)
- 📖 Dyson, *Turing's Cathedral* — von Neumann's machine, the people, the
  bomb money.
- 📖 Isaacson, *The Innovators* — Lovelace to Google in one volume.

**Next:** [Chapter 5 — Code](../05-code/), where humanity decides that
writing `b8 01 00 00 00` by hand is for machines, and builds the ladder
of languages.
