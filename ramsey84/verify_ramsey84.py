"""Verify Dinkale's 84-vertex book Ramsey certificate using Python 3."""
from collections import Counter
from itertools import combinations

MODULUS = 42
FIRST = {1, 2, 3, 6, 8, 11, 12, 14, 18, 19, 21, 23, 24, 28, 30,
         31, 34, 36, 39, 40, 41}
SECOND = {4, 5, 7, 9, 10, 13, 15, 16, 17, 20, 22, 25, 26, 27,
          29, 32, 33, 35, 37, 38}
CROSS = {0, 2, 7, 8, 13, 14, 16, 17, 21, 23, 24, 25, 27, 28,
         29, 30, 31, 32, 35, 40}


def is_red(u, v):
    """Read the color from the three original lists of red differences."""
    if u == v:
        raise ValueError("An edge must have two distinct vertices")
    if u > v:
        u, v = v, u
    if v < MODULUS:
        differences = FIRST
    elif u >= MODULUS:
        differences = SECOND
    else:
        differences = CROSS
    return (v - u) % MODULUS in differences


def overlap(residues, shift):
    return sum((x + shift) % MODULUS in residues for x in residues)


def main():
    residues = set(range(MODULUS))
    closed_first = FIRST | {0}
    if SECOND != residues - closed_first or len(FIRST) != 21 or len(CROSS) != 20:
        raise ValueError("Unexpected block sizes or partition")
    if FIRST != {-x % MODULUS for x in FIRST} or not CROSS <= residues:
        raise ValueError("Invalid difference set")

    profile = {d: overlap(closed_first, d) + overlap(CROSS, d)
               for d in range(1, MODULUS)}
    if max(profile.values()) > 21:
        raise ValueError("Cyclic overlap exceeds the required bound")
    print("Cyclic overlaps for shifts 1 through 21:")
    print(*(profile[d] for d in range(1, 22)))

    vertices = range(2 * MODULUS)
    counts = {True: Counter(), False: Counter()}
    for u, v in combinations(vertices, 2):
        red = is_red(u, v)
        pages = sum(is_red(u, w) == red and is_red(v, w) == red
                    for w in vertices if w != u and w != v)
        if u < MODULUS <= v:
            predicted = 19 if red else 21
        else:
            predicted = profile[(v - u) % MODULUS] - (2 if red else 0)
        if pages != predicted:
            raise ValueError(f"Overlap formula disagrees on edge {(u, v)}")
        counts[red][pages] += 1

    for red, name, limit in [(True, "red", 19), (False, "blue", 21)]:
        hist = counts[red]
        print(f"{name}: {sum(hist.values())} edges, maximum {max(hist)} pages")
        print("  pages -> edges:", dict(sorted(hist.items())))
        if max(hist) > limit:
            raise ValueError(f"Forbidden {name} book")
    print("Verified the 84-vertex witness for R(B20,B22) >= 85.")


if __name__ == "__main__":
    main()
