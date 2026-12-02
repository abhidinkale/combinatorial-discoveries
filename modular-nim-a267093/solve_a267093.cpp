#include <algorithm>
#include <array>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

struct Triple {
    int a, b, c;
};

int main() {
    ofstream out("results_a267093.json");
    out << "{\n  \"sequence\": \"A267093\",\n  \"terms\": [\n";

    for (int m = 1; m <= 50; ++m) {
        int max_s = (m % 2 == 0) ? 10 * m : 3 * m;
        vector<Triple> P_ord, P_sort;

        for (int s = 0; s <= max_s; ++s) {
            for (int a = 0; a <= s / 3; ++a) {
                for (int b = a; b <= (s - a) / 2; ++b) {
                    int c = s - a - b;
                    bool win = false;
                    for (const auto& p : P_ord) {
                        if ((p.a == a && p.b == b && p.c < c) ||
                            (p.a == a && p.c == c && p.b < b) ||
                            (p.b == b && p.c == c && p.a < a)) {
                            win = true;
                            break;
                        }
                        if (p.a <= a && p.b <= b && p.c <= c) {
                            int ps = p.a + p.b + p.c;
                            if (ps < s && (s - ps) % m == 0) {
                                win = true;
                                break;
                            }
                        }
                    }
                    if (!win) {
                        P_sort.push_back({a, b, c});
                        array<array<int, 3>, 6> perms = {{
                            {a, b, c}, {a, c, b}, {b, a, c},
                            {b, c, a}, {c, a, b}, {c, b, a}
                        }};
                        sort(perms.begin(), perms.end());
                        auto last = unique(perms.begin(), perms.end());
                        for (auto it = perms.begin(); it != last; ++it) {
                            P_ord.push_back({(*it)[0], (*it)[1], (*it)[2]});
                        }
                    }
                }
            }
        }

        int B_dom = 0, max_c_all = 0, max_s_found = 0;
        bool all_r = true;
        for (const auto& p : P_ord) max_c_all = max(max_c_all, p.c);
        for (const auto& p : P_sort) max_s_found = max(max_s_found, p.a + p.b + p.c);

        for (int r = 0; r < m; ++r) {
            int best = 1e9;
            for (const auto& p : P_ord) {
                if (p.a == 0 && (p.a + p.b + p.c) % m == r) {
                    best = min(best, max(p.b, p.c));
                }
            }
            if (best > 1e8) { all_r = false; break; }
            B_dom = max(B_dom, best);
        }

        int uncov = 0;
        if (all_r) {
            for (int a = 0; a < B_dom; ++a) {
                for (int b = a; b < B_dom; ++b) {
                    bool has_ab = false;
                    for (const auto& p : P_ord) {
                        if (p.a == a && p.b == b) { has_ab = true; break; }
                    }
                    if (has_ab) continue;
                    for (int r = 0; r < m; ++r) {
                        bool ok = false;
                        for (const auto& p : P_ord) {
                            if ((p.a + p.b + p.c) % m == r && p.a <= a && p.b <= b) {
                                ok = true;
                                break;
                            }
                        }
                        if (!ok) ++uncov;
                    }
                }
            }
        }

        bool certified = (all_r && uncov == 0 && max_s >= 2 * B_dom + max_c_all);
        if (!certified) {
            cerr << "FAILED certificate at m=" << m << "\n";
            return 1;
        }

        out << "    {\"m\": " << m
            << ", \"ordered_count\": " << P_ord.size()
            << ", \"sorted_count\": " << P_sort.size()
            << ", \"max_sum\": " << max_s_found
            << ", \"B_dom\": " << B_dom
            << ", \"max_c\": " << max_c_all
            << ", \"search_bound_s\": " << max_s
            << ", \"certified\": true";
        if (m <= 12) {
            out << ", \"sorted_p\": [";
            for (size_t i = 0; i < P_sort.size(); ++i) {
                out << "[" << P_sort[i].a << "," << P_sort[i].b << "," << P_sort[i].c << "]";
                if (i + 1 < P_sort.size()) out << ",";
            }
            out << "]";
        }
        out << "}" << (m < 50 ? "," : "") << "\n";
    }

    out << "  ]\n}\n";
    cout << "Successfully computed and certified A267093(1..50).\n";
    return 0;
}
