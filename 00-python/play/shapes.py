"""
shapes.py — the five shapes of data you will use for the whole course:
int, str, list, dict, tuple.

Python ships, built in, the data structures that chapter 7 will make
you build by hand in C. Meet them here as a user; meet them there as
the mechanic. Both meetings matter.

Run it:  python3 shapes.py
"""


def act1():
    print("=== Act 1: integers with no ceiling ===\n")

    print(f"  2 ** 10  = {2 ** 10}")
    print(f"  2 ** 100 = {2 ** 100}")
    print(f"  that's {len(str(2 ** 100))} digits, exact to the last one.\n")

    print("  C's int is a fixed number of mailboxes — 32 bits, overflow at")
    print("  ~2.1 billion. Python's int grows as needed: the interpreter")
    print("  (a C program!) quietly manages a whole row of boxes for you.")
    print("  Chapter 1 will lean on this: Gödel numbering turns statements")
    print("  into integers of absurd size, and Python doesn't blink.\n")


def act2():
    print("=== Act 2: strings — text that refuses to be edited ===\n")

    s = "hello"
    print(f"  s = \"hello\"")
    print(f"  s[0] = {s[0]!r}   s[-1] = {s[-1]!r}   (negative counts from the end)")
    print(f"  s.upper() = {s.upper()!r}   (a NEW string; s is unchanged: {s!r})")

    try:
        s[0] = "H"
    except TypeError as e:
        print(f"  s[0] = \"H\"  ->  TypeError: {e}")
    print()
    print("  Strings are immutable: every 'change' builds a new one. Note the")
    print("  failure mode — a loud, named error at the exact line, not silent")
    print("  corruption. Hold that thought until chapter 6's bounds.c.\n")


def act3():
    print("=== Act 3: the list — a row that grows on demand ===\n")

    primes = [2, 3, 5, 7]
    print(f"  primes = {primes}")
    primes.append(11)
    print(f"  primes.append(11)  ->  {primes}")
    print(f"  primes[1:3] = {primes[1:3]}   (a slice: new list, elements 1 and 2)")
    print(f"  len(primes) = {len(primes)}")
    print(f"  mixed types are legal: {[1, 'two', [3, 4]]}\n")

    print("  One keyword, no size declared, grows forever. In chapter 7 you")
    print("  will build exactly this in C (dynamic_array.c) and learn what")
    print("  append actually costs: malloc, copy, free, done by hand.\n")


def act4():
    print("=== Act 4: the dict — look up by name, not by position ===\n")

    age = {"ada": 36, "alan": 41}
    print(f"  age = {age}")
    print(f"  age[\"ada\"] = {age['ada']}")
    age["grace"] = 85
    print(f"  age[\"grace\"] = 85  ->  {age}")
    print(f"  \"alan\" in age ? {'alan' in age}\n")

    print("  The dict is Python's crown jewel: near-instant lookup by key,")
    print("  any size. The whole language runs on it (every module, class")
    print("  and object keeps its names in one). Chapter 7 builds this exact")
    print("  machine in C — hash_table.c — and shows why lookup is fast.\n")


def act5():
    print("=== Act 5: tuples, and the swap that needs no third variable ===\n")

    point = (3, 4)
    print(f"  point = (3, 4)   (a tuple: like a list, but frozen)")
    x, y = point
    print(f"  x, y = point  ->  x = {x}, y = {y}   (unpacking)")

    a, b = 1, 2
    a, b = b, a
    print(f"  a, b = 1, 2;  a, b = b, a  ->  a = {a}, b = {b}")
    print()
    print("  The classic swap, no temporary variable in sight. Chapter 6 does")
    print("  the same job with three lines and two pointers — swap(&a, &b) —")
    print("  and you will understand both prices and both products.\n")


def act6():
    print("=== Act 6: everything is an object — even types, even functions ===\n")

    print(f"  type(42)        = {type(42)}")
    print(f"  type(\"hello\")   = {type('hello')}")
    print(f"  type([1, 2])    = {type([1, 2])}")
    print(f"  type(type(42))  = {type(type(42))}   (types are objects too)")
    print(f"  type(len)       = {type(len)}\n")

    print("  'Everything is an object' is not a slogan: it means every value,")
    print("  function and type can be labeled, passed, and stored like any")
    print("  other. functions.py cashes this cheque.\n")


if __name__ == "__main__":
    act1()
    act2()
    act3()
    act4()
    act5()
    act6()
    print("Five shapes — int, str, list, dict, tuple — cover ninety percent")
    print("of all Python ever written; float, bool and set (the chapter's")
    print("bit players) mop up most of the rest.")
