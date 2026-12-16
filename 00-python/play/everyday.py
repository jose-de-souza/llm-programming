"""
everyday.py — the everyday grammar: the six constructions that appear
in nearly every Python file in this course.

Nothing here is deep. All of it is load-bearing: f-strings, slices,
comprehensions, enumerate/zip, exceptions, and files with `with`.
Learn these six and every Python play in the course reads as plain
prose.

Run it:  python3 everyday.py
"""

import os


def act1():
    print("=== Act 1: f-strings — sentences with holes in them ===\n")

    name = "ada"
    score = 19 * 8
    print(f'  name = "ada"; score = 19 * 8')
    print(f'  f"{{name}} scored {{score}}"  ->  "{name} scored {score}"')
    print("  The f before the quote turns {braces} into holes; any")
    print("  expression may stand in the hole.\n")

    loss = 2.302585
    print(f'  After the colon comes formatting — width and precision:')
    print(f'  f"{{loss:.3f}}"   -> "{loss:.3f}"     (3 decimals)')
    print(f'  f"{{loss:10.3f}}" -> "{loss:10.3f}"   (right-aligned, width 10)')
    print(f'  f"step {{7:5}}"   -> "step {7:5}"      (integers align too)')
    print("  Every training loop in chapters 10-11 prints its loss with")
    print("  exactly this: f\"step {step:5}  loss {loss:.3f}\".\n")


def act2():
    print("=== Act 2: slices — any piece of a sequence, by address ===\n")

    s = "transformer"
    print(f'  s = "transformer"')
    print(f"  s[0]    = {s[0]!r}        (counting from 0, as always)")
    print(f"  s[:5]   = {s[:5]!r}    (start to 5 — 5 excluded)")
    print(f"  s[-6:]  = {s[-6:]!r}   (negative counts from the end)")
    print(f"  s[::2]  = {s[::2]!r}   (every 2nd letter)")
    print(f"  s[::-1] = {s[::-1]!r} (step -1: reversed)\n")

    primes = [2, 3, 5, 7, 11]
    copy = primes[:]
    copy.append(13)
    print(f"  primes = {primes}; copy = primes[:]; copy.append(13)")
    print(f"  primes = {primes}   <- untouched")
    print(f"  copy   = {copy}")
    print("  A slice always BUILDS A NEW object — which is why chapter 0's")
    print("  phrasebook offers a[:] as the explicit-copy spell.\n")


def act3():
    print("=== Act 3: comprehensions — a for loop folded into one line ===\n")

    squares = [n * n for n in range(6)]
    print(f"  [n * n for n in range(6)]          = {squares}")

    evens = [n for n in range(10) if n % 2 == 0]
    print(f"  [n for n in range(10) if n % 2 == 0] = {evens}")

    words = ["attention", "is", "all", "you", "need"]
    lengths = {w: len(w) for w in words}
    print(f"  {{w: len(w) for w in words}}")
    print(f"      = {lengths}")
    print("  Read left to right: 'build a list of n*n, for each n in")
    print("  range(6), keeping those where...'. The curly version builds")
    print("  a dict. The course uses these everywhere a C chapter would")
    print("  write a three-line loop.\n")


def act4():
    print("=== Act 4: enumerate and zip — walking with company ===\n")

    words = ["hello", "there", "friend"]
    print(f"  words = {words}")
    print("  for i, w in enumerate(words):       # index AND item, no ceremony")
    for i, w in enumerate(words):
        print(f"      {i}: {w}")
    print()

    counts = [5, 2, 7]
    print(f"  counts = {counts}")
    print("  for w, c in zip(words, counts):     # two lists, zipped in pairs")
    for w, c in zip(words, counts):
        print(f"      {w!r} appeared {c} times")
    print()
    print("  The 'i, w' and 'w, c' in the for-line are tuple unpacking")
    print("  (chapter 0's shapes) working for you on every lap.\n")


def act5():
    print("=== Act 5: errors are objects — catch them by name ===\n")

    print('  int("ten") is a lie, and Python says so, loudly:')
    try:
        int("ten")
    except ValueError as e:
        print(f"      caught: ValueError: {e}")
    print()
    print("  try: guards the risky lines; except NAME: catches exactly")
    print("  that error and no other. Uncaught, the error would climb to")
    print("  the top and print the traceback — read it bottom-up, the")
    print("  last line is the headline.\n")

    def set_rate(percent):
        if not 0 <= percent <= 100:
            raise ValueError(f"rate must be 0-100, got {percent}")
        return percent / 100

    print("  Your own code can refuse bad input the same way — raise:")
    try:
        set_rate(250)
    except ValueError as e:
        print(f"      caught: ValueError: {e}")
    print()
    print("  This is the 'safety on' of the chapter title, as a verb.")
    print("  Chapter 6's C will accept the 250, corrupt something, and")
    print("  say nothing.\n")


def act6():
    print("=== Act 6: files, and the `with` that closes them ===\n")

    with open("guestbook.txt", "w") as f:
        f.write("ada was here\n")
        f.write("alan was here\n")
    print('  with open("guestbook.txt", "w") as f:   # w = write')
    print('      f.write("ada was here\\n") ...')

    with open("guestbook.txt") as f:
        for line in f:
            print(f"      read back: {line.strip()}")
    print()
    print("  `with` opens the file, ties the label f, and GUARANTEES the")
    print("  close when the block ends — even if an error flies through.")
    print("  Anything needing cleanup rides it; chapter 11's mini_gpt")
    print("  opens its training text inside this same `with` — though in")
    print("  one gulp, f.read(), rather than line by line.\n")

    os.remove("guestbook.txt")
    print("  (guestbook.txt removed — the play cleans up after itself.)\n")


if __name__ == "__main__":
    act1()
    act2()
    act3()
    act4()
    act5()
    act6()
    print("Six constructions, one chapter's worth of reading fluency:")
    print("holes in strings, pieces of sequences, folded loops, indexed")
    print("walks, errors by name, files that close themselves.")
