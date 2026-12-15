#!/usr/bin/env python3
"""Boole's big idea, runnable: logic is just algebra over {0, 1}.

High-school algebra has x*y and x+y over numbers. Boole noticed that if a
variable can only be 0 ("false") or 1 ("true"), then

    AND is multiplication:   x AND y = x*y
    NOT is subtraction:      NOT x   = 1 - x
    OR  can be built:        x OR y  = x + y - x*y   (so it stays 0 or 1)

Every theorem of propositional logic becomes an equation you can CHECK by
trying all combinations of 0 and 1. That brute-force check is a truth table,
and it is exactly what a computer does with voltages. Run me:

    python3 boolean_algebra.py
"""

from itertools import product


def AND(x, y):
    return x * y


def NOT(x):
    return 1 - x


def OR(x, y):
    return x + y - x * y


def NAND(x, y):
    return 1 - x * y          # NOT(x AND y), in one arithmetic step


def truth_table(name, f, arity=2):
    print(f"\n{name}")
    header = " ".join(f"x{i+1}" for i in range(arity)) + " | out"
    print(header)
    print("-" * len(header))
    for values in product((0, 1), repeat=arity):
        print(" ".join(f" {v}" for v in values) + f" |  {f(*values)}")


def prove(name, lhs, rhs, arity=2):
    """A 'proof' Boole-style: check the equation in every possible world.

    With n variables there are exactly 2^n worlds; if the two sides agree
    in all of them, they are the same thing. If not, we can do something
    no vague argument ever can: produce the EXACT world where it fails.
    """
    for v in product((0, 1), repeat=arity):
        if lhs(*v) != rhs(*v):
            world = ", ".join(f"x{i+1}={val}" for i, val in enumerate(v))
            print(f"FALSE   {name}")
            print(f"        counterexample: {world}  ->  "
                  f"left side = {lhs(*v)}, right side = {rhs(*v)}")
            return False
    print(f"PROVED  {name}")
    return True


if __name__ == "__main__":
    print("=== Act 1: the three operations are arithmetic ===")
    truth_table("AND = x*y", AND)
    truth_table("OR  = x + y - x*y", OR)
    truth_table("NOT = 1 - x", NOT, arity=1)

    print("\n=== Act 2: theorems, proven by exhausting all worlds ===\n")
    prove("De Morgan 1:  NOT(x AND y) = NOT(x) OR NOT(y)",
          lambda x, y: NOT(AND(x, y)),
          lambda x, y: OR(NOT(x), NOT(y)))
    prove("De Morgan 2:  NOT(x OR y) = NOT(x) AND NOT(y)",
          lambda x, y: NOT(OR(x, y)),
          lambda x, y: AND(NOT(x), NOT(y)))
    prove("Idempotence:  x AND x = x   (Boole wrote it as x*x = x!)",
          lambda x: AND(x, x), lambda x: x, arity=1)
    prove("Distributivity: x AND (y OR z) = (x AND y) OR (x AND z)",
          lambda x, y, z: AND(x, OR(y, z)),
          lambda x, y, z: OR(AND(x, y), AND(x, z)), arity=3)

    # XOR is 'x or y but not both' — addition modulo 2. Try building more!
    prove("XOR as algebra: (x + y) mod 2 = (x OR y) AND NOT(x AND y)",
          lambda x, y: (x + y) % 2,
          lambda x, y: AND(OR(x, y), NOT(AND(x, y))))

    print("\n=== Act 3: a FALSE theorem, caught in the act ===\n")
    print("The prover isn't a yes-machine. Feed it a plausible-sounding lie:\n")
    prove("Bogus law:    NOT(x AND y) = NOT(x) AND NOT(y)",
          lambda x, y: NOT(AND(x, y)),
          lambda x, y: AND(NOT(x), NOT(y)))
    print("\n'They're not both guilty' does NOT mean 'both are innocent' —")
    print("and the checker hands you the exact world that settles it. A")
    print("proof that won't come is a disappointment; a counterexample is")
    print("a fact.")

    print("\n=== Act 4: one operation to rule them all ===\n")
    print("Define NAND = 1 - x*y  (NOT-AND). Claim: NOT, AND, OR can all be")
    print("built from NAND alone. Don't trust it — exhaust it:\n")
    prove("NOT x    = x NAND x",
          lambda x: NOT(x),
          lambda x: NAND(x, x), arity=1)
    prove("x AND y  = (x NAND y) NAND (x NAND y)",
          lambda x, y: AND(x, y),
          lambda x, y: NAND(NAND(x, y), NAND(x, y)))
    prove("x OR y   = (x NAND x) NAND (y NAND y)",
          lambda x, y: OR(x, y),
          lambda x, y: NAND(NAND(x, x), NAND(y, y)))
    print("\nEvery logical expression whatsoever can therefore be written in")
    print("NAND alone. A NAND is two transistors; chapter 3 solders the idea.")

    print("\n=== Act 5: logic IS arithmetic — a one-bit adder ===\n")
    print("Add two one-bit numbers. The sum bit is XOR, the carry bit is AND:")
    print("\n x   y  | carry sum   (i.e. x + y in binary)")
    print("--------|----------")
    for x, y in product((0, 1), repeat=2):
        s = (x + y) % 2            # XOR
        c = AND(x, y)
        print(f" {x} + {y}  |   {c}    {s}     ({x} + {y} = {c}{s})")
    print("\nThe last row is the famous one: 1 + 1 = 10 in binary — sum 0,")
    print("carry 1. Addition is not something extra a computer knows; it is")
    print("logic. Chapter 3 chains eight of these into a machine that adds")
    print("whole numbers using nothing but NAND.")
