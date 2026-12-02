// Completely Independent Second Implementation Verifier for Sylver Coinage G(3, n) (OEIS A046671)
// Uses explicit 2D table storage sg[u][v] (no F_vert / V_bits / diag_even_v shortcuts)
// and performs direct brute-force mex witness checks on the non-monotonicity pair:
//   G(3, 7046) = sg(4696, 2348) = 5917 > G(3, 7049) = sg(4698, 2349) = 5916.
// Also cross-checks all n = 4..7500 against b046671.txt and runs a pure O(N^3) naive check up to u=300.

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    auto t0 = chrono::high_resolution_clock::now();

    // 1. Pure O(N^3) naive verification directly from recurrence for u <= 300 (n <= 452)
    {
        const int UN = 300;
        const int VN = 2 * UN + 2;
        vector<vector<int>> naive(UN + 1, vector<int>(VN + 1, 0));
        vector<int> mark(2000, 0);
        int stamp = 0;
        for (int u = 0; u <= UN; ++u) {
            int vmax = 2 * u + 2;
            for (int v = 0; v <= vmax; ++v) {
                ++stamp;
                for (int i = 1; i <= u; ++i) {
                    mark[naive[i - 1][min(v, 2 * i)]] = stamp;
                }
                for (int j = 0; j < v; ++j) {
                    mark[naive[min(u, 2 * j)][j]] = stamp;
                }
                int g = 0;
                while (mark[g] == stamp) ++g;
                naive[u][v] = g;
            }
        }
        // Check against b046671.txt for n = 4..452
        ifstream bf("b046671.txt");
        int n_val, g_val;
        while (bf >> n_val >> g_val && n_val <= 452) {
            int exp_g = 1;
            if (n_val % 3 == 1) exp_g = naive[n_val / 3 - 1][2 * (n_val / 3)];
            else if (n_val % 3 == 2) exp_g = naive[2 * (n_val / 3)][n_val / 3];
            if (exp_g != g_val) {
                cerr << "FAIL naive O(N^3) mismatch at n=" << n_val << ": " << exp_g << " vs " << g_val << "\n";
                return 1;
            }
        }
        cout << "[PASS] 1. Pure O(N^3) zero-optimization recurrence verified for n=4..452.\n";
    }

    // 2. Independent full-cone 2D DP up to UMAX = 5000 (covers n = 4..7502, past n=7046 & n=7049)
    // Stores explicit 2D rows sg[u][0..2u+2] and computes vertical & horizontal sets directly from sg[][]
    const int UMAX = 5000;
    const int VMAX = 2 * UMAX + 2;
    const int MAXG = 16000;
    const int W = (MAXG + 63) / 64;

    vector<vector<uint16_t>> sg(UMAX + 1);
    for (int u = 0; u <= UMAX; ++u) sg[u].resize(2 * u + 3, 0);

    // col_bits[v] tracks {sg[i-1][min(v, 2*i)] : 1 <= i <= u} directly via sg[][] lookups
    vector<vector<uint64_t>> col_bits(VMAX + 1, vector<uint64_t>(W, 0));
    vector<uint64_t> large_v_bits(W, 0);
    vector<uint64_t> row_bits(W, 0);

    for (int u = 0; u <= UMAX; ++u) {
        if (u > 0) {
            // Vertical move i = u contributes sg[u - 1][min(v, 2 * u)] directly from stored 2D sg[][]
            int g_cap = sg[u - 1][2 * u];
            large_v_bits[g_cap >> 6] |= (1ULL << (g_cap & 63));
            for (int v = 0; v < 2 * u; ++v) {
                int gv = sg[u - 1][v];
                col_bits[v][gv >> 6] |= (1ULL << (gv & 63));
            }
            if (2 * u <= VMAX) col_bits[2 * u] = large_v_bits;
            if (2 * u + 1 <= VMAX) col_bits[2 * u + 1] = large_v_bits;
        }

        fill(row_bits.begin(), row_bits.end(), 0);
        int v_lim = 2 * u + 2;
        for (int v = 0; v <= v_lim; ++v) {
            if (v > 0) {
                // Horizontal move j = v - 1 contributes sg[min(u, 2*(v-1))][v-1] directly from sg[][]
                int u_prev = min(u, 2 * (v - 1));
                int gh = sg[u_prev][v - 1];
                row_bits[gh >> 6] |= (1ULL << (gh & 63));
            }
            const uint64_t* vp = (v <= 2 * u + 1) ? col_bits[v].data() : large_v_bits.data();
            int g = 0;
            for (int w = 0; w < W; ++w) {
                uint64_t used = row_bits[w] | vp[w];
                if (~used != 0ULL) {
                    g = (w << 6) + __builtin_ctzll(~used);
                    break;
                }
            }
            sg[u][v] = static_cast<uint16_t>(g);
        }
    }

    // 3. Audit b046671.txt for all n = 4..7502 against independently computed sg[][]
    {
        ifstream bf("b046671.txt");
        int n_val, g_val;
        int checked = 0;
        while (bf >> n_val >> g_val && n_val <= 7502) {
            int exp_g = 1;
            if (n_val % 3 == 1) {
                int k = n_val / 3;
                exp_g = sg[k - 1][2 * k];
            } else if (n_val % 3 == 2) {
                int k = n_val / 3;
                exp_g = sg[2 * k][k];
            }
            if (exp_g != g_val) {
                cerr << "FAIL independent check at n=" << n_val << ": " << exp_g << " vs " << g_val << "\n";
                return 2;
            }
            ++checked;
        }
        if (checked != 7502 - 4 + 1) {
            cerr << "FAIL unexpected line count checked: " << checked << "\n";
            return 2;
        }
        cout << "[PASS] 2. Independent 2D cone solver matches b046671.txt for all n=4..7502 (" << checked << " terms).\n";
    }

    // 4. Direct brute-force mex witness check on stored sg[][] for G(3, 7046) and G(3, 7049)
    auto verify_mex_direct = [&](int u, int v, int expected_g) {
        vector<bool> seen(expected_g + 1, false);
        for (int i = 1; i <= u; ++i) {
            int g = sg[i - 1][min(v, 2 * i)];
            if (g <= expected_g) seen[g] = true;
        }
        for (int j = 0; j < v; ++j) {
            int g = sg[min(u, 2 * j)][j];
            if (g <= expected_g) seen[g] = true;
        }
        for (int h = 0; h < expected_g; ++h) {
            if (!seen[h]) {
                cerr << "FAIL mex witness missing h=" << h << " at (" << u << "," << v << ")\n";
                exit(3);
            }
        }
        if (seen[expected_g]) {
            cerr << "FAIL mex witness hit expected_g=" << expected_g << " at (" << u << "," << v << ")\n";
            exit(3);
        }
    };

    verify_mex_direct(4696, 2348, 5917); // n = 7046 = 3*2348 + 2
    verify_mex_direct(4698, 2349, 5916); // n = 7049 = 3*2349 + 2
    cout << "[PASS] 3. Direct mex move-set witnesses verified: G(3,7046)=sg(4696,2348)=5917 > G(3,7049)=sg(4698,2349)=5916.\n";

    auto t1 = chrono::high_resolution_clock::now();
    cout << "ALL INDEPENDENT CHECKS PASSED in " << chrono::duration<double>(t1 - t0).count() << "s.\n";
    return 0;
}
