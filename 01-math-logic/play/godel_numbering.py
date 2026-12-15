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


def exponents(g: int):
    """Read the exponent of each prime back out of g — pure arithmetic:
    nothing here but divide-and-check, the kind of thing arithmetic can
    itself express."""
    out = []
    for p in primes():
        if g == 1:
            break
        e = 0
        while g % p == 0:
            g //= p
            e += 1
        out.append(e)
    return out


def decode(g: int) -> str:
    """Decode by factoring — possible ONLY because factorization is unique."""
    return "".join(INVERSE[e] for e in exponents(g))


def is_equation(g: int) -> bool:
    """A property of a FORMULA, computed on its NUMBER: does it contain '='?

    Note what this function touches: g, division, remainders. It never
    sees a string. 'The formula encoded by g is an equation' has become
    a statement of arithmetic — which is the whole trick.
    """
    return SYMBOLS["="] in exponents(g)


if __name__ == "__main__":
    print("=== Act 1: the encoding, by hand, on a tiny formula ===\n")
    print("Symbol codes:", ", ".join(f"'{s}'={c}" for s, c in SYMBOLS.items()))
    print()
    print("Encode 'S0' (the numeral 1): put each symbol's code in the")
    print("exponent of the next prime:")
    print()
    print("  g('S0') = 2^code(S) * 3^code(0) = 2^2 * 3^1 =", 2**2 * 3**1)
    print()
    print("And 12 decodes only one way: 12 = 2*2*3, so the exponents are")
    print("(2, 1), which spell S,0. Unique factorization (school fact) is")
    print("what makes the phone number dialable in both directions.")

    print("\n=== Act 2: a whole statement becomes one integer ===\n")
    # "S0 + S0 = SS0" is formal arithmetic for 1 + 1 = 2 (S means successor).
    formula = "S0+S0=SS0"
    g = godel_number(formula)
    exps = exponents(g)
    plist = []
    gen = primes()
    for _ in exps:
        plist.append(next(gen))
    factored = " * ".join(f"{p}^{e}" for p, e in zip(plist, exps))
    print(f"formula        : {formula}   (this is '1+1=2')")
    print(f"as a product   : {factored}")
    print(f"Gödel number   : {g}")
    print(f"decoded back   : {decode(g)}")

    print("\n=== Act 3: arithmetic asks questions ABOUT formulas ===\n")
    examples = ["S0+S0=SS0", "SS0*S0", "x=S0"]
    for f in examples:
        gf = godel_number(f)
        print(f"  is_equation(g('{f}'))"
              f"{' ' * (12 - len(f))}= {is_equation(gf)}    (g = {gf})")
    print()
    print("is_equation never saw a string — only divisions and remainders")
    print("on g. 'This formula is an equation' is now a FACT OF ARITHMETIC.")
    print("Gödel pushed the same move all the way up: 'this formula has a")
    print("proof' is also just arithmetic on numbers — monstrous arithmetic,")
    print("but arithmetic. Then he built a formula that, decoded, says")
    print("'this statement has no proof' — true, but unprovable.")
