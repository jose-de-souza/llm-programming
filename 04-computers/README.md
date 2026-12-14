[Index](../README.md) | Previous: [03 Transistors & Hardware](../03-hardware/README.md) | Next: [05 Code: The Ladder of Languages](../05-code/README.md)

# Chapter 4 — The stored-program computer

Babbage designed one in the 1830s and Ada Lovelace wrote about programming
it; Turing proved one machine could run them all (chapter 2); but the
blueprint everyone built is von Neumann's 1945 EDVAC report: **put the
instructions in the same memory as the data.** A program is then just
numbers — loadable, copyable, writable by other programs (that's what a
compiler is). Three years later Shannon's information theory named the
unit all of it is measured in: the bit.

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

- Change the message (fix the length byte `0e` in `mov edx` and the
  file size field at offset 0x60 — or just make the message the same length).
- Change the exit code and check it: `./hello; echo $?`
- Corrupt one opcode byte and run it — meet your first segfault, raw.

## Play 2 — a CPU you can read in one screen

```bash
python3 play/toy_cpu.py           # computes 1+2+...+10 = 55
python3 play/toy_cpu.py --trace   # watch every fetch-decode-execute cycle
```

Same architecture as above, shrunk to 8 instructions and 100 memory
cells: program and variables share the cells, and the machine does
nothing but *fetch, decode, execute*, millions of— well, 97 times.
Try making it compute 10!, then try making an instruction overwrite
another instruction (self-modifying code — perfectly legal, and the
reason stored-program was a big deal).

## The groundbreaking works

- **von Neumann, "First Draft of a Report on the EDVAC" (1945)** —
  [von-neumann/von-neumann-1945-first-draft-edvac.pdf](von-neumann/von-neumann-1945-first-draft-edvac.pdf).
  (Built on the unsung engineering of Eckert and Mauchly's ENIAC team.)
- **Lovelace, "Notes" on Menabrea's sketch of the Analytical Engine
  (1843)** —
  [lovelace/lovelace-1843-notes-on-analytical-engine.pdf](lovelace/lovelace-1843-notes-on-analytical-engine.pdf).
  Note G contains what is usually called the first published program, and
  her remark that such an engine "might compose elaborate pieces of music"
  — the first prediction of chapter 9, made 180 years early.
- **Shannon, "A Mathematical Theory of Communication" (1948)** —
  [shannon/shannon-1948-mathematical-theory-of-communication.pdf](shannon/shannon-1948-mathematical-theory-of-communication.pdf).
  Defines the bit, channel capacity — and, in section 3, models English
  as a probabilistic sequence of symbols. Hold that thought until chapter 9.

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
