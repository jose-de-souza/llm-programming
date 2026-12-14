#!/usr/bin/env python3
"""Gödel's trick #1, runnable: statements ABOUT math can become numbers IN math.

Gödel's 1931 proof rests on an encoding: give every symbol a number, then
pack a whole formula into ONE number using prime factorization (the
Fundamental Theorem of Arithmetic from school guarantees we can unpack it
uniquely). Once formulas are numbers, arithmetic can talk about formulas —
including about itself. That self-reference is the engine of the
incompleteness theorem, and the same idea (code = data = numbers) is why a
computer can store its own program in memory.

    python3 godel_numbering.py
"""

SYMBOLS = {"0": 1, "S": 2, "=": 3, "+": 4, "*": 5, "(": 6, ")": 7, "x": 8}
INVERSE = {v: k for k, v in SYMBOLS.items()}


def primes():
    """Infinite prime generator (trial division — fine for short formulas)."""
    found = []
    n = 2
    while True:
        if all(n % p for p in found):
            found.append(n)
            yield n
        n += 1


def godel_number(formula: str) -> int:
    """Encode: 2^code(s1) * 3^code(s2) * 5^code(s3) * ..."""
    g = 1
    for prime, symbol in zip(primes(), formula):
        g *= prime ** SYMBOLS[symbol]
    return g


def decode(g: int) -> str:
    """Decode by factoring — possible ONLY because factorization is unique."""
    out = []
    for p in primes():
        if g == 1:
            break
        e = 0
        while g % p == 0:
            g //= p
            e += 1
        out.append(INVERSE[e])
    return "".join(out)


if __name__ == "__main__":
    # "S0 + S0 = SS0" is formal arithmetic for 1 + 1 = 2 (S means successor).
    formula = "S0+S0=SS0"
    g = godel_number(formula)
    print(f"formula        : {formula}   (this is '1+1=2')")
    print(f"Gödel number   : {g}")
    print(f"decoded back   : {decode(g)}")
    print()
    print("The statement '1+1=2' IS now the number above. Arithmetic can")
    print("now make statements about statements. Gödel built one that says")
    print("'this statement has no proof' — true, but unprovable.")
