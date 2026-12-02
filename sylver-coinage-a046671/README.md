# Conway's Sylver Coinage $G(3, n)$ (`OEIS A046671`) — Discovery & Verification Bundle

Exact structural theorems, periodic level-set classification ($0 \le g \le 36$), first $3k+2$ non-monotonicity ($G(3, 7046) = 5917 > G(3, 7049) = 5916$), and $19{,}983$ new certified terms extending OEIS `A046671` from $n = 17$ to $n = 20{,}000$.

## Contents
- `paper_sylver_coinage.tex` — arXiv / *Integers*-ready LaTeX manuscript (update author metadata & Zenodo DOI before uploading).
- `DISCOVERY_REPORT.md` — Detailed proofs and summary tables.
- `solve_a046671.cpp` — $O(N^2)$ bitset DP generator ($n = 4..20{,}000$).
- `results_a046671.json` — Complete JSON output including periodic certificates mod $3240$.
- `b046671.txt` — OEIS b-file (`n = 4..20,000`, `19,997` lines).
- `verify_all.py` — Independent Python verifier (OEIS match, raw semigroup brute-force $n=4..23$, naive $(u,v)$ DP $[0..220]^2$, $3240$-residue strong induction, and b-file audit).
- `verify_independent.cpp` — Independent second C++ verifier ($O(N^3)$ check $n=4..452$, 2D cone check $n=4..7502$, and direct `mex` witnesses for $n=7046, 7049$).
- `OEIS_SUBMISSION_A046671.md` — Ready-to-paste OEIS `DATA`, `FORMULA`, and `COMMENTS`.

## Independent Verification
```bash
python3 verify_all.py
g++ -O3 -std=c++17 verify_independent.cpp -o verify_independent && ./verify_independent
```
