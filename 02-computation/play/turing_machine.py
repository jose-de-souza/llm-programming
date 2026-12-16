#!/usr/bin/env python3
"""A Turing machine you can watch, in ~40 lines of actual machinery.

Turing's 1936 paper defines a device with: an infinite tape of symbols, a
read/write head, a finite set of states, and a rule table
(state, symbol) -> (write, move, next state). That's ALL. Everything your
laptop does reduces to this. Here we run a machine that adds 1 to a binary
number — the same algorithm you use on paper, carried out by the table —
then swap in OTHER rule tables without touching the machinery, which is
the universal-machine idea in miniature: one mechanism, many programs.

    python3 turing_machine.py          # watch it increment 1011 (=11) to 1100 (=12)
    python3 turing_machine.py 111111   # pick your own binary number
"""

import sys


def run(tape_str, rules, state, halt_state, show=True, budget=None):
    """The ENTIRE computer. Read, look up, write, move — forever.

    budget: if given, give up after that many steps and return None.
    (That's not a halting DECISION — see Act 3.)
    """
    tape = dict(enumerate(tape_str))     # sparse infinite tape
    head = len(tape_str) - 1             # start at the rightmost digit
    steps = 0
    while state != halt_state:
        if budget is not None and steps >= budget:
            return None                  # out of patience, not out of answer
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

# A DIFFERENT machine: does the input hold an even number of 1s?
# Walk left flipping between states 'even' and 'odd'; at the blank past
# the left edge, stamp the verdict (E or O) onto the tape.
PARITY = {
    ("even", "1"): ("1", "L", "odd"),
    ("even", "0"): ("0", "L", "even"),
    ("even", "_"): ("E", "L", "done"),
    ("odd", "1"): ("1", "L", "even"),
    ("odd", "0"): ("0", "L", "odd"),
    ("odd", "_"): ("O", "L", "done"),
}

# And a machine that NEVER halts: it marches right, forever.
LOOPER = {
    ("go", "0"): ("0", "R", "go"),
    ("go", "1"): ("1", "R", "go"),
    ("go", "_"): ("_", "R", "go"),
}

if __name__ == "__main__":
    n = sys.argv[1] if len(sys.argv) > 1 else "1011"

    print("=== Act 1: binary increment, step by step ===\n")
    print(f"input : {n} (decimal {int(n, 2)})")
    result = run(n, INCREMENT, state="carry", halt_state="done")
    print(f"output: {result} (decimal {int(result, 2)})")
    print("\nNo arithmetic unit anywhere — just a lookup table, a tape and a")
    print("head. The machine doesn't know what numbers are.\n")

    print("=== Act 2: same machinery, different table = different machine ===\n")
    print(f"Swap in the PARITY table — run() is untouched:\n")
    result = run(n, PARITY, state="even", halt_state="done", show=False)
    ones = n.count("1")
    print(f"input : {n}  ({ones} ones)")
    print(f"output: {result}   (the verdict is stamped on the tape:")
    print(f"        E = even number of 1s, O = odd)")
    print()
    print("Pause on what just happened: the 'hardware' (run) never changed;")
    print("the rule table is data we hand it. A machine whose behaviour is")
    print("set by a table you feed it — that is software. To be precise,")
    print("run() plays the universal machine's part from OUTSIDE the model;")
    print("Turing's bombshell was that one fixed rule table INSIDE the model")
    print("can do run()'s job, reading the other machine's table off the")
    print("tape. Your laptop is that trick in silicon; its apps are tables.\n")

    print("=== Act 3: the halting problem knocks ===\n")
    print("The LOOPER table marches right forever. Run it with a budget:\n")
    result = run(n, LOOPER, state="go", halt_state="done",
                 show=False, budget=1000)
    print(f"  1000 steps... gave up. Result: {result}")
    print()
    print("Careful: 'gave up at 1000' is NOT 'never halts' — maybe it stops")
    print("at step 1001. (This one provably doesn't: no rule leads to the")
    print("halt state. WE can see that by reading the table; the budget")
    print("can't.) Turing proved no general method exists: no machine can")
    print("look at every (table, input) pair and decide 'halts or not' in")
    print("finite time. A budget buys you a maybe; certainty isn't for sale.")
