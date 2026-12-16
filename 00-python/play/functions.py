"""
functions.py — functions are values: label them, store them, pass
them, choose them at runtime.

This is the chapter-0 preview of two ideas the course keeps returning
to: the dispatch table (chapter 4's toy CPU, chapter 6's function
pointers) and the callback (chapter 6's qsort comparator). Python
makes both almost invisible — which is why it pays to see them here
first, where nothing else is going on.

Run it:  python3 functions.py
"""


def act1():
    print("=== Act 1: a def creates an object and ties a label to it ===\n")

    def add(a, b):
        return a + b

    print(f"  def add(a, b): return a + b")
    print(f"  add        = {add}")
    print(f"  add(7, 5)  = {add(7, 5)}")

    plus = add                  # just another label on the same object
    print(f"  plus = add;  plus(7, 5) = {plus(7, 5)}   (same object, new label)\n")

    print("  No special syntax, no '&', no cast: the function is simply a")
    print("  value. Chapter 6 needs int (*op)(int, int) to say the same thing.\n")


def act2():
    print("=== Act 2: the dispatch table — code chosen by key ===\n")

    def add(a, b): return a + b
    def sub(a, b): return a - b
    def mul(a, b): return a * b

    ops = {"+": add, "-": sub, "*": mul}
    print(f"  ops = {{\"+\": add, \"-\": sub, \"*\": mul}}")
    for sym in "+-*":
        print(f"  ops[{sym!r}](7, 5) = {ops[sym](7, 5)}")
    print()
    print("  One call site, three behaviours, decided by data at runtime.")
    print("  Chapter 4's toy CPU does this job with if/elif; chapter 6 builds")
    print("  the table out of raw function addresses. Same idea, three rungs.\n")


def act3():
    print("=== Act 3: arguments are labels — mutation travels, rebinding doesn't ===\n")

    def grow(lst):
        lst.append(4)           # mutates the shared object

    def replace(lst):
        lst = [9, 9, 9]         # moves the LOCAL label only

    a = [1, 2, 3]
    grow(a)
    print(f"  grow(a)    appends via the shared label  ->  a = {a}")

    a = [1, 2, 3]
    replace(a)
    print(f"  replace(a) rebinds its local label only  ->  a = {a}\n")

    print("  Python copies neither the object (C's photocopy rule) nor a")
    print("  pointer you can see — it copies the LABEL. So mutation inside a")
    print("  function is visible outside; rebinding never is. This one rule")
    print("  settles every 'why did/didn't my function change it?' forever.\n")


def act4():
    print("=== Act 4: the mutable-default trap — one object, every call ===\n")

    def register(name, roster=[]):      # the [] is built ONCE, at def time
        roster.append(name)
        return roster

    print(f"  def register(name, roster=[]): roster.append(name); return roster")
    print(f"  register(\"ada\")   -> {register('ada')}")
    print(f"  register(\"alan\")  -> {register('alan')}   <- ada is still there!\n")

    def register_fixed(name, roster=None):
        if roster is None:
            roster = []
        roster.append(name)
        return roster

    print(f"  The default [] is created once, when def runs — every call that")
    print(f"  omits roster shares that one list. The idiom that fixes it:")
    print(f"  roster=None, then 'if roster is None: roster = []' inside.")
    print(f"  register_fixed(\"ada\")  -> {register_fixed('ada')}")
    print(f"  register_fixed(\"alan\") -> {register_fixed('alan')}\n")


def act5():
    print("=== Act 5: the callback — handing your code to a library ===\n")

    words = ["transformer", "ai", "neuron", "gradient"]
    print(f"  words = {words}")
    print(f"  sorted(words)           = {sorted(words)}")
    print(f"  sorted(words, key=len)  = {sorted(words, key=len)}")

    by_last = sorted(words, key=lambda w: w[-1])
    print(f"  sorted(words, key=lambda w: w[-1]) = {by_last}")
    print()
    print("  sorted() knows how to sort but not what matters to you, so you")
    print("  hand it a function. (lambda is just a def too small to deserve a")
    print("  name.) Chapter 6 hands qsort a comparator the same way — there")
    print("  you pass the function's raw address and nobody checks its type.\n")


if __name__ == "__main__":
    act1()
    act2()
    act3()
    act4()
    act5()
    print("Functions are objects; names are labels; a dict of functions is a")
    print("machine that chooses code with data. Keep all three — chapters 4,")
    print("6 and 10 each hand the same ideas back with fewer safety nets.")
