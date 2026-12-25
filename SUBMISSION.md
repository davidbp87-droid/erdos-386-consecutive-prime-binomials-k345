# Submission — Erdős Problem #386

- **Proposed repository name:** `erdos-386-consecutive-prime-binomials-k345`
- **Author / signatory:** David Balsa <davidbp87@gmail.com>
- **Publication consent:** yes
- **Outcome class:** PARTIAL, finite frontier extension. Not a
  solution of #386, not prize-eligible. Infinitude remains open,
  even for `k = 2`.
- **Claim:** `C(n,3)` is a product of consecutive primes only for
  `n = 7` among `n ≤ 10^10`; `C(n,4)` only for `n = 10, 14` among
  `n ≤ 10^10`; `C(n,5)` never for `n ≤ 10^9` (up to the symmetry
  `k ↔ n-k`). Method: enumeration of consecutive-prime blocks
  (`t = k` by segmented prime stream to `10^10`; `t > k` from stored
  primes with exact start-prime bounds; `t < k` impossible for
  `n ≥ 200`), exact candidate checks, independent brute force to
  `n ≤ 10^5` and independent Python block search to `N = 2·10^6`.
  Extends the July 2026 frontier (`k ≤ 64`, `n ≤ 10^7`) by factors
  1000, 1000, 100 for `k = 3, 4, 5`.
- **AI disclosure:** This work was produced with AI assistance by
  Muse (Meta) Spark 1.3, including the mathematics, code, and text.
- **Authorization:** David Balsa authorized this work. He did not
  personally check the mathematics.
- **Review status:** Not peer reviewed.

Repository: https://github.com/davidbp87-droid/erdos-386-consecutive-prime-binomials-k345
