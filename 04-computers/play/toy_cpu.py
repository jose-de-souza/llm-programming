#!/usr/bin/env python3
"""A von Neumann machine in one screen: program and data share one memory.

Von Neumann's 1945 EDVAC report describes a computer whose instructions are
stored in the same memory as its data — so programs can be loaded, moved,
and even modified like any other numbers. This toy CPU takes that
literally: its memory is 100 cells each holding ONE PLAIN INTEGER, and an
instruction is the integer  opcode*100 + argument.  So LOADI 10 is stored
as 410, STORE 90 as 190 — numbers, indistinguishable from data, because
that is the whole idea. One accumulator register, 8 instructions.

    python3 toy_cpu.py           # run all three acts
    python3 toy_cpu.py --trace   # watch every fetch-decode-execute cycle
"""

import sys

# opcode meanings: instruction = opcode*100 + address/value
LOAD, STORE, ADD, SUB, LOADI, JUMP, JZERO, HALT = range(8)
NAMES = ["LOAD", "STORE", "ADD", "SUB", "LOADI", "JUMP", "JZERO", "HALT"]

# --- program 1: sum = 1+2+...+10 -------------------------------------------
# memory cells 90..92 are variables: counter, sum, the constant 1
SUM_PROGRAM = [
    (LOADI,  10),   #  0: acc = 10
    (STORE,  90),   #  1: counter = acc
    (LOADI,   0),   #  2: acc = 0
    (STORE,  91),   #  3: sum = acc
    (LOAD,   90),   #  4: acc = counter          <-- loop starts here
    (JZERO,  13),   #  5: if acc == 0, jump to the HALT at address 13
    (LOAD,   91),   #  6: acc = sum
    (ADD,    90),   #  7: acc += counter
    (STORE,  91),   #  8: sum = acc
    (LOAD,   90),   #  9: acc = counter
    (SUB,    92),   # 10: acc -= 1  (cell 92 holds the constant 1)
    (STORE,  90),   # 11: counter = acc
    (JUMP,    4),   # 12: back to the top of the loop
    (HALT,    0),   # 13: stop; the answer is in cell 91
]

# --- program 2: a program that REWRITES ITSELF while running ---------------
# Cell 95 holds the plain number 400. Watch address 4.
SELFMOD_PROGRAM = [
    (LOADI,  99),   #  0: acc = 99
    (ADD,    95),   #  1: acc += 400  ->  499... which is also "LOADI 99"!
    (STORE,   4),   #  2: memory[4] = 499 — overwrite an instruction AHEAD
    (LOADI,   7),   #  3: acc = 7 (just so we can see it change)
    (LOADI,  11),   #  4: the listing says acc = 11 — but by the time the
                    #     program counter arrives, this cell holds 499
    (STORE,  91),   #  5: result = acc
    (HALT,    0),   #  6: stop
]


def assemble(program):
    """Tuples are for human eyes. In memory, an instruction is ONE integer."""
    return [op * 100 + arg for op, arg in program]


def run(program, trace=False, data=None):
    memory = [0] * 100               # ONE memory: just 100 integers
    for i, word in enumerate(assemble(program)):
        memory[i] = word             # the program is loaded like any data
    memory[92] = 1                   # constant 1
    for addr, val in (data or {}).items():
        memory[addr] = val
    acc, pc, cycles = 0, 0, 0

    while True:
        word = memory[pc]            # FETCH: read a number, nothing more
        opcode, arg = divmod(word, 100)   # DECODE: split the number
        cycles += 1
        if not 0 <= opcode < len(NAMES):
            print(f"invalid opcode {opcode} at pc {pc} (word {word}) — halting")
            return memory, cycles
        if trace:
            print(f"cycle {cycles:3}  pc={pc:2}  [{word:3}] {NAMES[opcode]:6}{arg:3}"
                  f"   acc={acc:4}  counter={memory[90]:3} sum={memory[91]:4}")
        pc += 1
        if   opcode == LOAD:  acc = memory[arg]              # EXECUTE
        elif opcode == STORE: memory[arg] = acc
        elif opcode == ADD:   acc += memory[arg]
        elif opcode == SUB:   acc -= memory[arg]
        elif opcode == LOADI: acc = arg
        elif opcode == JUMP:  pc = arg
        elif opcode == JZERO: pc = arg if acc == 0 else pc
        elif opcode == HALT:  return memory, cycles


def dump(memory, rows):
    for lo, hi in rows:
        cells = "  ".join(f"{memory[i]:3}" for i in range(lo, hi + 1))
        print(f"  cells {lo:2}-{hi:2}:  {cells}")


if __name__ == "__main__":
    trace = "--trace" in sys.argv

    print("=== Act 1: 1+2+...+10, one cycle at a time ===\n")
    memory, cycles = run(SUM_PROGRAM, trace=trace)
    print(f"1+2+...+10 = {memory[91]}   ({cycles} fetch-decode-execute cycles)")
    if not trace:
        print("(re-run with --trace to watch all of them)")

    print("\n=== Act 2: look at memory — where does the program end? ===\n")
    dump(memory, [(0, 6), (7, 13), (88, 94)])
    print()
    print("Every cell is a plain integer. 410 happens to mean LOADI 10 and")
    print("190 means STORE 90 — but cell 91 holding the ANSWER 55 is the")
    print("same kind of number as cell 0 holding an instruction. Nothing")
    print("in memory marks code as code. That is von Neumann's idea, and")
    print("you are looking straight at it.")

    print("\n=== Act 3: a program rewrites itself while running ===\n")
    before = assemble(SELFMOD_PROGRAM)[4]
    memory, cycles = run(SELFMOD_PROGRAM, trace=trace, data={95: 400})
    print(f"the listing's instruction at address 4: {before}  (LOADI 11)")
    print(f"what cell 4 held when the pc arrived  : {memory[4]}  (LOADI 99)")
    print(f"result stored by the program          : {memory[91]}")
    print()
    print("Instructions 0-2 computed 99 + 400 = 499 and STOREd it at")
    print("address 4 — overwriting an instruction up ahead, with ordinary")
    print("arithmetic, because an instruction IS a number. The program the")
    print("author wrote is not the program that ran. Loaders, JIT compilers")
    print("and self-patching viruses all walk through this exact door;")
    print("chapter 6's bounds.c shows what happens when it's opened by")
    print("accident.")
