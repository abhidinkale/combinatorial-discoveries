# OEIS Submission Guide for `A046671` (Sylver Coinage $G(3, n)$)

Live sequence inspected: `https://oeis.org/A046671`
Current live status: `2, 3, 1, 4, 6, 1, 7, 8, 1, 9, 11, 1, 12, 14` (`n = 4..17`, offset `4,1`; multiples of `3` included with value `1`; last updated Jun/Jul 2026 by Alex Towell).

---

## 1. Indexing Alignment Check

- `b046671.txt` uses offset `n = 4` (`4 2`, `5 3`, `6 1`, ..., `20000 16747`), matching `https://oeis.org/A046671/b046671.txt` exactly (`19,997` lines, `193,382` bytes < 500 KB limit).

---

## 2. Extended `DATA` (`n = 4..75`) and `b046671.txt`

Upload `b046671.txt` (`n = 4..20000`) and extend `DATA` up to `n = 75`:
```text
2, 3, 1, 4, 6, 1, 7, 8, 1, 9, 11, 1, 12, 14, 1, 15, 15, 1, 17, 19, 1, 20, 21, 1, 23, 24, 1, 26, 27, 1, 28, 28, 1, 31, 31, 1, 33, 34, 1, 36, 36, 1, 39, 39, 1, 41, 41, 1, 44, 44, 1, 46, 47, 1, 49, 50, 1, 52, 51, 1, 54, 55, 1, 56, 56, 1, 58, 59, 1, 62, 62, 1
```

---

## 3. Suggested `FORMULA` and `COMMENTS`

**FORMULA:**
- Define `sg(u, v)` on `u, v >= 0` by `sg(u, v) = mex({sg(i-1, min(v, 2*i)) : 1 <= i <= u} union {sg(min(u, 2*j), j) : 0 <= j < v})`. Then `a(3*k) = 1`, `a(3*k + 1) = sg(k - 1, 2*k)` (`k >= 1`), and `a(3*k + 2) = sg(2*k, k)` (`k >= 1`). - Abhijeet Dinkale, Dec 2026

**COMMENTS:**
- `a(n) != 1` for all `n >= 4` with `3` not dividing `n`, giving an elementary proof that `G(3) = 1` (since `sg(u, v) = 1` iff `(u, v) = (1, 0)` or `v = u + 1`). - Abhijeet Dinkale, Dec 2026
- Level-set dichotomy: `|{ (u,v) : sg(u,v) = g }| < infinity` iff `g = 0` or `g = a(n)` for some `n >= 4` not divisible by `3`. Every `1 <= g <= 36` outside the two coprime branches has an eventually periodic diagonal level set (periods up to `1620`). - Abhijeet Dinkale, Dec 2026
- On the `3*k + 2` branch, `a(n)` is non-decreasing through `n = 7046`, where the first decrease occurs: `a(7046) = 5917 > a(7049) = 5916`. - Abhijeet Dinkale, Dec 2026
