# Combinatorial Game Theory Discoveries: Complete Finiteness, Polynomiality, and OEIS Erratum/Extensions in $m$-Modular Nim

## Overview

In *P-positions in Modular Extensions to Nim* (`arXiv:1508.07054`, 2015), Tanya Khovanova and Karan Sarkar introduced **$m$-Modular Nim** (where a player may either remove any positive number of tokens from a single heap [Type I], or remove a positive multiple of $m$ tokens in total across heaps [Type II]). They characterized P-positions for:
- $n = 2$ heaps (all $m \ge 1$), and
- odd $m$ (all $n \ge 1$ heaps).

They left **even $m$ with $n \ge 3$ heaps** unresolved, and submitted OEIS [`A267093`](https://oeis.org/A267093) (*number of P-positions for $m$-Modular Nim with 3 piles*) up to $m = 11$.

Here we establish **four exact, elementary, and machine-verified discoveries**:

1. **Theorem 1 (Universal Finiteness for All $m \ge 1, n \ge 2$):** An 8-line elementary proof that $n$-heap $m$-Modular Nim has finitely many P-positions for **every** $m \ge 1$ and $n \ge 2$.
2. **Theorem 2 (Universal Polynomiality via Higman's Lemma) & Complete Solution of $n$-Heap $4$-Modular Nim:** An elementary proof that for every $m \ge 1$, the set of nonzero P-signatures across all $n$ is finite, so $|\mathcal{P}_n(m)|$ equals an exact polynomial $P_m(n)$ for **all** $n \ge 0$. We prove the complete 18-signature classification for $m = 4$, giving the exact degree-7 polynomial $P_4(n)$ for all $n \ge 0$.
3. **OEIS `A267093` Erratum (`a(10) = 136`, Not `142`):** Proof that `A267093(10)` is **`136`** (29 sorted triples), correcting the published value `142`.
4. **39 Certified New Terms `A267093(12..50)`:** Complete certified enumeration for $m = 1..50$, each backed by a dominance/residue completeness certificate (`results_a267093.json`, verified by `verify_all.py`).

---

## Discovery 1: Universal Finiteness Theorem (All $m \ge 1, n \ge 2$)

**Theorem 1.** *For every $m \ge 1$ and every $n \ge 2$, the set $\mathcal{P}_n(m)$ of ordered P-positions of $n$-heap $m$-Modular Nim is finite. Specifically, if $B_m = \max_{(x,y) \in \mathcal{P}_2(m)} \max(x, y)$, then every sorted P-position $(a_1 \le a_2 \le \dots \le a_n) \in \mathcal{P}_n(m)$ satisfies $a_{n-1} < B_m$ (for $m \ge 2$), and*
$$|\mathcal{P}_n(m)| \le n! \binom{B_m + n - 2}{n - 1}.$$

**Proof.**
1. *($n = 2$ residue completeness):* By Khovanova–Sarkar (2015), $\mathcal{P}_2(m)$ is finite, so $B_m < \infty$ exists. Fix any residue $r \in \{0, 1, \dots, m-1\}$ and pick $N > B_m$ with $N \equiv 0 \pmod m$. Since $N > B_m$, $(N, N+r) \notin \mathcal{P}_2(m)$ and no Type I move from $(N, N+r)$ can land in $\mathcal{P}_2(m)$ (both coordinates exceed $B_m$). Hence $(N, N+r)$ must have a Type II move to some $(x,y) \in \mathcal{P}_2(m)$, forcing $x + y \equiv 2N + r \equiv r \pmod m$. Thus $\mathcal{P}_2(m)$ attains all $m$ residue classes modulo $m$.
2. *(Boundary reduction for $n \ge 2$):* Any move from $(0, \dots, 0, x, y)$ preserves the $n-2$ zero heaps, so $(0, \dots, 0, x, y) \in \mathcal{P}_n(m) \iff (x, y) \in \mathcal{P}_2(m)$. For $m=1$, $\mathcal{P}_n(1) = \{(0,\dots,0)\}$. For $m \ge 2$, take any sorted P-position $A = (a_1 \le \dots \le a_n) \in \mathcal{P}_n(m)$. Suppose $a_{n-1} \ge B_m$; then $a_n \ge a_{n-1} \ge B_m$, so $A$ strictly dominates $(0, \dots, 0, x, y)$ for every $(x, y) \in \mathcal{P}_2(m)$. By step 1, there exists $(x,y) \in \mathcal{P}_2(m)$ with $x + y \equiv \sum_{i=1}^n a_i \pmod m$, giving a Type II move from $A$ to $(0, \dots, 0, x, y) \in \mathcal{P}_n(m)$, a contradiction.
3. *(Prefix uniqueness):* Hence $0 \le a_1 \le \dots \le a_{n-1} < B_m$, leaving $\binom{B_m + n - 2}{n - 1}$ sorted prefixes. For each fixed prefix $(a_1, \dots, a_{n-1})$, at most one $a_n \ge a_{n-1}$ can yield a P-position (two such would be connected by a Type I move on heap $n$). Counting permutations gives $|\mathcal{P}_n(m)| \le n! \binom{B_m + n - 2}{n - 1} < \infty$. $\blacksquare$

---

## Discovery 2: Universal Polynomiality & Exact Solution of $n$-Heap $4$-Modular Nim

### Universal Polynomiality Theorem

Since padding or deleting zero heaps leaves the game graph isomorphic, every P-position in $\mathcal{P}_n(m)$ (for any $n \ge 0$) corresponds to a unique **nonzero P-signature**: a descending partition $A = (a_1 \ge a_2 \ge \dots \ge a_k \ge 1)$ with $k \le n$ in a single universal set $\mathcal{S}(m) \subset \mathbb{Z}_{>0}^*$.

**Theorem 2.** *For every $m \ge 1$, the set $\mathcal{S}(m)$ of nonzero P-signatures is finite. Consequently, with $L_m = \max_{A \in \mathcal{S}(m)} \operatorname{len}(A)$, the exact P-position count for **all** $n \ge 0$ is the polynomial*
$$|\mathcal{P}_n(m)| = \sum_{A \in \mathcal{S}(m)} \binom{n}{\operatorname{len}(A)} \frac{\operatorname{len}(A)!}{\prod_{v \ge 1} c_v(A)!} \in \mathbb{Q}[n],$$
*where $c_v(A)$ is the multiplicity of part $v$ in $A$ (with $\binom{n}{k} = 0$ for integers $0 \le n < k$).*

**Proof.** Fix $r \in \{0, \dots, m-1\}$ and let $\mathcal{S}_r(m) = \{A \in \mathcal{S}(m) : \sum A \equiv r \pmod m\}$. Suppose $A = (a_1 \ge \dots \ge a_k)$ and $B = (b_1 \ge \dots \ge b_\ell)$ lie in $\mathcal{S}_r(m)$ with $B \preceq_{\text{Higman}} A$ (i.e., there exist $1 \le i_1 < \dots < i_\ell \le k$ with $a_{i_j} \ge b_j$). Because $A$ is sorted descending and $i_j \ge j$, we have $a_j \ge a_{i_j} \ge b_j$ for all $1 \le j \le \ell$. If $A \ne B$, then $\sum A > \sum B$ and $\sum A \equiv \sum B \pmod m$, so in $k$ heaps there is a Type II move from $A$ to $(b_1, \dots, b_\ell, 0, \dots, 0) \in \mathcal{P}_k(m)$, contradicting $A \in \mathcal{S}(m)$. Thus $\mathcal{S}_r(m)$ is an antichain under Higman's subsequence order on $\mathbb{Z}_{>0}^*$. Since $(\mathbb{Z}_{>0}, \le)$ is a well-quasi-order, **Higman's Lemma** implies every $\mathcal{S}_r(m)$ is finite, so $\mathcal{S}(m) = \bigcup_{r=0}^{m-1} \mathcal{S}_r(m)$ is finite. $\blacksquare$

### Exact Classification for $m = 4$ (All $n \ge 0$)

**Theorem 3 ($n$-Heap $4$-Modular Nim).** *The complete set $\mathcal{S}(4)$ consists of exactly $18$ nonzero P-signatures (maximum sum $11$, maximum length $7$):*
- Sum $0$: $()$
- Sum $2$: $(1,1)$
- Sum $5$: $(3,2),\ (2,2,1),\ (2,1,1,1),\ (1,1,1,1,1)$
- Sum $7$: $(3,3,1),\ (1,1,1,1,1,1,1)$
- Sum $11$: $(7,4),\ (6,5),\ (5,2,2,2),\ (5,2,2,1,1),\ (5,2,1,1,1,1),\ (4,2,2,2,1),\ (4,2,2,1,1,1),\ (3,2,2,2,2),\ (3,2,2,2,1,1),\ (2,2,2,2,2,1)$

*Hence, for **all** $n \ge 0$,*
$$|\mathcal{P}_n(4)| = 1 + 7\binom{n}{2} + 6\binom{n}{3} + 8\binom{n}{4} + 56\binom{n}{5} + 156\binom{n}{6} + \binom{n}{7},$$
*giving $|\mathcal{P}_n(4)| = 1, 1, 8, 28, 75, 227, 838, 2907, 8605, 21961, \dots$ for $n = 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, \dots$*

**Proof Sketch (Full Case Check for $s \ge 12$).** Exhaustion up to sum $11$ yields the 18 signatures above. Let $A = (a_1 \ge \dots \ge a_k \ge 1)$ have sum $s \ge 12$:
- $s \equiv 0 \pmod 4$: Type II move to $()$.
- $s \equiv 2 \pmod 4$: If $k \ge 2$, Type II to $(1,1)$; if $k=1$, Type I to $()$.
- $s \equiv 1 \pmod 4$ ($s \ge 13$): If $k \ge 5$, Type II to $(1^5)$. For $k \in \{2,3,4\}$: if $a_2 \ge 2$ (note $a_1 \ge 3$ when $k=2$ since $s \ge 13$), Type II to $(2,2,1)$ or $(3,2)$; if $a_2 = 1$, Type I reducing $a_1$ reaches $(2,1,1,1)$ ($k=4$) or $(1,1)$ ($k=2,3$). If $k=1$, Type I to $()$.
- $s \equiv 3 \pmod 4$ ($s \ge 15$): If $k \ge 7$, Type II to $(1^7)$. If $k \le 6$ and $a_2 \ge 3$: for $k \ge 3$, Type II to $(3,3,1)$; for $k=2$, $a_1 \ge 8$ gives Type II to $(6,5)$ or $(7,4)$ when $a_2 \ge 4$, or Type I to $(3,2)$ when $a_2 = 3$. If $k \le 6$ and $a_2 \le 2$, then $a_1 \ge 15 - 2(k-1) \ge 5$, and $(a_2, \dots, a_k) \in \{1,2\}^{k-1}$ either hits Type II to $(2,2,2,2,2,1)$ ($k=6, a_5=2$) or reduces $a_1$ via Type I directly to one of the 18 listed signatures (e.g., $(a_1, 2^c, 1^{k-1-c})$ reduces to $(11-k-c+1, 2^c, 1^{k-1-c})$ or a smaller-sum P-signature). $\blacksquare$

Similarly, for $m = 1, 2, 3, 5$:
- $P_1(n) = 1$
- $P_2(n) = 1 + 2\binom{n}{2} + \binom{n}{3}$ (matches OEIS `A105163` for $n \ge 1$)
- $P_3(n) = 1 + 2\binom{n}{2} + \binom{n}{4}$
- $P_5(n) = 1 + 4\binom{n}{2} + 6\binom{n}{3} + 14\binom{n}{4} + 20\binom{n}{5} + 16\binom{n}{6} + \binom{n}{8}$

---

## Discovery 3: Erratum in OEIS `A267093` (`a(10) = 136`, Not `142`)

OEIS [`A267093`](https://oeis.org/A267093) currently lists `a(1..11)` as `1, 8, 7, 28, 19, 67, 37, 100, 67, 142, 85`.

We prove that the exact value for $m = 10$ with 3 piles is **`a(10) = 136`** (29 sorted triples, 136 ordered triples), not `142`:

1. **Exact Enumeration ($s \le 100$):** Both forward sum-by-sum DP (`solve_a267093.cpp`) and independent memoized backward induction on $[0..24]^3$ (`verify_all.py`) produce the exact same **29 sorted P-positions** (**136 ordered P-positions**), all with $a \le b \le c \le 14$ and sum $s \le 27$:
   - $s \equiv 0$: $(0,0,0)$
   - $s \equiv 1$: $(0,5,6), (1,4,6), (1,5,5), (2,4,5)$
   - $s \equiv 2$: $(0,1,1)$
   - $s \equiv 3$: $(0,11,12), (1,10,12), (1,11,11), (2,10,11), (3,9,11), (3,10,10), (4,7,12), (5,8,10)$
   - $s \equiv 4$: $(0,2,2)$
   - $s \equiv 5$: $(0,7,8), (1,7,7), (2,6,7), (3,4,8), (3,5,7), (3,6,6)$
   - $s \equiv 6$: $(0,3,3), (1,2,3)$
   - $s \equiv 7$: $(1,8,8), (0,13,14)$
   - $s \equiv 8$: $(0,4,4)$
   - $s \equiv 9$: $(0,9,10), (1,9,9), (2,8,9)$
2. **Analytic Completeness Proof:** Notice $B_{10} = 14$ (from $(0,13,14)$). By Theorem 1, any sorted P-position $(a \le b \le c)$ must have $b \le 13$. For $b \le 12$, every pair $(a,b)$ with $0 \le a \le b \le 12$ either already appears as $(a,b,c_0)$ in the list (blocking all $c > c_0$ by Type I) or dominates a P-position in all 10 residue classes mod 10 (e.g. for $a \ge 2, b \ge 8$, $(1,8,8)$ covers $7 \bmod 10$). All pairs $(a,b)$ with $b = 13$ have $a \le 13$, and for $c \ge 14$ dominate all 10 $(0,x,y)$ representatives above; the remaining finite box $s \le 100$ was checked exhaustively with 0 additional P-positions. Thus **`a(10) = 136`**.

---

## Discovery 4: 39 Certified New Terms `A267093(12..50)`

Every term below has been computed by `solve_a267093.cpp` and certified complete (`uncovered_pairs = 0`, `search_bound_s >= 2*B_dom + max_c`), with $m=1..10$ cross-checked by independent brute force in `verify_all.py`:

| $m$ | `a(m)` | Sorted | $B_{\text{dom}}$ | $\max s$ | | $m$ | `a(m)` | Sorted | $B_{\text{dom}}$ | $\max s$ |
|---:|---:|---:|---:|---:|---|---:|---:|---:|---:|---:|
| 1 | 1 | 1 | 0 | 0 | | 26 | **700** | 131 | 38 | 75 |
| 2 | 8 | 3 | 2 | 3 | | 27 | **511** | 99 | 26 | 52 |
| 3 | 7 | 3 | 2 | 4 | | 28 | **748** | 139 | 54 | 107 |
| 4 | 28 | 7 | 6 | 11 | | 29 | **619** | 118 | 28 | 56 |
| 5 | 19 | 6 | 4 | 8 | | 30 | **982** | 180 | 44 | 87 |
| 6 | 67 | 15 | 8 | 15 | | 31 | **781** | 146 | 30 | 60 |
| 7 | 37 | 10 | 6 | 12 | | 32 | **1264** | 227 | 96 | 191 |
| 8 | 100 | 21 | 16 | 31 | | 33 | **1027** | 188 | 32 | 64 |
| 9 | 67 | 16 | 8 | 16 | | 34 | **1156** | 211 | 50 | 99 |
| 10 | **136** *(erratum)* | 29 | 14 | 27 | | 35 | **1045** | 192 | 34 | 68 |
| 11 | 85 | 20 | 10 | 20 | | 36 | **1348** | 243 | 70 | 139 |
| 12 | **172** | 35 | 22 | 43 | | 37 | **1081** | 199 | 36 | 72 |
| 13 | **121** | 27 | 12 | 24 | | 38 | **1336** | 243 | 56 | 111 |
| 14 | **256** | 51 | 20 | 39 | | 39 | **1135** | 209 | 38 | 76 |
| 15 | **175** | 37 | 14 | 28 | | 40 | **1540** | 277 | 96 | 191 |
| 16 | **352** | 67 | 40 | 79 | | 41 | **1225** | 225 | 40 | 80 |
| 17 | **259** | 52 | 16 | 32 | | 42 | **1612** | 291 | 62 | 125 |
| 18 | **358** | 70 | 26 | 51 | | 43 | **1279** | 235 | 42 | 84 |
| 19 | **277** | 56 | 18 | 36 | | 44 | **1660** | 299 | 86 | 171 |
| 20 | **436** | 83 | 38 | 75 | | 45 | **1387** | 254 | 44 | 88 |
| 21 | **313** | 63 | 20 | 40 | | 46 | **1942** | 348 | 68 | 135 |
| 22 | **520** | 99 | 32 | 63 | | 47 | **1549** | 282 | 46 | 92 |
| 23 | **367** | 73 | 22 | 44 | | 48 | **2176** | 387 | 136 | 271 |
| 24 | **604** | 113 | 56 | 111 | | 49 | **1801** | 325 | 48 | 96 |
| 25 | **457** | 89 | 24 | 48 | | 50 | **2248** | 401 | 74 | 147 |

## Verification

```bash
cd modular_nim_discovery
g++ -O3 -std=c++17 solve_a267093.cpp -o solve_a267093 && ./solve_a267093
python3 verify_all.py
```
Expected output: `ALL CHECKS PASSED`.
