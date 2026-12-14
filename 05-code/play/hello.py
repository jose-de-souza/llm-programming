#!/usr/bin/env python3
# hello.py — the same program, 60 years of language design later.
#
#   python3 hello.py
#
# Count the ceremony at each rung of the ladder:
#   hello.hex   : 174 bytes you must craft byte by byte
#   hello.s     : ~15 lines, you manage registers and syscalls
#   hello.c     : 5 lines, the compiler manages registers for you
#   hello.lisp  : 1 line, plus an interactive garbage-collected runtime
#   hello.py    : 1 line, same ideas, friendlier clothes

print("Hello, world!")


def factorial(n: int) -> int:
    return 1 if n == 0 else n * factorial(n - 1)


print(f"factorial(10) = {factorial(10)}")

# Python can also treat code as data, LISP-style:
expr = "1 + 2 + 3"
print(f"evaluating the string {expr!r} gives {eval(expr)}")
