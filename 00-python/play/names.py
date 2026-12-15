"""
names.py — the single picture that explains Python: names are sticky
labels, and every value is an object they stick to.

Chapter 6 will give you the opposite picture for C (variables are
mailboxes — fixed boxes that hold bytes). Python has no boxes. It has
objects floating in one big heap, and names that point at them like
labels tied on with string. Assignment never copies an object; it
ties another label on.

Run it:  python3 names.py
"""

import sys


def act1():
    print("=== Act 1: assignment ties a label, nothing moves ===\n")

    x = 42
    print(f"  x = 42         -> x is a label on the object 42")
    print(f"  id(x) = {id(x)}   (the object's identity — think: its address)")

    y = x
    print(f"  y = x          -> a SECOND label on the SAME object")
    print(f"  id(y) = {id(y)}   (identical — nothing was copied)")
    print(f"  x is y ? {x is y}   ('is' asks: same object?)\n")

    print("  C will reserve a new mailbox for y and copy the 42 into it.")
    print("  Python just wrote a second name tag. Two labels, one object.\n")


def act2():
    print("=== Act 2: aliasing — change it under one label, see it under the other ===\n")

    a = [1, 2, 3]
    b = a                       # second label on the SAME list
    print(f"  a = [1, 2, 3];  b = a")
    print(f"  id(a) = {id(a)}")
    print(f"  id(b) = {id(b)}   (same object)\n")

    b.append(4)
    print(f"  b.append(4)    -> we changed the object, via label b")
    print(f"  a = {a}     <- a 'changed' too, though no line mentioned a\n")

    print("  A value changed through a different name: in C that will take")
    print("  a pointer and the * operator. In Python it happens by default,")
    print("  every time two names share one mutable object.\n")


def act3():
    print("=== Act 3: '==' asks about contents, 'is' asks about identity ===\n")

    a = [1, 2, 3]
    b = [1, 2, 3]               # a DIFFERENT list with equal contents
    print(f"  a = [1, 2, 3];  b = [1, 2, 3]   (built separately)")
    print(f"  a == b ? {a == b}    (same contents?)")
    print(f"  a is b ? {a is b}   (same object?)")
    print(f"  id(a) = {id(a)}")
    print(f"  id(b) = {id(b)}\n")

    n = int("1000")             # forced to be built at runtime
    m = int("1000")
    print(f"  n = int(\"1000\");  m = int(\"1000\")")
    print(f"  n == m ? {n == m}     n is m ? {n is m}")
    print("  Equal numbers, two separate objects. Use '==' for values;")
    print("  reserve 'is' for the question 'literally the same object?'\n")


def act4():
    print("=== Act 4: mutation vs rebinding — the distinction that rules Python ===\n")

    a = [1, 2, 3]
    b = a
    b = b + [4]                 # builds a NEW list, moves the label b
    print(f"  b = a;  b = b + [4]    (plus builds a new list)")
    print(f"  a = {a}      <- untouched: b's label moved to a new object")
    print(f"  b = {b}\n")

    a = [1, 2, 3]
    b = a
    b += [4]                    # += on a list MUTATES it in place
    print(f"  b = a;  b += [4]       (+= mutates the list in place)")
    print(f"  a = {a}   <- changed: same object, still shared")
    print(f"  b = {b}\n")

    print("  Mutation changes the object every label sees. Rebinding moves")
    print("  one label and leaves the others behind. Every 'spooky action'")
    print("  bug in Python is these two confused.\n")


def act5():
    print("=== Act 5: nobody calls free() — the interpreter counts labels ===\n")

    a = [1, 2, 3]
    print(f"  a = [1, 2, 3]")
    print(f"  labels on it: {sys.getrefcount(a) - 1}  (sys.getrefcount, minus its own peek)")

    b = a
    print(f"  b = a          -> labels on it: {sys.getrefcount(a) - 1}")

    del b
    print(f"  del b          -> labels on it: {sys.getrefcount(a) - 1}\n")

    print("  When the count hits zero the object is reclaimed, automatically.")
    print("  Chapter 6 will hand you the other deal: malloc gives you memory")
    print("  and NOTHING reclaims it but your own free(). Python's garbage")
    print("  collector is a convenience you can only appreciate after you")
    print("  have been your own.\n")


if __name__ == "__main__":
    act1()
    act2()
    act3()
    act4()
    act5()
    print("The whole file in one line: objects live in one heap; names are")
    print("labels; assignment ties labels; mutation is visible through every")
    print("label on the object. That picture never fails you.")
