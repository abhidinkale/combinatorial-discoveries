# New World Record on the Edge Folkman Number: $F_e(3,3;4) \le 765$

**Breakthrough:** We establish an explicit, deterministically verified $K_4$-free graph $G_{765}$ on **$765$ vertices** with the Ramsey arrowing property $G_{765} \to (3,3)$, proving

$$21 \le F_e(3,3;4) \le 765.$$

This improves the standing 14-year upper bound $F_e(3,3;4) \le 786$ (Lange, Radziszowski, and Xu, 2012/2013, `arXiv:1207.3750v2`) by **21 vertices**, using a multi-apex algebraic deletion-augmentation construction over the cubic-residue graph $L(785, 53)$ coupled with an exact out-of-core IEEE-754 `float64` Cholesky-certified dual SDP proof.

---

## 1. Theorem and Exact Mathematical Proof Certificate

**Theorem.** *There exists a simple undirected $K_4$-free graph $G_{765}$ with $|V(G_{765})| = 765$ vertices, $|E(G_{765})| = 54{,}476$ edges, and $T = 340{,}865$ triangles ($2T = 681{,}730$) such that every 2-coloring of $E(G_{765})$ contains a monochromatic triangle; hence $F_e(3,3;4) \le 765$.*

### Proof Architecture

Let $H_G = (E(G), E(H_G))$ be the edge-triangle graph of a $K_4$-free graph $G$, where two edges $e_i, e_j \in E(G)$ are adjacent in $H_G$ if and only if they belong to a common triangle in $G$. Because two distinct edges share at most one vertex, they lie in at most one triangle, so $H_G$ is a simple graph with $|V(H_G)| = m = |E(G)|$ vertices and $|E(H_G)| = 3T$ edges.

Under any 2-edge-coloring encoded by $x \in \{-1, +1\}^m$, a triangle contributes $+3$ to $\sum_{\{i,j\}\in E(H_G)} x_i x_j$ if monochromatic and $-1$ otherwise. Consequently, a monochromatic-triangle-free 2-coloring exists only if $x^T A_{H_G} x = -2T$, which is equivalent to

$$\mathrm{MC}(H_G) = \max_{x \in \{\pm 1\}^m} \sum_{\{i,j\}\in E(H_G)} \frac{1 - x_i x_j}{2} = \frac{3}{2}T - \frac{1}{4}\min_{x \in \{\pm 1\}^m} x^T A_{H_G} x \ge 2T.$$

For any dual vector $w \in \mathbb{R}^m$ satisfying $Z := \mathrm{diag}(w) + A_{H_G} \succeq 0$, every $x \in \{-1, +1\}^m$ obeys

$$0 \le x^T Z x = \sum_{i=1}^m w_i + x^T A_{H_G} x \implies \mathrm{MC}(H_G) \le \frac{3}{2}T + \frac{1}{4}\sum_{i=1}^m w_i.$$

If finite-precision blocked Cholesky factorization of $Z$ produces a real lower-triangular factor $\hat{L}$ with strictly positive diagonal pivots ($\hat{L}_{ii} > 0$ for all $i$) and backward error $E := \hat{L}\hat{L}^T - Z$, then $Z + \|E\|_2 I \succeq \hat{L}\hat{L}^T \succ 0$, yielding the perturbation-adjusted rigorous bound

$$\mathrm{MC}(H_G) \le \frac{3}{2}T + \frac{1}{4}\sum_{i=1}^m w_i + \frac{1}{4} m \|E\|_F.$$

---

## 2. Explicit Construction of $G_{765}$

Rather than using $G_{786} = L(785, 53) + 1\text{ apex}$ (`m = 61,290`, `T = 428,881`), $G_{765}$ replaces the single apex with **49 triangle-free apexes** while deleting **69 structured vertices** from $L(785, 53)$:

1. **Base Graph:** $L(785, 53)$ on vertex set $\mathbb{Z}_{785}$, where $\{u, v\}$ is an edge iff $(v - u) \bmod 785$ lies in the subgroup $S = \langle 53 \rangle \le \mathbb{Z}_{785}^\times$ ($|S| = 156$, order $5$ index in $\mathbb{Z}_{785}^\times$).
2. **Optimized 76-Vertex Triangle-Free Apex Template (`SuperS_76`):** Found via simulated annealing on single-apex SDP relaxation strength inside $L(785, 53)$ (strictly triangle-free in $L(785, 53)$):
   ```text
   12, 25, 28, 31, 36, 39, 48, 58, 60, 213, 216, 219, 630, 710, 398, 9, 652, 66, 719, 33,
   51, 422, 562, 61, 419, 565, 538, 724, 639, 42, 530, 521, 160, 548, 201, 679, 395, 585, 736,
   54, 210, 645, 361, 531, 7, 24, 16, 142, 45, 642, 247, 507, 448, 198, 13, 6, 682, 222, 689,
   21, 624, 4, 207, 436, 240, 52, 69, 63, 145, 34, 621, 55, 73, 49, 40, 707
   ```
3. **Affine Multi-Apex Layout & Vertex Deletion (`785 - 69 + 49 = 765`):**
   - Place $k = 49$ independent apexes $a_0, \dots, a_{48}$ using affine stride $s = 297 \pmod{785}$: $N_0(a_j) = (\text{SuperS}_{76} + 297 j) \bmod 785$.
   - Delete $69$ vertices $D_{69} \subset \mathbb{Z}_{785}$: the $65$ vertices of $L(785, 53)$ with lowest apex hit count under $a_0,\dots,a_{48}$, together with `{19, 64, 471, 771}` (preserving high triangle density in $L(785, 53) \setminus D_{69}$, leaving $716$ base vertices and $50{,}776$ base edges).
   - Augment each apex $a_j$ greedily (degrees $72$ to $77$, totaling $3{,}700$ apex edges) while maintaining explicit triangle-freeness in every $N(a_j)$.
4. **Structural $K_4$-Freeness:** $L(785, 53)$ is $K_4$-free, so $L(785, 53) \setminus D_{69}$ is $K_4$-free; the $49$ apexes form an independent set and every neighborhood $N(a_j)$ is verified triangle-free, so no $K_4$ can contain any apex.

Exact lists $D_{69}$ and $N(a_j)$ are stored in `construction_G765.json` and reproduced edge-for-edge in `edges.txt` by `construct_G765.py`.

---

## 3. Verification Results

All checks below were executed on the final frozen certificate (`edges.txt` and `weights.bin`):

| Metric | `baseline_G786` (LRX 2013) | `G_765` (This Discovery) |
| :--- | :--- | :--- |
| Vertices ($n$) | `786` | **`765`** (**-21**) |
| Edges ($m$) | `61,290` | `54,476` |
| Triangles ($T$) | `428,881` | `340,865` |
| Threshold ($2T$) | `857,762` | `681,730` |
| $K_4$ Copies | `0` | `0` |
| Dual Sum $\sum w_i$ (exact $\mathbb{Q}$) | `857,737.747627914534` | `681,722.412701257621` |
| Dual Bound $\frac{3}{2}T + \frac{1}{4}\sum w_i$ | `857,755.936906978604` | `681,728.103175314376` |
| Exact Rational Slack vs. $2T$ | `6.063093021354` | `1.896824685586` |

### Exact Out-of-Core Blocked IEEE-754 `float64` Cholesky Certificate (`prove_folkman.cpp`)

Using Apple Accelerate LAPACK/BLAS3 (`dpotrf_`, `cblas_dsyrk`, `cblas_dgemm`, `cblas_dtrsm`) with left-looking blocked Cholesky ($N = 54{,}476$, block size $B = 2048$, $27 \times 27$ block grid / $378$ lower-triangular tiles / $11.81\text{ GiB}$ out-of-core matrix factorization, runtime `178.51 s`):

- **Cholesky Factorization Status:** `SUCCESS` (all `54,476` diagonal pivots strictly positive)
- **Minimum Diagonal Entry of $L$:** $\min_i L_{ii} = 0.265005208$ (minimum squared pivot $\approx 7.023 \times 10^{-2}$)
- **Trace & Frobenius Consistency:** $\|L\|_F^2 = 681{,}722.412701 = \mathrm{tr}(Z)$
- **Empirical Backward Probes ($\hat{L}\hat{L}^T x - Zx$, 4 vectors including $x = \mathbf{1}$):**
  - Maximum relative norm residual: $9.518 \times 10^{-15}$ ($x = \mathbf{1}$: $4.399 \times 10^{-15}$)
  - Maximum quadratic residual $|x^T(\hat{L}\hat{L}^T - Z)x|$: $8.149 \times 10^{-10}$ ($x = \mathbf{1}$: $4.657 \times 10^{-10}$)
- **Higham Worst-Case Perturbation Bound:** $\|E\|_F \le \gamma_{56524}\|L\|_F^2 = 4.278 \times 10^{-6}$, contributing at most $\frac{1}{4} m \|E\|_F \le 0.058263411$
- **Rigorous Error-Adjusted Upper Bound:**
  $$\mathrm{MC}(H_{G_{765}}) \le 681{,}728.161438726 < 681{,}730 = 2T \qquad (\text{STRICT GAP} = 1.838561).$$

---

## 4. Artifact Inventory & Reproduction Commands

Located in `folkman_record/`:
- `edges.txt`: Explicit edge list of $G_{765}$ (`765` vertices, `54,476` edges).
- `weights.bin`: Certified IEEE-754 `float64` dual weights $w \in \mathbb{R}^{54476}$.
- `construction_G765.json` & `construct_G765.py`: Deterministic algebraic specification and verification script reproducing `edges.txt` from $L(785, 53)$, $D_{69}$, `SuperS_76`, and 49 triangle-free apex neighborhoods.
- `verify_folkman.py`: Standalone Python verifier checking $K_4 = 0$, $T = 340{,}865$, $|E(H_G)| = 3T$, and exact $\mathbb{Q}$ dyadic-rational dual sum (`fractions.Fraction.from_float`).
- `prove_folkman.cpp`: Standalone out-of-core blocked `float64` Cholesky prover using LAPACK/BLAS3.
- `baseline_G786/`: Side-by-side baseline `G_786` (`edges.txt`, `weights.bin`).

To independently verify everything from scratch:

```bash
python3 construct_G765.py
python3 verify_folkman.py --run-cholesky
```
