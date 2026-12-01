from collections import Counter
from itertools import combinations

m = 42
steps = {1, 2, 3, 6, 8, 11, 12, 14, 18, 19}
P = {0, 21} | steps | {-x % m for x in steps}
S = {0, 2, 7, 8, 13, 14, 16, 17, 21, 23, 24, 25, 27,
     28, 29, 30, 31, 32, 35, 40}
vertices = range(2 * m)


def red(u, v):
    u, v = sorted((u, v))
    d = (v - u) % m
    if v < m:
        return d in P
    if u >= m:
        return d not in P
    return d in S


def overlap(T, d):
    return sum((x + d) % m in T for x in T)


def verify():
    overlaps = {d: overlap(P, d) + overlap(S, d) for d in range(1, m)}
    assert max(overlaps.values()) == 21
    hist = {True: Counter(), False: Counter()}
    for u, v in combinations(vertices, 2):
        color = red(u, v)
        pages = sum(red(u, w) == color and red(v, w) == color
                    for w in vertices if w != u and w != v)
        if u < m <= v:
            predicted = 19 if color else 21
        else:
            predicted = overlaps[(v - u) % m] - 2 * color
        assert pages == predicted, (u, v, pages, predicted)
        hist[color][pages] += 1
    assert hist[True] == {17: 42, 18: 315, 19: 1344}
    assert hist[False] == {19: 42, 20: 315, 21: 1428}
    for color, label in ((True, "Red"), (False, "Blue")):
        print(label, dict(sorted(hist[color].items())))


if __name__ == "__main__":
    verify()
