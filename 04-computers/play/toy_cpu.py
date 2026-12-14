#!/usr/bin/env python3
"""A von Neumann machine in one screen: program and data share one memory.

Von Neumann's 1945 EDVAC report describes a computer whose instructions are
stored in the same memory as its data — so programs can be loaded, moved,
and even modified like any other numbers. This toy CPU has one accumulator
register, 100 memory cells, and 8 instructions. The program below sums the
numbers 1..10. Watch the fetch-decode-execute cycle tick.

    python3 toy_cpu.py           # run
    python3 toy_cpu.py --trace   # watch every cycle
"""

import sys

# opcode meanings: each instruction is (opcode, address/value)
LOAD, STORE, ADD, SUB, LOADI, JUMP, JZERO, HALT = range(8)
NAMES = ["LOAD", "STORE", "ADD", "SUB", "LOADI", "JUMP", "JZERO", "HALT"]

# --- the program: sum = 1+2+...+10 ----------------------------------------
# memory cells 90..92 are variables: counter, sum, the constant 1
PROGRAM = [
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


def run(program, trace=False):
    memory = [(0, 0)] * 100          # ONE memory for instructions AND data
    for i, instr in enumerate(program):
        memory[i] = instr            # the program is loaded into memory
    memory[92] = (0, 1)              # constant 1 lives at cell 92
    acc, pc, cycles = 0, 0, 0

    while True:
        opcode, arg = memory[pc]     # FETCH + DECODE
        cycles += 1
        if trace:
            print(f"cycle {cycles:3}  pc={pc:2}  {NAMES[opcode]:6}{arg:3}"
                  f"   acc={acc:4}  counter={memory[90][1]:3} sum={memory[91][1]:4}")
        pc += 1
        if   opcode == LOAD:  acc = memory[arg][1]           # EXECUTE
        elif opcode == STORE: memory[arg] = (0, acc)
        elif opcode == ADD:   acc += memory[arg][1]
        elif opcode == SUB:   acc -= memory[arg][1]
        elif opcode == LOADI: acc = arg
        elif opcode == JUMP:  pc = arg
        elif opcode == JZERO: pc = arg if acc == 0 else pc
        elif opcode == HALT:  return memory[91][1], cycles


if __name__ == "__main__":
    result, cycles = run(PROGRAM, trace="--trace" in sys.argv)
    print(f"1+2+...+10 = {result}   ({cycles} fetch-decode-execute cycles)")
    print("\nThe program is data: it sits in the same memory it manipulates.")
    print("Try: make it compute 10! by changing a few instructions.")
    print("Then look at hello.hex here — the same idea on your REAL cpu.")
