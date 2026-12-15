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


def cost(f, *args):
    """Run f once and report how many NANDs it burned."""
    global CALLS
    CALLS = 0
    f(*args)
    return CALLS


if __name__ == "__main__":
    print("=== Act 1: gate truth tables, all derived from nand() ===\n")
    for name, f in [("NOT", None), ("AND", AND), ("OR", OR), ("XOR", XOR)]:
        if name == "NOT":
            print(f"  NOT: 0->{NOT(0)} 1->{NOT(1)}")
        else:
            row = " ".join(f"{a}{b}->{f(a,b)}" for a in (0, 1) for b in (0, 1))
            print(f"  {name}: {row}")

    print("\n=== Act 2: the price list — every gate has a NAND cost ===\n")
    print(f"  NOT        : {cost(NOT, 1):3} NAND")
    print(f"  AND        : {cost(AND, 1, 1):3} NANDs")
    print(f"  OR         : {cost(OR, 1, 1):3} NANDs")
    print(f"  XOR        : {cost(XOR, 1, 0):3} NANDs")
    print(f"  half adder : {cost(half_adder, 1, 1):3} NANDs  (XOR + AND)")
    print(f"  full adder : {cost(full_adder, 1, 1, 1):3} NANDs  (2 half adders + OR)")
    print(f"  add8       : {cost(add8, 99, 58):3} NANDs  (8 full adders)")
    print("\n  Multiply any line by 2 for transistors. Logic isn't free —")
    print("  it has a price list, and chip design is shopping wisely.")

    print("\n=== Act 3: 8-bit addition, gates counted ===\n")
    a, b = 99, 58
    CALLS = 0
    result = add8(a, b)
    print(f"  {a} + {b} = {result}  computed with {CALLS} NAND gates")
    print(f"  = {CALLS * 2} transistors. Your CPU has tens of billions.")

    print("\n=== Act 4: 255 + 1 — watch the carry fall off the end ===\n")
    CALLS = 0
    result = add8(255, 1)
    print(f"  255 + 1 = {result}   (!!)")
    print()
    print("  255 is 11111111 — all eight bits full. Adding 1 sets off the")
    print("  longest possible carry chain: every column says '1+1 = 0,")
    print("  carry 1' and passes the hot potato left... and the ninth bit")
    print("  doesn't exist. The carry falls off the edge of the machine and")
    print("  the sum wraps to 0. This is OVERFLOW — not a bug in the code,")
    print("  a fact of fixed-width hardware. Chapter 6 meets it again as")
    print("  C's int wrapping at ~2.1 billion, and chapter 0's Python only")
    print("  escapes it by paying C to glue rows of these together.")
    print("\nNow build it physically: see the soldering project in ../README.md")
