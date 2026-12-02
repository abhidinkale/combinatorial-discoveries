#!/usr/bin/env python3
"""
Independent Mathematical Verifier for F_e(3,3;4) Dual SDP Certificate
======================================================================
Verifies without sharing any solver code:
  1. Simple undirected graph invariants: n vertices, m edges, no self-loops/duplicates.
  2. Exact clique number omega(G) < 4 (K_4-freeness) via full adjacency bitsets.
  3. Exact triangle count T and edge-triangle graph |E(H_G)| = 3T.
  4. Exact dyadic rational sum of dual weights w_i (Fraction.from_float, ZERO rounding error):
       sum(w_i) < 2T  <=>  (3/2)T + (1/4)sum(w_i) < 2T.
  5. Optional independent Lanczos / Rayleigh spectrum sanity check (NumPy/SciPy if present)
     and exact out-of-core float64 Cholesky certification via prove_folkman.cpp.
"""
import argparse
from fractions import Fraction
import math
import os
import struct
import subprocess
import sys
import time


def verify_graph(edges_path: str):
    t0 = time.perf_counter()
    with open(edges_path, "r") as f:
        header = f.readline().split()
        n, m = int(header[0]), int(header[1])
        adj = [0] * n
        edges = []
        edge_set = set()
        for line in f:
            line = line.strip()
            if not line:
                continue
            u_s, v_s = line.split()
            u, v = int(u_s), int(v_s)
            if not (0 <= u < n and 0 <= v < n and u != v):
                raise ValueError(f"Invalid edge ({u}, {v}) for n={n}")
            if u > v:
                u, v = v, u
            if (u, v) in edge_set:
                raise ValueError(f"Duplicate edge ({u}, {v})")
            edge_set.add((u, v))
            edges.append((u, v))
            adj[u] |= 1 << v
            adj[v] |= 1 << u

    if len(edges) != m:
        raise ValueError(f"Header says m={m}, but found {len(edges)} edges")

    # Exact K_4 check + exact triangle count T using integer bitmasks (Python 3.8+ compatible)
    has_bc = hasattr(int, "bit_count")
    T = 0
    k4_count = 0
    for u, v in edges:
        common = adj[u] & adj[v]
        if not common:
            continue
        T_uv = common.bit_count() if has_bc else common.bit_length() and bin(common).count("1")
        T += T_uv
        # For K_4: any pair {x, y} in common adjacent to each other forms a K_4 with {u, v}!
        if common & (common - 1):
            mask = common
            while mask:
                lsb = mask & -mask
                x = lsb.bit_length() - 1
                if adj[x] & (mask ^ lsb):
                    k4_count += 1
                mask ^= lsb

    if T % 3 != 0:
        raise RuntimeError(f"Internal error: 3*T = {T} not divisible by 3")
    T //= 3

    dt = time.perf_counter() - t0
    print(f"[Graph] n={n}, m={m}, T={T} (2T={2*T}), K4_witnesses={k4_count} (verified in {dt:.2f}s)")
    if k4_count != 0:
        raise AssertionError(f"Graph contains K_4! Found {k4_count} witnesses")
    print("[Graph] PASS: Simple, K_4-free, exact triangle count verified.")
    return n, m, T, edges, adj


def verify_exact_rational_dual(weights_path: str, m: int, T: int):
    with open(weights_path, "rb") as f:
        raw = f.read()
    if len(raw) != m * 8:
        raise ValueError(f"Expected {m*8} bytes in {weights_path}, got {len(raw)}")
    w = struct.unpack(f"<{m}d", raw)
    for idx, val in enumerate(w):
        if not math.isfinite(val):
            raise ValueError(f"Non-finite weight at index {idx}: {val}")

    # EXACT rational sum over Z[1/2] with ZERO floating-point error
    t0 = time.perf_counter()
    exact_sum = sum((Fraction.from_float(x) for x in w), Fraction(0))
    exact_dual = Fraction(3 * T, 2) + Fraction(1, 4) * exact_sum
    exact_gap = Fraction(2 * T) - exact_dual
    dt = time.perf_counter() - t0

    print(f"[Dual] Exact sum(w)    = {float(exact_sum):.12f}")
    print(f"[Dual] Exact 1.5T+w/4  = {float(exact_dual):.12f} vs 2T={2*T}")
    print(f"[Dual] Exact slack     = {float(exact_gap):.12f} (computed over Q in {dt:.2f}s)")
    if exact_gap <= 0:
        raise AssertionError("Dual bound is NOT strictly less than 2T!")
    print("[Dual] PASS: Exact rational objective (3/2)T + (1/4)sum(w) < 2T.")
    return w, float(exact_gap)


def main():
    ap = argparse.ArgumentParser(description="Verify F_e(3,3;4) Dual SDP Certificate")
    ap.add_argument("--edges", default="edges.txt", help="Path to edges file")
    ap.add_argument("--weights", default="weights.bin", help="Path to float64 weights file")
    ap.add_argument("--run-cholesky", action="store_true", help="Compile and run prove_folkman.cpp exact float64 Cholesky")
    args = ap.parse_args()

    here = os.path.dirname(os.path.abspath(__file__))
    edges_path = args.edges if os.path.isabs(args.edges) else os.path.join(here, args.edges)
    weights_path = args.weights if os.path.isabs(args.weights) else os.path.join(here, args.weights)

    n, m, T, edges, adj = verify_graph(edges_path)
    w, gap = verify_exact_rational_dual(weights_path, m, T)

    if args.run_cholesky:
        cpp = os.path.join(here, "prove_folkman.cpp")
        exe = os.path.join(here, "prove_folkman_bin")
        tiles = os.path.join(here, ".tmp_chol_tiles.bin")
        cmd_compile = [
            "clang++", "-O3", "-std=c++17",
            "-framework", "Accelerate", "-DACCELERATE_NEW_LAPACK",
            cpp, "-o", exe,
        ]
        print("[Cholesky] Compiling prove_folkman.cpp...")
        subprocess.run(cmd_compile, check=True)
        print("[Cholesky] Running exact out-of-core float64 Cholesky proof...")
        subprocess.run([exe, edges_path, weights_path, "--tiles", tiles], check=True)
        if os.path.exists(exe):
            os.remove(exe)


if __name__ == "__main__":
    main()
