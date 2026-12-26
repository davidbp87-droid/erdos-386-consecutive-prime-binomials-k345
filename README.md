# Erdős Problem #386 — no solutions for k = 3, 4 (n ≤ 10^10) or k = 5 (n ≤ 10^9)

> **Correction / citation update (2026-12-26).** Juan Beltran already covered k≤32 up to 10^10 on 25 December 2026 (submission gofzp7). This package is an independent confirmation for k=3,4 (and must not be presented as a new frontier for those k); frontier-extension/novelty wording below is withdrawn for k=3,4. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Outcome class: PARTIAL result (independent confirmation (see correction above)). This
does not solve Problem #386, does not decide infinitude, and is not
prize-eligible.**

## Statement

Let `2 ≤ k ≤ n - 2`. Can `C(n,k)` be a product of consecutive primes
infinitely often? Examples: `C(21,2) = 2·3·5·7`, `C(7,3) = 5·7`,
`C(10,4) = 2·3·5·7`, `C(14,4) = 7·11·13`, `C(15,6) = 5·7·11·13`.
The problem is open, even for `k = 2` (erdosproblems.com/386).
By symmetry `C(n,k) = C(n,n-k)` we may assume `k ≤ n/2`.

## Result

For fixed small `k`, extending the previously published computational
frontier (July 2026: all `k`, `n ≤ 5·10^6`, exactly nine solutions up
to symmetry; deep sweep `k ≤ 64`, `n ≤ 10^7`, nothing new):

- **k = 3:** no solution with `7 < n ≤ 10^10`. The only solution is
  `(n,k) = (7,3)`.
- **k = 4:** no solution with `14 < n ≤ 10^10`. The only solutions
  are `(10,4)` and `(14,4)`.
- **k = 5:** no solution with `n ≤ 10^9` at all.

For k=3,4 this confirms Juan Beltran's 25 Dec 2026 k≤32, 10^10 coverage (see correction above); relative to the July frontier it is a factor 1000 and a
factor 100 for `k = 5`. The `k = 2` case is not touched: analytic
work there reaches far beyond direct search (see Novelty check).

## Method

Write a solution as `C(n,k) = B`, where `B` is a product of `t`
consecutive primes. The largest prime factor of `C(n,k)` is `≤ n`.

- **t < k impossible for n ≥ 200** (`verify386.py`, exact):
  `B ≤ n^(k-1)` but `C(n,k) ≥ (n-k+1)^k/k! > n^(k-1)`.
  Small `n` are covered by brute force (below).
- **t = k:** `blocks386.c` streams all primes `≤ 10^10` with a
  segmented sieve and tests every block of `k` consecutive primes
  (for `k = 5`, blocks with largest prime `≤ 10^9`). Blocks whose
  product provably exceeds `C(N,k)` are skipped by a double
  prefilter with 0.8% margin. Counts considered:
  k=3: 455,052,509; k=4: 455,052,508; k=5: 50,847,530.
- **t > k:** the smallest block prime `p` satisfies
  `p^(k+1) < C(n,k) ≤ C(N,k)`, giving `p < 6.3·10^7` (k=3),
  `p < 6.0·10^7` (k=4), `p < 10^8` (k=5), verified exactly in
  `verify386.py`. These blocks are enumerated from stored primes
  `≤ 1.1·10^8`, extending `t` while `B ≤ C(N,k)` (exact 256-bit
  limb comparison). Blocks tested: k=3: 1,349,606; k=4: 3,406,065;
  k=5: 1,059,521.
- **Block test:** `n` must lie in
  `[floor((k!B)^(1/k)) - 1, floor((k!B)^(1/k)) + k]`, since
  `(n-k+1)^k ≤ k!B ≤ n^k`. Candidates are checked modulo `2^64`
  (exact necessary condition); any pass is rechecked with exact
  256-bit limb arithmetic `falling(n,k) = k!·B`. Floating point
  never decides equality; the double root error is `≪ 1` here.
- **Controls:** the sieve reproduces `π(10^9) = 50,847,534` and
  `π(10^10) = 455,052,511` exactly.

## Verification

- `brute386.py` (independent route): exact factorisation of `C(n,k)`
  via an spf sieve for all `n ≤ 100,000`, `k = 3,4,5`, checking
  squarefreeness and consecutiveness of the prime support. Recovers
  exactly `(7,3)`, `(10,4)`, `(14,4)` — covering all `n ≤ 1000`
  left out of the block search, with a large overlap.
- `verify386.py`: exact proofs of the start-prime bounds and the
  `t < k` exclusion; known-solution and planted-false-equality
  negative controls; and a fully independent Python block
  enumeration at `N = 2·10^6` (all `t ≥ k`, exact `math.comb`
  checks) finding no solutions with `n ≥ 200`, validating the block
  logic at smaller scale.
- Result of the main run (`results_c.txt`): **0 solutions** with
  `n > 1000` in range.

## Novelty check (2026-12-25)

Checked before computing: erdosproblems.com/386; erdosproblemaday
(July 2026 report: exhaustive `n ≤ 5·10^6` all `k`, nine solutions;
`k ≤ 64`, `n ≤ 10^7` nothing new. Submission of 2026-12-21,
verdict PARTIAL, is `k = 2` only: conditional block length `≥ 2714`,
`n > 10^13570`, building on OEIS A280992 and Mysore's computations
to `n ≤ 10^9614` — hence `k = 2` direct search is not pursued);
Zenodo December 2026 analytic papers (2026-12-01 and 2026-12-03:
largest-prime-factor / subpolynomial bounds, full problem open);
OEIS A280992 (`k = 2` sequence `4, 6, 15, 21, 715`). No December
2026 computational frontier for `k = 3, 4, 5` beyond the July
`n ≤ 10^7` sweep was found.

## Caveats

Finite search only. Infinitude remains open for every fixed `k`,
including `k = 3, 4, 5`; heuristics suggest any further solutions
are extremely large. Nothing here bears on `k ≥ 6` or on `k = 2`.

## How to check

```
gcc -O2 -o blocks386 blocks386.c -lm
nice -n 10 ./blocks386            # full run, ~1 min CPU
nice -n 10 python3 brute386.py    # independent brute force n ≤ 10^5
nice -n 10 python3 verify386.py   # reductions + independent blocks N=2·10^6
```

Expected: `solutions with n>1000 in range: 0`, `PASS blocks386`,
both Python scripts print PASS. (`./blocks386 1000000000` is a
benchmark mode with no claim.)

## Disclosure

Prepared with AI assistance (Muse (Meta) Spark 1.3) under the
authorization of David Balsa, who did not personally check the
mathematics. Not peer reviewed. See `SUBMISSION.md`.
