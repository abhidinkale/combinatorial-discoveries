# Nonexistence of five proper circulant weighing matrices

Write the first row as a group-ring element A in Z[C_v]. Its signed autocorrelation identity is AA* = s²[0], where s = p^e and the involution sends t to -t. Assume gcd(p,v) = 1. By Theorem 2.4 of Arasu, Gordon and Zhang (Cryptography and Communications 13, 2021, 775–789), multiplication by p fixes some translate of A. Translation preserves properness, which means that the support lies in no coset of any proper subgroup. Negation lets us take the augmentation to be +s, since its square is s². The positive and negative support sizes are therefore P = (s²+s)/2 and N = (s²-s)/2.

Suppose an odd prime q divides v and p generates the nonzero residues modulo q. Project the group ring onto Z[C_q]. This is a ring homomorphism commuting with the involution. The contracted element B therefore satisfies BB* = s²[0], including when some fiber has several supported entries. Its coefficient at zero is an integer x and all other coefficients are the same integer y. Augmentation gives x+(q-1)y=s, and the coefficient of the identity in BB* gives x²+(q-1)y²=s². Hence (q-1)y(qy-2s)=0. For q not dividing 2s, the only possibility is y=0, x=s.

Outside the kernel qC_v there are consequently equal numbers m of positive and negative entries. Properness gives m>0. Inside the kernel the corresponding counts are P-m and N-m. Each multiplier orbit belongs entirely to the kernel or its complement and has one constant coefficient. Given orbit lengths in either part, start with the pair (0,0). On encountering an orbit of length l, replace each reachable (a,b) by (a,b), (a+l,b), and (a,b+l). This records precisely all disjoint assignments of whole orbits to zero, positive, or negative. Counts above P or N can be discarded since counts only increase.

| v | s=p | q | P | N | Positive m allowed outside | Positive m allowed inside | Common m |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 516 | 11 | 3 | 66 | 55 | 11 | 16 | 0 |
| 728 | 19 | 7 | 190 | 171 | 28 | 12 | 0 |
| 819 | 19 | 7 | 190 | 171 | 28 | 22 | 0 |
| 920 | 17 | 5 | 153 | 136 | 16 | 8 | 0 |
| 969 | 13 | 19 | 91 | 78 | 4 | 15 | 0 |

The final three columns give cardinalities. The accompanying check_cw.py verifies the prime and generator hypotheses and prints the actual sets of integers m. In each case their empty intersection contradicts properness. An entry ruling out proper matrices still allows an imprimitive construction supported on a coset.

Reference: K. T. Arasu, D. M. Gordon, Y. Zhang, “New nonexistence results on circulant weighing matrices,” Theorem 2.4. https://arxiv.org/abs/1908.08447
