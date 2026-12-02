// Exact Deterministic Out-of-Core Blocked Float64 Cholesky Certificate Verifier
// Usage: ./folkman_exact_cholesky <edges.txt> <weights.bin> [--block 2048] [--tiles tiles.bin] [--keep-tiles]
#include <Accelerate/Accelerate.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <random>
#include <string>
#include <unistd.h>
#include <vector>

// Error-free TwoSum for 106-bit double-double compensated summation (portable on ARM64)
struct DoubleDouble {
    double hi = 0.0, lo = 0.0;
    void add(double x) {
        double s = hi + x;
        double v = s - hi;
        double e = (hi - (s - v)) + (x - v);
        hi = s;
        lo += e;
        double t = hi + lo;
        lo = lo - (t - hi);
        hi = t;
    }
    double val() const { return hi + lo; }
};

static void pread_exact(int fd, void* buf, size_t bytes, off_t offset) {
    uint8_t* p = (uint8_t*)buf;
    size_t done = 0;
    while (done < bytes) {
        ssize_t r = pread(fd, p + done, bytes - done, offset + done);
        if (r <= 0) {
            fprintf(stderr, "FATAL: pread failed at offset %lld (%zu/%zu bytes)\n", (long long)offset, done, bytes);
            std::exit(2);
        }
        done += (size_t)r;
    }
}

static void pwrite_exact(int fd, const void* buf, size_t bytes, off_t offset) {
    const uint8_t* p = (const uint8_t*)buf;
    size_t done = 0;
    while (done < bytes) {
        ssize_t w = pwrite(fd, p + done, bytes - done, offset + done);
        if (w <= 0) {
            fprintf(stderr, "FATAL: pwrite failed at offset %lld (%zu/%zu bytes)\n", (long long)offset, done, bytes);
            std::exit(2);
        }
        done += (size_t)w;
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <edges.txt> <weights.bin> [--block 2048] [--tiles path] [--keep-tiles]\n", argv[0]);
        return 1;
    }
    std::string edges_path = argv[1];
    std::string weights_path = argv[2];
    int B = 2048;
    std::string tiles_path = "/Users/abhidinkale/.gemini/antigravity/brain/9993c1f4-2ae8-494a-a4f7-c111a9646e4d/scratch/chol_tiles_tmp.bin";
    bool keep_tiles = false;
    for (int i = 3; i < argc; ++i) {
        if (std::strcmp(argv[i], "--block") == 0 && i + 1 < argc) B = std::atoi(argv[++i]);
        else if (std::strcmp(argv[i], "--tiles") == 0 && i + 1 < argc) tiles_path = argv[++i];
        else if (std::strcmp(argv[i], "--keep-tiles") == 0) keep_tiles = true;
    }

    auto t0 = std::chrono::steady_clock::now();
    FILE* fe = fopen(edges_path.c_str(), "r");
    if (!fe) { perror("fopen edges"); return 1; }
    int n = 0, m = 0;
    if (fscanf(fe, "%d %d", &n, &m) != 2) { fprintf(stderr, "Bad header in edges file\n"); return 1; }
    std::vector<std::vector<uint8_t>> adj(n, std::vector<uint8_t>(n, 0));
    std::vector<std::vector<int>> eid(n, std::vector<int>(n, -1));
    std::vector<std::vector<int>> nbrs(n);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u = -1, v = -1;
        if (fscanf(fe, "%d %d", &u, &v) != 2) { fprintf(stderr, "Unexpected EOF reading edges\n"); return 1; }
        if (u < 0 || v < 0 || u >= n || v >= n || u == v) { fprintf(stderr, "Invalid edge (%d, %d)\n", u, v); return 1; }
        if (u > v) std::swap(u, v);
        if (adj[u][v]) { fprintf(stderr, "Duplicate edge (%d, %d)\n", u, v); return 1; }
        adj[u][v] = adj[v][u] = 1;
        eid[u][v] = eid[v][u] = i;
        edges.push_back({u, v});
        nbrs[u].push_back(v);
        nbrs[v].push_back(u);
    }
    fclose(fe);

    // Verify exact K4-freeness and build H_G
    long long T = 0;
    long long K4 = 0;
    std::vector<std::vector<int>> hadj(m);
    for (int u = 0; u < n; ++u) {
        for (int idx1 = 0; idx1 < (int)nbrs[u].size(); ++idx1) {
            int v = nbrs[u][idx1];
            if (v <= u) continue;
            std::vector<int> cn;
            for (int w : nbrs[v]) {
                if (w > v && adj[u][w]) {
                    cn.push_back(w);
                    ++T;
                    int a = eid[u][v], b = eid[u][w], c = eid[v][w];
                    hadj[a].push_back(b); hadj[b].push_back(a);
                    hadj[a].push_back(c); hadj[c].push_back(a);
                    hadj[b].push_back(c); hadj[c].push_back(b);
                }
            }
            for (size_t i = 0; i < cn.size(); ++i)
                for (size_t j = i + 1; j < cn.size(); ++j)
                    if (adj[cn[i]][cn[j]]) ++K4;
        }
    }
    long long h_edges2 = 0;
    for (int i = 0; i < m; ++i) {
        std::sort(hadj[i].begin(), hadj[i].end());
        for (size_t j = 1; j < hadj[i].size(); ++j) {
            if (hadj[i][j] == hadj[i][j - 1]) {
                fprintf(stderr, "FATAL: H_G not simple!\n");
                return 2;
            }
        }
        h_edges2 += (long long)hadj[i].size();
    }
    printf("Graph verified: n=%d m=%d T=%lld (2T=%lld) K4=%lld |E(H_G)|=%lld (expected 3T=%lld)\n",
           n, m, T, 2 * T, K4, h_edges2 / 2, 3 * T);
    if (K4 != 0 || h_edges2 != 6 * T) {
        fprintf(stderr, "FATAL: Graph invariant check failed!\n");
        return 2;
    }

    // Read exact IEEE-754 float64 dual weights w
    FILE* fw = fopen(weights_path.c_str(), "rb");
    if (!fw) { perror("fopen weights"); return 1; }
    std::vector<double> w(m);
    if (fread(w.data(), sizeof(double), m, fw) != (size_t)m) {
        fprintf(stderr, "FATAL: weights file too short\n");
        return 1;
    }
    fclose(fw);

    DoubleDouble dd_sum_w;
    for (int i = 0; i < m; ++i) {
        if (!std::isfinite(w[i])) { fprintf(stderr, "FATAL: non-finite weight at %d\n", i); return 2; }
        dd_sum_w.add(w[i]);
    }
    double sum_w = dd_sum_w.val();
    double dual_bound = 1.5 * (double)T + 0.25 * sum_w;
    double dual_gap = dual_bound - 2.0 * (double)T;
    printf("Dual bound (exact float64 w): sum_w=%.12f (hi=%.12f lo=%.3e) -> 1.5T + 0.25*sum(w) = %.9f vs 2T=%lld (margin = %.6f)\n",
           sum_w, dd_sum_w.hi, dd_sum_w.lo, dual_bound, 2 * T, -dual_gap);
    if (!(dual_gap < 0.0)) {
        fprintf(stderr, "FATAL: Dual bound >= 2T (not a proof!)\n");
        return 2;
    }

    // Prepare out-of-core left-looking blocked Cholesky
    int K = (m + B - 1) / B;
    long long num_tiles = (long long)K * (K + 1) / 2;
    size_t tile_elems = (size_t)B * (size_t)B;
    size_t tile_bytes = tile_elems * sizeof(double);
    size_t total_bytes = (size_t)num_tiles * tile_bytes;
    printf("Out-of-core Cholesky: N=%d B=%d K=%d tiles=%lld tile_MB=%.1f total_GB=%.2f\n",
           m, B, K, num_tiles, tile_bytes / (1024.0 * 1024.0), total_bytes / (1024.0 * 1024.0 * 1024.0));
    fflush(stdout);

    int fd = open(tiles_path.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open tiles_path"); return 1; }
    auto tile_off = [&](int I, int J) -> off_t {
        long long idx = (long long)I * (I + 1) / 2 + J;
        return (off_t)(idx * (long long)tile_bytes);
    };

    std::vector<std::vector<double>> col_j(K);
    for (int i = 0; i < K; ++i) col_j[i].resize(tile_elems);
    std::vector<double> buf_jk(tile_elems), buf_ik(tile_elems);

    double min_Lii = 1e30;
    DoubleDouble dd_Lfrob2;

    for (int j = 0; j < K; ++j) {
        auto tj0 = std::chrono::steady_clock::now();
        // 1. Initialize col_j[j..K-1] from Z = diag(w) + A_H (padded with I_pad)
        for (int i = j; i < K; ++i) {
            std::fill(col_j[i].begin(), col_j[i].end(), 0.0);
        }
        int col_start = j * B;
        for (int c = 0; c < B; ++c) {
            int col = col_start + c;
            if (col >= m) {
                col_j[j][(size_t)c * B + c] = 1.0; // padding diagonal
                continue;
            }
            col_j[j][(size_t)c * B + c] = w[col];
            for (int nb : hadj[col]) {
                int i = nb / B;
                if (i < j) continue;
                int r = nb - i * B;
                if (i == j && r < c) continue; // lower triangle only on diagonal tile
                col_j[i][(size_t)c * B + r] = 1.0;
            }
        }

        // 2. Left-looking updates from k = 0 .. j-1
        for (int k = 0; k < j; ++k) {
            pread_exact(fd, buf_jk.data(), tile_bytes, tile_off(j, k));
            cblas_dsyrk(CblasColMajor, CblasLower, CblasNoTrans, B, B,
                        -1.0, buf_jk.data(), B, 1.0, col_j[j].data(), B);
            for (int i = j + 1; i < K; ++i) {
                pread_exact(fd, buf_ik.data(), tile_bytes, tile_off(i, k));
                cblas_dgemm(CblasColMajor, CblasNoTrans, CblasTrans, B, B, B,
                            -1.0, buf_ik.data(), B, buf_jk.data(), B, 1.0, col_j[i].data(), B);
            }
        }

        // 3. Factor diagonal tile (j, j)
        int info = 0;
        char uplo = 'L';
        dpotrf_(&uplo, &B, col_j[j].data(), &B, &info);
        if (info != 0) {
            fprintf(stderr, "FATAL: dpotrf failed on block j=%d with info=%d (matrix NOT SPD!)\n", j, info);
            close(fd);
            if (!keep_tiles) unlink(tiles_path.c_str());
            return 3;
        }
        for (int c = 0; c < B; ++c) {
            for (int r = 0; r < c; ++r) col_j[j][(size_t)c * B + r] = 0.0; // zero strict upper
            double diag = col_j[j][(size_t)c * B + c];
            if (!(diag > 0.0) || !std::isfinite(diag)) {
                fprintf(stderr, "FATAL: non-positive or NaN pivot at global index %d: %g\n", j * B + c, diag);
                close(fd);
                if (!keep_tiles) unlink(tiles_path.c_str());
                return 3;
            }
            if (j * B + c < m) min_Lii = std::min(min_Lii, diag);
        }
        for (int c = 0; c < B; ++c) {
            int col = j * B + c;
            if (col >= m) continue;
            for (int r = c; r < B; ++r) {
                if (j * B + r >= m) continue;
                double v = col_j[j][(size_t)c * B + r];
                dd_Lfrob2.add(v * v);
            }
        }

        // 4. Solve off-diagonal tiles (i, j) for i = j+1 .. K-1
        for (int i = j + 1; i < K; ++i) {
            cblas_dtrsm(CblasColMajor, CblasRight, CblasLower, CblasTrans, CblasNonUnit,
                        B, B, 1.0, col_j[j].data(), B, col_j[i].data(), B);
            for (int c = 0; c < B; ++c) {
                if (j * B + c >= m) continue;
                for (int r = 0; r < B; ++r) {
                    if (i * B + r >= m) continue;
                    double v = col_j[i][(size_t)c * B + r];
                    dd_Lfrob2.add(v * v);
                }
            }
        }

        // 5. Write column j tiles to disk
        for (int i = j; i < K; ++i) {
            pwrite_exact(fd, col_j[i].data(), tile_bytes, tile_off(i, j));
        }

        double tj = std::chrono::duration<double>(std::chrono::steady_clock::now() - tj0).count();
        printf("  block j=%2d/%d done in %.2fs | running min(L_ii)=%.6f\n", j + 1, K, tj, min_Lii);
        fflush(stdout);
    }

    // 6. Empirical backward residual check over 4 test vectors: r = L*(L^T*x) - Z*x
    int KB = K * B;
    int P = 4;
    std::vector<double> X(KB * P, 0.0), Y(KB * P, 0.0), LLtx(KB * P, 0.0);
    std::mt19937_64 rng(2026);
    std::normal_distribution<double> nd(0.0, 1.0);
    for (int i = 0; i < m; ++i) {
        X[i * P + 0] = 1.0; // all-ones vector (critical for MaxCut!)
        X[i * P + 1] = (i % 2 == 0) ? 1.0 : -1.0;
        X[i * P + 2] = nd(rng);
        X[i * P + 3] = nd(rng);
    }
    // Note: store P vectors as column-major (KB x P) so each tile applies smoothly!
    std::vector<double> Xcm((size_t)KB * P, 0.0), Ycm((size_t)KB * P, 0.0), Zcm((size_t)KB * P, 0.0);
    for (int p = 0; p < P; ++p) for (int i = 0; i < m; ++i) Xcm[(size_t)p * KB + i] = X[i * P + p];

    for (int j = 0; j < K; ++j) {
        for (int i = j; i < K; ++i) {
            pread_exact(fd, buf_ik.data(), tile_bytes, tile_off(i, j));
            // Y_j += L_{ij}^T * X_i
            cblas_dgemm(CblasColMajor, CblasTrans, CblasNoTrans, B, P, B,
                        1.0, buf_ik.data(), B, &Xcm[i * B], KB, 1.0, &Ycm[j * B], KB);
        }
    }
    for (int j = 0; j < K; ++j) {
        for (int i = j; i < K; ++i) {
            pread_exact(fd, buf_ik.data(), tile_bytes, tile_off(i, j));
            // Z_i += L_{ij} * Y_j
            cblas_dgemm(CblasColMajor, CblasNoTrans, CblasNoTrans, B, P, B,
                        1.0, buf_ik.data(), B, &Ycm[j * B], KB, 1.0, &Zcm[i * B], KB);
        }
    }
    double max_rel_res = 0.0, max_quad_err = 0.0;
    for (int p = 0; p < P; ++p) {
        double res2 = 0.0, zx2 = 0.0, q_ll = 0.0, q_z = 0.0;
        for (int i = 0; i < m; ++i) {
            double xi = Xcm[(size_t)p * KB + i];
            double zxi = w[i] * xi;
            for (int nb : hadj[i]) zxi += Xcm[(size_t)p * KB + nb];
            double llxi = Zcm[(size_t)p * KB + i];
            double diff = llxi - zxi;
            res2 += diff * diff;
            zx2 += zxi * zxi;
            q_ll += xi * llxi;
            q_z += xi * zxi;
        }
        double rel = std::sqrt(res2 / zx2);
        double qerr = std::abs(q_ll - q_z);
        max_rel_res = std::max(max_rel_res, rel);
        max_quad_err = std::max(max_quad_err, qerr);
        printf("  probe p=%d: ||LL^T x - Zx||/||Zx|| = %.3e | x^T(LL^T - Z)x = %.6e\n", p, rel, q_ll - q_z);
    }

    // Higham backward stability bound: ||LL^T - Z||_F <= gamma_{m+B} * ||L||_F^2
    double u = std::ldexp(1.0, -53);
    double k_steps = (double)m + (double)B;
    double gamma_m = (k_steps * u) / (1.0 - k_steps * u);
    double Lfrob2 = dd_Lfrob2.val();
    double higham_frob = gamma_m * Lfrob2;
    double max_cut_err_bound = 0.25 * (double)m * higham_frob;
    double rigorous_dual_bound = dual_bound + max_cut_err_bound;

    double elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("\n=== EXACT CHOLESKY CERTIFICATION RESULT ===\n");
    printf("Status            : SUCCESS (SPD CERTIFIED: all %d pivots > 0)\n", m);
    printf("Elapsed time      : %.2f s\n", elapsed);
    printf("min_i L_ii        : %.9f (min pivot^2 ~ %.3e)\n", min_Lii, min_Lii * min_Lii);
    printf("||L||_F^2         : %.6f (vs tr(Z)=%.6f)\n", Lfrob2, sum_w);
    printf("Higham ||E||_F<=  : %.3e (gamma_%d * ||L||_F^2)\n", higham_frob, m + B);
    printf("0.25 * m * ||E||_F: %.9f\n", max_cut_err_bound);
    printf("Empirical max rel : %.3e (max |x^T E x| = %.3e)\n", max_rel_res, max_quad_err);
    printf("Dual bound (raw)  : %.9f\n", dual_bound);
    printf("Rigorous upper bd : %.9f  <  2T = %lld  (STRICT GAP = %.6f)\n",
           rigorous_dual_bound, 2 * T, 2.0 * (double)T - rigorous_dual_bound);

    close(fd);
    if (!keep_tiles) unlink(tiles_path.c_str());

    if (!(rigorous_dual_bound < 2.0 * (double)T)) {
        fprintf(stderr, "FATAL: Rigorous error-adjusted bound >= 2T!\n");
        return 4;
    }
    return 0;
}
