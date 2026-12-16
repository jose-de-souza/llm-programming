"""
objects.py — classes: shapes you define yourself.

The chapter's five built-in shapes (int, str, list, dict, tuple) run
out the moment your data has structure of its own. A class is how you
add a sixth shape: data plus the functions that belong with it, under
one name. Everything here is the full class syntax you need to read
the PyTorch models of chapters 10 and 11 — those add only the one
decorator the chapter prose explains. There is no more to that
grammar.

Run it:  python3 objects.py
"""


class Account:
    """A bank account: an owner, a balance, and the verbs that fit."""

    def __init__(self, owner):          # runs at birth; self IS the object
        self.owner = owner
        self.balance = 0

    def deposit(self, amount):
        if amount <= 0:
            raise ValueError(f"deposit must be positive, got {amount}")
        self.balance += amount

    def __repr__(self):                 # how the object prints itself
        return f"Account({self.owner!r}, balance={self.balance})"


class Savings(Account):                 # a Savings IS an Account, plus...
    def __init__(self, owner, rate):
        super().__init__(owner)         # the parent's birth runs first
        self.rate = rate                # ...then the child adds its own

    def add_interest(self):
        self.deposit(self.balance * self.rate / 100)


class Sentence:
    """Teach Python two dunders and it hands you len, [], and for."""

    def __init__(self, text):
        self.words = text.split()

    def __len__(self):
        return len(self.words)

    def __getitem__(self, i):           # i may be an index or a slice
        return self.words[i]


def act1():
    print("=== Act 1: a class is born — data and verbs under one name ===\n")

    ada = Account("ada")
    alan = Account("alan")
    ada.deposit(100)
    print(f'  ada = Account("ada"); alan = Account("alan"); ada.deposit(100)')
    print(f"  ada.balance  = {ada.balance}")
    print(f"  alan.balance = {alan.balance}   <- each object carries its own data\n")

    print("  class Account: names the shape. __init__ runs at birth and")
    print("  writes the starting data onto self. deposit() is a verb that")
    print("  belongs to the shape. Two instances, one set of methods.\n")


def act2():
    print("=== Act 2: self is not magic — it's the first argument ===\n")

    acc = Account("grace")
    acc.deposit(50)
    Account.deposit(acc, 25)            # the same call, undisguised
    print(f'  acc.deposit(50)          — the dot syntax you will use')
    print(f'  Account.deposit(acc, 25) — the SAME call, undisguised')
    print(f"  acc.balance = {acc.balance}\n")

    print("  A method is an ordinary function whose first parameter is the")
    print("  object; the dot fills it in. Chapter 0's 'functions are")
    print("  values' already covered this — a class is close kin to the")
    print("  dispatch dict: verbs selected by name, bound to data.\n")


def act3():
    print("=== Act 3: dunders — how your shape joins the language ===\n")

    acc = Account("ada")
    acc.deposit(100)
    print(f"  print(acc) -> {acc}    (__repr__ decides this)\n")

    s = Sentence("attention is all you need")
    print(f'  s = Sentence("attention is all you need")')
    print(f"  len(s)  = {len(s)}          (len() just calls s.__len__())")
    print(f"  s[0]    = {s[0]!r}")
    print(f"  s[-2:]  = {s[-2:]}")
    print("  for w in s: ...  ->", " ".join(w for w in s))
    print()
    print("  Two dunder methods, and your shape speaks len, [], slices and")
    print("  for — the same grammar as the built-ins, because the built-ins")
    print("  are classes too: \"abc\".upper() was a method call all along.\n")


def act4():
    print("=== Act 4: inheritance — a shape built on a shape ===\n")

    pot = Savings("ada", rate=10)
    pot.deposit(200)
    pot.add_interest()
    print(f'  class Savings(Account): ...   # a Savings IS an Account, plus')
    print(f'  pot = Savings("ada", rate=10); pot.deposit(200); pot.add_interest()')
    print(f"  pot.balance = {pot.balance:.0f}")
    print(f"  isinstance(pot, Account) = {isinstance(pot, Account)}\n")

    print("  Savings opened its birth with super().__init__(owner) — the")
    print("  parent's __init__ runs first, then the child adds its rate —")
    print("  wrote ONE new verb, and inherited the rest: deposit, __repr__,")
    print("  the refusal of negative amounts. This is the whole trick")
    print("  chapters 10-11 ride: PyTorch ships a base class, nn.Module,")
    print("  with the training machinery built in; you write")
    print("  class MiniGPT(nn.Module):  open __init__ with super().__init__(),")
    print("  fill it with your layers and forward() with your arithmetic,")
    print("  and inherit the rest. You now know that entire syntax.\n")


def act5():
    print("=== Act 5: everything is an object — the case closes ===\n")

    acc = Account("ada")
    print(f"  type(acc)          = {type(acc).__name__}")
    print(f"  type(Account)      = {type(Account).__name__}   <- the class is an object too")
    print(f"  acc.__dict__       = {acc.__dict__}")
    print()
    print("  An object is a dict of data (there it is, literally) plus a")
    print("  class full of functions to act on it. Labels, dicts and")
    print("  functions — the chapter's earlier pieces — assembled into a")
    print("  machine for making new shapes. There is no deeper secret.\n")


if __name__ == "__main__":
    act1()
    act2()
    act3()
    act4()
    act5()
    print("A class is data plus its verbs under one name; self is the first")
    print("argument; dunders plug your shape into the language; inheritance")
    print("starts you from a shape that already works.")
