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


def truth_table(name, f, arity=2):
    print(f"\n{name}")
    header = " ".join(f"x{i+1}" for i in range(arity)) + " | out"
    print(header)
    print("-" * len(header))
    for values in product((0, 1), repeat=arity):
        print(" ".join(f" {v}" for v in values) + f" |  {f(*values)}")


def prove(name, lhs, rhs, arity=2):
    """A 'proof' Boole-style: check the equation for every 0/1 assignment."""
    ok = all(lhs(*v) == rhs(*v) for v in product((0, 1), repeat=arity))
    print(f"{'PROVED' if ok else 'FALSE '}  {name}")
    return ok


if __name__ == "__main__":
    truth_table("AND = x*y", AND)
    truth_table("OR  = x + y - x*y", OR)
    truth_table("NOT = 1 - x", NOT, arity=1)

    print("\nTheorems, checked by exhausting all cases:")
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
