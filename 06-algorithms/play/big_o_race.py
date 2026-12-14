#!/usr/bin/env python3
"""Feel big-O with a stopwatch and a step counter.

Two races, no dependencies:

  1. SEARCH: find a number in a sorted list — linear scan vs binary search.
  2. SORT:   bubble sort vs quicksort, counting comparisons.

The point is not that one program is "better written" — both are a few
lines, both are correct. The point is that *how the step count grows with
n* is a property of the method itself, and it dwarfs every other
consideration once n gets big. (Chapter 6 README explains the notation;
this file lets you watch it happen.)
"""

import random
import time

# ---------------------------------------------------------------- search

def linear_search(items, target):
    """Check every item until found. Steps grow like n."""
    steps = 0
    for i, x in enumerate(items):
        steps += 1
        if x == target:
            return i, steps
    return -1, steps


def binary_search(items, target):
    """Halve the search range each step. Steps grow like log2(n).

    Requires the list to be SORTED — that is the deal you strike:
    pay once to sort, then every search is almost free.
    """
    steps = 0
    lo, hi = 0, len(items) - 1
    while lo <= hi:
        steps += 1
        mid = (lo + hi) // 2
        if items[mid] == target:
            return mid, steps
        if items[mid] < target:
            lo = mid + 1
        else:
            hi = mid - 1
    return -1, steps


def search_race():
    print("RACE 1 — search a sorted list for its last element (worst case)")
    print(f"{'n':>12} {'linear steps':>14} {'binary steps':>14}")
    for n in (1_000, 10_000, 100_000, 1_000_000, 10_000_000):
        items = list(range(n))
        target = n - 1                      # worst case for the scan
        _, lin = linear_search(items, target)
        _, bin_ = binary_search(items, target)
        print(f"{n:>12,} {lin:>14,} {bin_:>14,}")
    print()
    print("Each 10x of n multiplies the scan's work by 10 and adds ~3 steps")
    print("to binary search. A phone book of every human on Earth (8e9)")
    print("takes a linear scan 8,000,000,000 looks — and binary search 33.")
    print()


# ----------------------------------------------------------------- sort

def bubble_sort(items):
    """Repeatedly swap adjacent out-of-order pairs. Comparisons ~ n^2/2."""
    a = items[:]
    comparisons = 0
    for end in range(len(a) - 1, 0, -1):
        for i in range(end):
            comparisons += 1
            if a[i] > a[i + 1]:
                a[i], a[i + 1] = a[i + 1], a[i]
    return a, comparisons


def quicksort(items):
    """Hoare 1961: pick a pivot, split around it, recurse on the halves.

    Each level of recursion looks at every element once (~n comparisons),
    and halving reaches lists of size 1 in ~log2(n) levels:
    total ~ n·log2(n).
    """
    comparisons = 0

    def qs(a):
        nonlocal comparisons
        if len(a) <= 1:
            return a
        pivot = a[len(a) // 2]
        less, equal, greater = [], [], []
        for x in a:
            comparisons += 1
            if x < pivot:
                less.append(x)
            elif x > pivot:
                greater.append(x)
            else:
                equal.append(x)
        return qs(less) + equal + qs(greater)

    return qs(items), comparisons


def sort_race():
    print("RACE 2 — sort a shuffled list")
    print(f"{'n':>8} {'bubble cmps':>14} {'quick cmps':>12} "
          f"{'bubble time':>12} {'quick time':>11}")
    bubble_secs_per_cmp = None
    for n in (500, 1_000, 2_000, 4_000):
        items = random.sample(range(n * 10), n)
        t0 = time.perf_counter(); _, bc = bubble_sort(items)
        t1 = time.perf_counter(); _, qc = quicksort(items)
        t2 = time.perf_counter()
        print(f"{n:>8,} {bc:>14,} {qc:>12,} {t1-t0:>11.3f}s {t2-t1:>10.3f}s")
        bubble_secs_per_cmp = (t1 - t0) / bc
    # Extrapolate bubble sort to a million items: n^2/2 comparisons.
    n = 1_000_000
    est = bubble_secs_per_cmp * n * n / 2
    print()
    print(f"Doubling n roughly 4x-es bubble's work but only ~2x-es quicksort's.")
    print(f"Extrapolation: bubble-sorting {n:,} items on this machine ≈ "
          f"{est/3600:.1f} hours. Quicksort does it in seconds.")
    print("Same computer, same language, same correct answer — the only")
    print("difference is the exponent. That difference is the subject of")
    print("this chapter.")


if __name__ == "__main__":
    search_race()
    sort_race()
