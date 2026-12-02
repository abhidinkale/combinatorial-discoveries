# Folkman Construction $G_{765}$ ($F_e(3,3;4) \le 765$) — Technical Note & Verification Bundle

Explicit $765$-vertex $K_4$-free multi-apex deletion construction over $L(785, 53)$ improving the Lange--Radziszowski--Xu ($2012/2013$) $786$-vertex bound by $21$ vertices (note: superseded as a world record by Ali Uyar's $652$-vertex construction in 2026).

## Contents
- `paper_folkman_765.tex` — Detailed technical note / LaTeX manuscript (transparently citing Uyar 2026).
- `BREAKTHROUGH_REPORT.md` — Summary report and metrics.
- `construction_G765.json` & `construct_G765.py` — Deterministic algebraic reconstruction from $L(785, 53)$.
- `edges.txt` & `weights.bin` — Frozen $765$-vertex graph ($54{,}476$ edges) and IEEE-754 `float64` dual weights.
- `verify_folkman.py` & `prove_folkman.cpp` — Graph/rational-dual verifier and out-of-core Apple Accelerate Cholesky prover.

## Verification
```bash
python3 construct_G765.py
python3 verify_folkman.py
python3 verify_folkman.py --run-cholesky   # macOS Accelerate (~3 min)
```
