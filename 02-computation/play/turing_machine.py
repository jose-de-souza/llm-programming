#!/usr/bin/env python3
"""A Turing machine you can watch, in ~40 lines of actual machinery.

Turing's 1936 paper defines a device with: an infinite tape of symbols, a
read/write head, a finite set of states, and a rule table
(state, symbol) -> (write, move, next state). That's ALL. Everything your
laptop does reduces to this. Here we run a machine that adds 1 to a binary
number — the same algorithm you use on paper, carried out by the table.

    python3 turing_machine.py          # watch it increment 1011 (=11) to 1100 (=12)
    python3 turing_machine.py 111111   # pick your own binary number
"""

import sys


def run(tape_str, rules, state, halt_state, show=True):
    tape = dict(enumerate(tape_str))     # sparse infinite tape
    head = len(tape_str) - 1             # start at the rightmost digit
    steps = 0
    while state != halt_state:
        symbol = tape.get(head, "_")     # "_" is a blank cell
        write, move, state = rules[(state, symbol)]
        tape[head] = write
        head += {"L": -1, "R": +1}[move]
        steps += 1
        if show:
            lo, hi = min(tape), max(tape)
            cells = "".join(tape.get(i, "_") for i in range(lo, hi + 1))
            prefix = f"step {steps:2}  state={state:<6} tape="
            print(prefix + cells)
            print(" " * (len(prefix) + head - lo) + "^")
    lo, hi = min(tape), max(tape)
    return "".join(tape.get(i, "_") for i in range(lo, hi + 1)).strip("_")


# Rule table for binary increment, working right-to-left:
#   carry: 1 becomes 0 and keep moving left; 0 (or blank) becomes 1 and stop.
INCREMENT = {
    ("carry", "1"): ("0", "L", "carry"),   # 1 + carry = 0, carry continues
    ("carry", "0"): ("1", "L", "done"),    # 0 + carry = 1, finished
    ("carry", "_"): ("1", "L", "done"),    # ran off the left edge: new digit
}

if __name__ == "__main__":
    n = sys.argv[1] if len(sys.argv) > 1 else "1011"
    print(f"input : {n} (decimal {int(n, 2)})")
    result = run(n, INCREMENT, state="carry", halt_state="done")
    print(f"output: {result} (decimal {int(result, 2)})")
    print("\nNo arithmetic unit anywhere — just a lookup table, a tape and a")
    print("head. Edit INCREMENT and build your own machine (try decrement!).")
