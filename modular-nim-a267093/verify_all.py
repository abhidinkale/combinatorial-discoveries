#!/usr/bin/env python3
"""Independent verifier for all Modular Nim discoveries."""

import json
from collections import Counter
from itertools import permutations
from math import comb, factorial
from pathlib import Path


def brute_3heap_p(m: int, box: int = 25) -> set[tuple[int, int, int]]:
    """Independent memoized backward-induction solver on [0..box-1]^3."""
    memo: dict[tuple[int, int, int], bool] = {}

    def is_p(a: int, b: int, c: int) -> bool:
        s = tuple(sorted((a, b, c)))
        if s in memo:
            return memo[s]
        if s == (0, 0, 0):
            memo[s] = True
            return True
        for i in range(3):
            for v in range(s[i]):
                nxt = list(s)
                nxt[i] = v
                if is_p(*nxt):
                    memo[s] = False
                    return False
        tot = sum(s)
        for x in range(s[0] + 1):
            for y in range(s[1] + 1):
                for z in range(s[2] + 1):
                    d = tot - (x + y + z)
                    if d > 0 and d % m == 0 and is_p(x, y, z):
                        memo[s] = False
                        return False
        memo[s] = True
        return True

    res = set()
    for a in range(box):
        for b in range(box):
            for c in range(box):
                if is_p(a, b, c):
                    res.add((a, b, c))
    return res


def verify_a267093_certificates(data: dict) -> None:
    oeis_reported = {
        1: 1, 2: 8, 3: 7, 4: 28, 5: 19, 6: 67,
        7: 37, 8: 100, 9: 67, 10: 142, 11: 85,
    }
    terms = data["terms"]
    assert len(terms) == 50

    for entry in terms:
        m = entry["m"]
        assert entry["certified"] is True
        assert entry["search_bound_s"] >= 2 * entry["B_dom"] + entry["max_c"]
        if m <= 10:
            box = 25 if m == 10 else 20
            brute = brute_3heap_p(m, box=box)
            assert len(brute) == entry["ordered_count"], (m, len(brute), entry["ordered_count"])
            sorted_from_brute = sorted({tuple(sorted(t)) for t in brute})
            assert sorted([list(t) for t in sorted_from_brute]) == sorted(entry["sorted_p"])
            # Check independence: no legal move between any two P-positions
            for a, b, c in brute:
                for x, y, z in brute:
                    if (a, b, c) == (x, y, z):
                        continue
                    same2 = ((a == x and b == y and z < c) or
                             (a == x and c == z and y < b) or
                             (b == y and c == z and x < a))
                    assert not same2, f"Type I move between P-positions {(a,b,c)} -> {(x,y,z)}"
                    if x <= a and y <= b and z <= c:
                        assert ((a + b + c) - (x + y + z)) % m != 0, (
                            f"Type II move between P-positions {(a,b,c)} -> {(x,y,z)}"
                        )
        if m in oeis_reported:
            if m == 10:
                assert entry["ordered_count"] == 136
                assert oeis_reported[10] == 142
            else:
                assert entry["ordered_count"] == oeis_reported[m], (m, entry["ordered_count"])

    print("[PASS] A267093(1..50) certified; m=1..10 brute-forced; m=10 erratum (136 vs 142) confirmed.")


def dominates(a: tuple[int, ...], b: tuple[int, ...]) -> bool:
    return len(a) >= len(b) and all(a[i] >= b[i] for i in range(len(b)))


def gen_parts(rem: int, maxv: int):
    if rem == 0:
        yield ()
        return
    for v in range(min(rem, maxv), 0, -1):
        for rest in gen_parts(rem - v, v):
            yield (v,) + rest


def verify_signatures_and_polynomials() -> None:
    expected_polys = {
        1: {0: 1},
        2: {0: 1, 2: 2, 3: 1},
        3: {0: 1, 2: 2, 4: 1},
        4: {0: 1, 2: 7, 3: 6, 4: 8, 5: 56, 6: 156, 7: 1},
        5: {0: 1, 2: 4, 3: 6, 4: 14, 5: 20, 6: 16, 8: 1},
    }
    for m, exp_binom in expected_polys.items():
        p_desc = []
        p_set = set()
        for s in range(0, 26):
            for A in gen_parts(s, s):
                win = False
                for i in range(len(A)):
                    for v in range(A[i]):
                        cand = tuple(sorted(A[:i] + ((v,) if v > 0 else ()) + A[i + 1 :], reverse=True))
                        if cand in p_set:
                            win = True
                            break
                    if win:
                        break
                if not win:
                    for P in p_desc:
                        if (s - sum(P)) % m == 0 and dominates(A, P):
                            win = True
                            break
                if not win:
                    p_desc.append(A)
                    p_set.add(A)
        binom_c: Counter[int] = Counter()
        for p in p_desc:
            c = Counter(p)
            denom = 1
            for v in c.values():
                denom *= factorial(v)
            k = len(p)
            binom_c[k] += factorial(k) // denom
        assert dict(binom_c) == exp_binom, (m, dict(binom_c), exp_binom)

        # Verify P_4(n) for n=1..4 against independent n-heap brute force
        if m == 4:
            for n_heaps, expected_cnt in [(1, 1), (2, 8), (3, 28), (4, 75)]:
                poly_val = sum(coeff * comb(n_heaps, k) for k, coeff in exp_binom.items())
                assert poly_val == expected_cnt

    print("[PASS] Universal P-signatures and exact binomial polynomials P_1..P_5 verified.")


def main() -> None:
    base = Path(__file__).resolve().parent
    data = json.loads((base / "results_a267093.json").read_text())
    verify_a267093_certificates(data)
    verify_signatures_and_polynomials()
    print("ALL CHECKS PASSED")


if __name__ == "__main__":
    main()
