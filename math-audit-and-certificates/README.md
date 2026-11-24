# Independent audit • 24 November 2026

All five main numerical conclusions pass. The original Ramsey construction in prose fails. Use the graph in the JSON and the corrected LaTeX note. A missing search proof in the original bundle was replaced by a fresh exhaustive computation wherever it was needed.

## Submissions

OEIS-submissions.md contains the five sets of edit text. The five b-files include their entire prefixes. The two email drafts identify the files to attach. book_ramsey.tex is a self-contained article with the complete graph-checking code printed in the proof. The TeX source was checked structurally and its embedded code executed. A TeX engine was unavailable for a local typesetting test.

## Independent verification

From this directory, run the commands below. Standard Python 3 and Clang with C++17 and unsigned 128-bit arithmetic suffice. The submitted verify.py programs are not used. The C++ searches accelerate the exhaustive parts. Zero for an existence test means every branch was eliminated. The seed sets and permutations are the original supplied data.

```sh
python3 check_witnesses.py
python3 check_congruences.py
python3 check_ramsey.py
python3 positive_controls.py
python3 triangles.py
clang++ -O3 -std=c++17 -fsanitize=unsigned-integer-overflow -fno-sanitize-recover=all torus.cpp -o torus
./torus 19
clang++ -O3 -std=c++17 exclusions.cpp -o exclusions
./exclusions
./exclusions sidon
clang++ -O3 -std=c++17 sumfree.cpp -o sumfree
./sumfree
```

## What establishes exactness

**Torus grids.** Write x for an independent occupied row and D(x) for the sites neither in x nor adjacent horizontally to x. Let y be the subset of D(x) without a neighbor in the preceding row. Then y must be occupied in the next row, and D(x) minus y was occupied in the preceding row. Both subsets must therefore be independent. To append row z require z disjoint from x and containing y. The next state is (z, D(z) minus x). Closed walks of length n correspond bijectively to configurations with a designated first row on the labeled torus. The walk determines every occupied row, and those rows uniquely determine every y. Simultaneous rotations and reflections of the columns give equal diagonal contributions to the trace. Multiplying by each actual orbit size counts all labeled configurations, including symmetric ones, exactly once. The trace was recomputed through n=19 with checked unsigned arithmetic. The recovered prime-quotient residues modulo p² for p=3,5,7,11,13,17,19 are 6,20,42,55,26,68,76. By the OEIS convention the one-vertex case has value 1.

**Triangular grids.** For each exposed edge to a later vertex use the factor 1 minus the indicator of equal colors. Expanding these factors imposes equality blocks. When eliminating a vertex, its color contributes 6 if its block has no remaining member, and 1 otherwise. A term forcing equal colors across an unprocessed edge vanishes. The final total divided by 6 is the sequence value. Python integers give exact results through n=14.

**Dihedral codes.** Wei and Zhang, arXiv:1905.08098, Theorem V.2, give u-1 <= r <= u for the u in the original report. At trial distance u, only symbol values from the bottom or top n-u positions can expose a group element. Enumerate injective placements of these symbols. Cyclically shifting the input positions fixes the smallest symbol at position zero without changing the answer. Maintain two masks of still-unexposed group elements, one for each orientation. The number exposed by any single remaining symbol in an orientation is independent of its position. If the sum of those capacities is below the current uncovered count in either orientation, the branch cannot succeed. A full placement covering both masks extends arbitrarily to a permutation. Positive instances use the supplied witnesses, and the six new negative instances use the independent exhaustive search. The n=3 reference case also follows immediately from D_3=S_3. All 19 nonempty witnesses in the JSON passed. The value at n=30 follows directly from the published m(m-1) case.

**Weak Sidon thresholds.** Rotate a hypothetical set until a shortest cyclic gap g runs from 0 to g, where 1 <= g <= floor(modulus/size). Enumerate increasing elements with all subsequent gaps, including the wraparound gap, at least g. This permits ties at the minimum. Adding x translates the previous element mask by x cyclically to form the new sums. They are distinct from each other by injectivity of translation; reject precisely when one collided with a previous sum. At moduli 75 and 95 all branches fail for sizes 10 and 11. Every one of the 78 modular witnesses and all nine integer rulers in the supplied JSON pass. The 34 modular witnesses for the proposed extensions cover all gaps up to the integer-tail bounds. When j>2L, all sums lie in an interval shorter than j, so there is no wraparound collision.

**Two sum-free classes.** All 12 supplied partitions pass the full modular triple test, including repeated summands. To disprove a union of target size T or greater, choose its larger class A. Enlarge A to an inclusion-maximal sum-free subset of the group, taking elements from the other class if necessary. This cannot shrink the union and leaves at least ceil(T/2) elements in A. Enumerate each such maximal A, then look for a sum-free subset of its complement of size T-|A|. On inserting x, exclude 2x, all y with 2y=x, and x+y, x-y and y-x for each previously chosen y. These exhaust all newly forbidden triples, including double summands. Zero is forbidden in either class. The four even target sizes 29, 34, 33, 37 all fail. For odd orders 43, 45, 47, 49, the maximum one-color sizes are 14, 18, 16, 16. The Green–Ruzsa formula and the doubling argument already recorded in A396815 give all four two-color maxima. The value at 49 is explicit in the existing OEIS comments.

**Weighing matrices.** CW-proof.md gives the argument and counts. All five keys were marked Open in Gordon's root cwm.json on inspection. There were 37 eligible positive control entries and 12 applicable prime-quotient tests among them. No positive control was excluded. Gordon's public announcement of work in progress leaves priority open.

**Book Ramsey graphs.** The JSON 84-vertex graph has red page histogram {17:42,18:315,19:1344} and blue histogram {19:42,20:315,21:1428}. In contrast, the prose graph has 1743 pairs of each color, maximum 27 in both colors. With vertices indexed 0 through 83 in block order, (32,41) is a red spine with 27 pages and (74,83) a blue spine with 27. The auxiliary 68-vertex JSON has 1105 red edges (maximum 15 pages) and 1173 blue edges (maximum 17). Dai and Lin supply the upper bound for both instances. No earlier publication of the 84-vertex result was located in the reviewed sources. This is a bounded literature check, not a determination of priority.

## Sources

- OEIS entries A321250, A153469, A332613, A288583, and A396815 (oeis.org).
- Wei and Zhang, Covering radius of permutation groups with infinity-norm, Discrete Mathematics 343 (2020), 111701. https://arxiv.org/abs/1905.08098
- Green and Ruzsa, Sum-free sets in abelian groups. https://arxiv.org/abs/math/0307142
- Arasu, Gordon and Zhang, New nonexistence results on circulant weighing matrices. https://arxiv.org/abs/1908.08447
- Gordon, La Jolla Circulant Weighing Matrices Repository. https://github.com/dmgordo/circulant-weighing-matrices
- Gordon's comment of 19 October 2026. https://github.com/dmgordo/circulant-weighing-matrices/pull/2
- Radziszowski, Small Ramsey Numbers, DS1.18, §5.3(j). https://doi.org/10.37236/21
- Dai and Lin, Book Ramsey numbers via algebraic constructions. https://arxiv.org/abs/2606.07214
