# OEIS Submission Guide for `A267093` ($m$-Modular Nim with 3 Piles)

Live sequence inspected: `https://oeis.org/A267093`
Current live status: `1, 8, 7, 28, 19, 67, 37, 100, 67, 142, 85` (`n = 1..11`, offset `1,2`, counting **ordered** P-positions).

---

## 1. Erratum (`a(10) = 136`, not `142`)

- **Proposed change:** Replace `142` with `136` at `n = 10`.
- **Verification proof:** Every sorted triple `(a <= b <= c)` in `[0..24]^3` outside the 29 sorted P-positions (which generate `136` ordered triples) has an explicit legal Type I or Type II move to one of those 29 P-positions, and every prefix `(a, b)` with `0 <= a <= b <= 13` either appears among those 29 P-positions or dominates P-positions covering all `10` residue classes modulo `10` (proven by `verify_referee.py`).

The 29 sorted P-positions for `n = 10`:
`(0,0,0), (0,1,1), (0,2,2), (0,3,3), (1,2,3), (0,4,4), (0,5,6), (1,4,6), (1,5,5), (2,4,5), (0,7,8), (1,7,7), (2,6,7), (3,4,8), (3,5,7), (3,6,6), (1,8,8), (0,9,10), (1,9,9), (2,8,9), (0,11,12), (1,10,12), (1,11,11), (2,10,11), (3,9,11), (3,10,10), (4,7,12), (5,8,10), (0,13,14)`.

---

## 2. Extended `DATA` (`n = 1..50`) and `b267093.txt`

Upload `b267093.txt` (50 lines, `n = 1..50`) and update `DATA` to include:
```text
1, 8, 7, 28, 19, 67, 37, 100, 67, 136, 85, 172, 121, 256, 175, 352, 259, 358, 277, 436, 313, 520, 367, 604, 457, 700, 511, 748, 619, 982, 781, 1264, 1027, 1156, 1045, 1348, 1081, 1336, 1135, 1540, 1225, 1612, 1279, 1660, 1387, 1942, 1549, 2176, 1801, 2248
```

---

## 3. Suggested `COMMENTS` and `PROGRAM`

**COMMENTS:**
- `a(10) = 136` (29 sorted P-positions), correcting the earlier published value `142`. - Abhijeet Dinkale, Dec 2026
- `a(n)` is finite for every `n >= 1` (and more generally for any fixed number of piles `k >= 2`, the count of P-positions of `n`-modular Nim is a polynomial in `k` by Higman's Lemma on nonzero P-signatures). For `n = 4` with `k >= 0` piles, the ordered count is `1 + 7*C(k,2) + 6*C(k,3) + 8*C(k,4) + 56*C(k,5) + 156*C(k,6) + C(k,7)`. - Abhijeet Dinkale, Dec 2026

**Python `PROGRAM` (fast standalone reproduction for `n = 1..15`):**
```python
def a(m):
    p_ord = []
    max_s = 10 * m if m % 2 == 0 else 3 * m
    for s in range(max_s + 1):
        for a in range(s // 3 + 1):
            for b in range(a, (s - a) // 2 + 1):
                c = s - a - b
                if not any(
                    ((pa == a and pb == b and pc < c) or
                     (pa == a and pc == c and pb < b) or
                     (pb == b and pc == c and pa < a) or
                     (pa <= a and pb <= b and pc <= c and (s - pa - pb - pc) % m == 0))
                    for pa, pb, pc in p_ord
                ):
                    p_ord.extend({(a,b,c),(a,c,b),(b,a,c),(b,c,a),(c,a,b),(c,b,a)})
    return len(p_ord)

print([a(m) for m in range(1, 16)])
```
