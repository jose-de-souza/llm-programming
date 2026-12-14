#!/usr/bin/env python3
"""From ONE kind of transistor circuit to arithmetic: NAND is enough.

A NAND gate is two transistors. Shannon's insight (1937/38) is that any
logical — and therefore any arithmetic — function can be wired out of such
gates. This file is honest about it: the ONLY primitive below is nand();
every other function calls nothing else. At the end, 8-bit numbers get added
by a ripple-carry adder made of nothing but NANDs — count them!

    python3 nand_computer.py
"""

CALLS = 0


def nand(a, b):
    """The only primitive. In silicon: two transistors. Here: one line."""
    global CALLS
    CALLS += 1
    return 0 if (a and b) else 1


# ---- everything below is wiring ------------------------------------------

def NOT(a):        return nand(a, a)
def AND(a, b):     return NOT(nand(a, b))
def OR(a, b):      return nand(NOT(a), NOT(b))
def XOR(a, b):     return AND(OR(a, b), nand(a, b))


def half_adder(a, b):
    """Adds two bits: returns (sum, carry). This is 1st-grade column math."""
    return XOR(a, b), AND(a, b)


def full_adder(a, b, carry_in):
    s1, c1 = half_adder(a, b)
    s2, c2 = half_adder(s1, carry_in)
    return s2, OR(c1, c2)


def add8(x, y):
    """Add two 8-bit numbers, bit by bit, carrying — exactly like on paper."""
    xs = [(x >> i) & 1 for i in range(8)]
    ys = [(y >> i) & 1 for i in range(8)]
    out, carry = 0, 0
    for i in range(8):
        s, carry = full_adder(xs[i], ys[i], carry)
        out |= s << i
    return out


if __name__ == "__main__":
    print("gate truth tables, all derived from nand():")
    for name, f in [("NOT", None), ("AND", AND), ("OR", OR), ("XOR", XOR)]:
        if name == "NOT":
            print(f"  NOT: 0->{NOT(0)} 1->{NOT(1)}")
        else:
            row = " ".join(f"{a}{b}->{f(a,b)}" for a in (0, 1) for b in (0, 1))
            print(f"  {name}: {row}")

    a, b = 99, 58
    CALLS = 0
    result = add8(a, b)
    print(f"\n{a} + {b} = {result}  computed with {CALLS} NAND gates")
    print(f"≈ {CALLS * 2} transistors. Your CPU has tens of billions.")
    print("\nNow build it physically: see the soldering project in ../README.md")
