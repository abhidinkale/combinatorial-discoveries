# OEIS extension drafts

Replace <YOUR NAME> with your registered OEIS name. Each DATA block gives the suffix to append. Each b-file in this package includes the existing prefix. Keep the existing sequence authors and earlier extension credits. Use the actual submission date if it changes.

The mathematical computations and submission drafts were prepared with AI assistance. The reproducible checks are included for your review.

## A321250

https://oeis.org/A321250

**DATA suffix**

```text
122265164050812, 34294930940467990, 15007362511642378782, 10289219526381559930246, 11122192025311990468545994, 18822822216102241104230441092, 49975965335413310423754562481042, 208320769044914903044121094963225436
```

**EXTENSIONS**

```text
a(12)-a(19) from _<YOUR NAME>_, Nov 24 2026.
```

**Computation for the submission**

```text
The count is the trace of a row transition matrix. A state records an independent occupied row and the sites in that row which require a neighbor in the next row. The periodic trace enforces maximality across the seam.
```

**Complete b-file**  b321250.txt

## A153469

https://oeis.org/A153469

**DATA suffix**

```text
9550446444248892541150126437534761295465241640960, 223112422960435364531145159753431749632007147288254218240
```

**EXTENSIONS**

```text
a(13)-a(14) from _<YOUR NAME>_, Nov 24 2026.
```

**Computation for the submission**

```text
Evaluated the chromatic polynomial of the triangular grid at 6 by vertex elimination with inclusion-exclusion on equal colors, then divided by 6.
```

**Complete b-file**  b153469.txt

## A332613

https://oeis.org/A332613

**DATA suffix**

```text
16, 17, 18, 19, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 29
```

**EXTENSIONS**

```text
a(21)-a(36) from _<YOUR NAME>_, Nov 24 2026.
```

**Computation for the submission**

```text
The bounds of Wei and Zhang (arXiv:1905.08098, Theorem V.2) leave two consecutive possibilities. Direct permutation witnesses attain the upper bound for n = 21-24 and 30-35. Exhaustive placement of the extreme symbols rules it out for n = 25-29 and 36. The value at n = 30 also follows from their formula for n = m(m-1).
```

**Complete b-file**  b332613.txt

## A288583

https://oeis.org/A288583

**DATA suffix**

```text
76, 96
```

**EXTENSIONS**

```text
a(10)-a(11) from _<YOUR NAME>_, Nov 24 2026.
```

**Computation for the submission**

```text
There are no weak Sidon sets of sizes 10 and 11 modulo 75 and 95, respectively, by exhaustive enumeration normalized at a shortest cyclic gap. Explicit sets cover every modulus 76-90 and 96-114, respectively. Integer weak Sidon sets of spans 45 and 57 cover every remaining modulus.
```

**Complete b-file**  b288583.txt

## A396815

https://oeis.org/A396815

**DATA suffix**

```text
28, 28, 33, 36, 32, 32, 36, 32
```

**EXTENSIONS**

```text
a(42)-a(49) from _<YOUR NAME>_, Nov 24 2026.
```

**Computation for the submission**

```text
For even n = 42, 44, 46, 48, exhaustive enumeration of a maximal first sum-free class and a disjoint second class gives 28, 33, 32, 36. For odd n the values follow from the existing formula a(n) = 2*A211316(n). The value a(49) = 32 was already recorded in the comments.
```

**Complete b-file**  b396815.txt
