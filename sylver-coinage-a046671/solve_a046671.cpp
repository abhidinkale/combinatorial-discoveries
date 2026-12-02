#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main() {
    auto t0 = chrono::high_resolution_clock::now();

    // Compute G(3, n) for all n = 4..20000:
    // G(3, 3k+1) = sg(k-1, 2k) needs u = k-1 up to 6666.
    // G(3, 3k+2) = sg(2k, k)   needs u = 2k up to 13332.
    // Set UMAX = 13500 so all n <= 20252 (both branches) and 3k+1 up to 40504 are computed!
    const int N_CERT = 20000;
    const int UMAX = 13500;
    const int VMAX = 2 * UMAX + 2;
    const int MAXG = 36000;
    const int W = (MAXG + 63) / 64;

    vector<int> diag_even_v(UMAX + 2, 0);
    vector<int> diag_even_u(VMAX + 2, 0);
    vector<uint64_t> F_vert(W, 0);
    vector<vector<uint64_t>> V_bits(VMAX + 1, vector<uint64_t>(W, 0));
    vector<uint64_t> H_bits(W, 0);

    vector<int> G_vals(3 * UMAX + 10, 1);
    vector<int> G1(UMAX + 2, 0), G2(UMAX / 2 + 2, 0);

    const int B = 10;
    const int U_BAND = 2000;
    vector<vector<int>> band(U_BAND + 1, vector<int>(2 * B + 1, -1));

    // Also save exact [0..220]^2 table for finite-set and exception extraction
    const int N_SMALL = 220;
    vector<vector<int>> sg_small(N_SMALL + 1, vector<int>(N_SMALL + 1, 0));

    int max_stab_excess = -100;
    for (int u = 0; u <= UMAX; ++u) {
        if (u > 0) {
            int g_ev = diag_even_v[u];
            F_vert[g_ev >> 6] |= (1ULL << (g_ev & 63));
        }
        fill(H_bits.begin(), H_bits.end(), 0);
        int v_lim = 2 * u + 2;
        vector<int> cur_row(v_lim + 1, 0);

        for (int v = 0; v <= v_lim; ++v) {
            const uint64_t* V_ptr = (v >= 2 * u) ? F_vert.data() : V_bits[v].data();
            int g = 0;
            for (int w = 0; w < W; ++w) {
                uint64_t used = H_bits[w] | V_ptr[w];
                if (~used != 0ULL) {
                    g = (w << 6) + __builtin_ctzll(~used);
                    break;
                }
            }
            cur_row[v] = g;
            if (u <= U_BAND && v - u >= -B && v - u <= B) {
                band[u][v - u + B] = g;
            }
            if (u <= N_SMALL && v <= N_SMALL) {
                sg_small[u][v] = g;
            }
            if (u % 2 == 0 && v == u / 2) {
                diag_even_u[v] = g;
            }
            int h_add = (2 * v <= u) ? diag_even_u[v] : g;
            H_bits[h_add >> 6] |= (1ULL << (h_add & 63));
        }

        // Check row stabilization relative to 2u + 2:
        int cur_g = cur_row[2 * u + 2];
        int max_set = 0;
        for (int w = W - 1; w >= 0; --w) {
            uint64_t u64 = H_bits[w] | F_vert[w];
            if (u64) {
                max_set = (w << 6) + 63 - __builtin_clzll(u64);
                break;
            }
        }
        int v_stab = 2 * u + 2;
        if (cur_g < max_set) {
            vector<uint64_t> tmpH = H_bits;
            while (cur_g < max_set) {
                ++v_stab;
                int g = 0;
                for (int w = 0; w < W; ++w) {
                    uint64_t used = tmpH[w] | F_vert[w];
                    if (~used != 0ULL) {
                        g = (w << 6) + __builtin_ctzll(~used);
                        break;
                    }
                }
                tmpH[g >> 6] |= (1ULL << (g & 63));
                cur_g = g;
            }
        }
        max_stab_excess = max(max_stab_excess, v_stab - 2 * u);

        // Fill sg_small for v > 2u+2 if u <= N_SMALL:
        if (u <= N_SMALL) {
            int g_prev = cur_row[2 * u + 2];
            for (int v = 2 * u + 3; v <= N_SMALL; ++v) {
                int g = 0;
                for (int w = 0; w < W; ++w) {
                    uint64_t used = H_bits[w] | F_vert[w];
                    if (~used != 0ULL) {
                        g = (w << 6) + __builtin_ctzll(~used);
                        break;
                    }
                }
                sg_small[u][v] = g;
                H_bits[g >> 6] |= (1ULL << (g & 63));
            }
        }

        diag_even_v[u + 1] = cur_row[2 * u + 2];
        G1[u + 1] = cur_row[2 * u + 2];
        if (3 * u + 4 < (int)G_vals.size()) G_vals[3 * u + 4] = cur_row[2 * u + 2];
        if (u % 2 == 0 && u >= 2) {
            int k = u / 2;
            G2[k] = cur_row[k];
            if (3 * k + 2 < (int)G_vals.size()) G_vals[3 * k + 2] = cur_row[k];
        }

        if (2 * u <= VMAX) V_bits[2 * u] = F_vert;
        if (2 * u + 1 <= VMAX) V_bits[2 * u + 1] = F_vert;
        for (int v = 0; v <= 2 * u + 1 && v <= VMAX; ++v) {
            int gv = cur_row[v];
            V_bits[v][gv >> 6] |= (1ULL << (gv & 63));
        }
    }

    auto t1 = chrono::high_resolution_clock::now();
    double elapsed = chrono::duration<double>(t1 - t0).count();

    // Extract infinite nimbers <= 200 (missing from {0} U {G(3, n) : 4 <= n <= 20000})
    vector<bool> hit(1000, false);
    hit[0] = true;
    for (int n = 4; n <= N_CERT; ++n) {
        if (n % 3 != 0 && G_vals[n] < 1000) hit[G_vals[n]] = true;
    }
    vector<int> inf_nimbers;
    for (int g = 0; g <= 200; ++g) {
        if (!hit[g]) inf_nimbers.push_back(g);
    }

    // Periodic certificates for g in {1, 5, 10, 13, 16, 18, 22, 25, 29, 30, 32, 35}
    vector<pair<int, int>> pspecs = {
        {1, 1}, {5, 1}, {10, 3}, {13, 9}, {16, 36}, {18, 72},
        {22, 360}, {25, 360}, {29, 9}, {30, 54}, {32, 540}, {35, 1620}
    };

    // Write JSON output
    ofstream out("results_a046671.json");
    out << "{\n";
    out << "  \"sequence\": \"A046671\",\n";
    out << "  \"n_min\": 4,\n";
    out << "  \"n_max\": " << N_CERT << ",\n";
    out << "  \"umax_computed\": " << UMAX << ",\n";
    out << "  \"runtime_seconds\": " << fixed << setprecision(3) << elapsed << ",\n";
    out << "  \"max_row_stabilization_excess_over_2u\": " << max_stab_excess << ",\n";

    out << "  \"non_monotonicity_g2\": {\n";
    out << "    \"k1\": 2348, \"n1\": 7046, \"g1\": " << G_vals[7046] << ",\n";
    out << "    \"k2\": 2349, \"n2\": 7049, \"g2\": " << G_vals[7049] << "\n";
    out << "  },\n";

    out << "  \"infinite_nimbers_le_200\": [";
    for (size_t i = 0; i < inf_nimbers.size(); ++i) {
        out << inf_nimbers[i] << (i + 1 < inf_nimbers.size() ? "," : "");
    }
    out << "],\n";

    out << "  \"periodic_certificates\": [\n";
    for (size_t idx = 0; idx < pspecs.size(); ++idx) {
        int g = pspecs[idx].first, P = pspecs[idx].second;
        vector<int> pat(P);
        for (int r = 0; r < P; ++r) {
            int u = 200 + r;
            for (int d = -B; d <= B; ++d) {
                if (band[u][d + B] == g) {
                    pat[u % P] = d;
                    break;
                }
            }
        }
        int u_start = 0;
        for (int u = 0; u <= N_SMALL; ++u) {
            for (int v = 0; v <= N_SMALL; ++v) {
                bool exp_g = (v - u == pat[u % P]);
                bool act_g = (sg_small[u][v] == g);
                if (exp_g != act_g) u_start = max(u_start, max(u, v) + 1);
            }
        }
        out << "    {\"g\": " << g << ", \"period\": " << P << ", \"u_start\": " << u_start << ", \"d_pat\": [";
        for (int r = 0; r < P; ++r) out << pat[r] << (r + 1 < P ? "," : "");
        out << "]}" << (idx + 1 < pspecs.size() ? "," : "") << "\n";
    }
    out << "  ],\n";

    out << "  \"asymptotic_samples\": [\n";
    vector<int> sample_ks = {10, 50, 100, 500, 1000, 2000, 3000, 4000, 5000, 6000, 6666};
    for (size_t i = 0; i < sample_ks.size(); ++i) {
        int k = sample_ks[i];
        int n1 = 3 * k + 1, n2 = 3 * k + 2;
        out << "    {\"k\": " << k << ", \"n1\": " << n1 << ", \"g1\": " << G1[k]
            << ", \"n2\": " << n2 << ", \"g2\": " << G2[k] << "}"
            << (i + 1 < sample_ks.size() ? "," : "") << "\n";
    }
    out << "  ],\n";

    out << "  \"terms\": [";
    for (int n = 4; n <= N_CERT; ++n) {
        out << G_vals[n] << (n < N_CERT ? "," : "");
    }
    out << "]\n";
    out << "}\n";
    out.close();

    // Also emit OEIS b-file b046671.txt (for n = 4..20000)
    ofstream bout("b046671.txt");
    for (int n = 4; n <= N_CERT; ++n) {
        bout << n << " " << G_vals[n] << "\n";
    }
    bout.close();

    cout << "Saved results_a046671.json and b046671.txt (" << (N_CERT - 3) << " terms) in " << elapsed << "s\n";
    cout << "max_row_stabilization_excess_over_2u = " << max_stab_excess << "\n";
    cout << "G(3, 7046)=" << G_vals[7046] << ", G(3, 7049)=" << G_vals[7049] << "\n";
    return 0;
}
