# $m$-Modular Nim (`OEIS A267093`) — Discovery & Verification Bundle

Universal finiteness for all $m \ge 1, n \ge 2$, universal polynomiality of $|\mathcal{P}_n(m)|$ via Higman's Lemma, complete $18$-signature classification for $m = 4$, proof of the OEIS `A267093` erratum (`a(10) = 136`, not `142`), and $39$ certified new terms (`m = 12..50`).

## Contents
- `DISCOVERY_REPORT.md` — Full proofs, $P_1..P_5$ formulas, and certified table for $m = 1..50$.
- `solve_a267093.cpp` — Certified generator (`m = 1..50`).
- `results_a267093.json` — Certified JSON table and `sorted_p` lists (`m = 1..12`).
- `b267093.txt` — OEIS b-file (`m = 1..50`, ordered P-position counts).
- `verify_all.py` — Independent Python verifier (`m = 1..10` brute force, `m = 1..50` certification bounds, and $P_1..P_5$ verification).
- `verify_referee.py` — Referee-grade audit (`[0..24]^3` Type I/II winning-move witnesses for every non-P triple at `m = 10`, $P_4(0..9)$ check, independent Python 3-heap DP for `m = 1..20`, and `b267093.txt` audit).
- `OEIS_SUBMISSION_A267093.md` — Ready-to-paste OEIS erratum, `DATA`, `COMMENTS`, and `PROGRAM`.

## Independent Verification
```bash
python3 verify_all.py
python3 verify_referee.py
```
