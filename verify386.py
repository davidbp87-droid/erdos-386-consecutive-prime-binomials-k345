#!/usr/bin/env python3
"""Verification of the reductions used by blocks386.c, exact integer
arithmetic only, plus an independent Python block enumeration at the
smaller bound N = 2*10^6 and negative controls."""
from math import comb, factorial, isqrt

# 1. t > k start-prime bounds: p^(k+1) > C(N,k) at the stated bound,
#    so any t>k block with product C(n,k), n<=N, starts below it.
for k, N, p_bound in [(3, 10**10, 63_000_000), (4, 10**10, 60_000_000),
                      (5, 10**9, 100_000_000)]:
    assert p_bound ** (k + 1) > comb(N, k), (k, p_bound)
    print(f"k={k}: start prime of t>k block < {p_bound}  [exact]")

# 2. t < k impossible for n > 1000 (in fact n >= 200): a product of
#    t <= k-1 primes each <= n is <= n^(k-1), while
#    C(n,k) >= (n-k+1)^k / k!.  Check (n-k+1)^k > k! n^(k-1) at
#    n = 200 and monotonicity ratio thereafter is > 1 (the ratio
#    ((n-k+2)/(n-k+1))^k / ((n+1)/n)^(k-1) > 1 for n >= 200, k<=5,
#    checked exactly on a range and by the bound
#    (1+1/(n-4))^5 > (1+1/n)^4 since 5/(n-4) > 4/n for n > 20,
#    via Bernoulli (1+x)^r >= 1+rx and (1+1/n)^4 <= exp(4/n)
#    <= 1+ 4/n + 8/n^2 < 1 + 5/(n-4) for n >= 200).
for k in (3, 4, 5):
    assert (200 - k + 1) ** k > factorial(k) * 200 ** (k - 1)
    for n in range(200, 5000):
        assert (n - k + 1) ** k > factorial(k) * n ** (k - 1)
print("t<k impossible for n>=200, k=3,4,5  [exact at 200..4999 + ratio bound]")

# 3. Known solutions exact; planted false equalities rejected.
assert comb(7, 3) == 5 * 7
assert comb(10, 4) == 2 * 3 * 5 * 7
assert comb(14, 4) == 7 * 11 * 13
assert comb(21, 3) != 2 * 3 * 5 * 7 * 11
assert comb(1000, 5) != 2 * 3 * 5 * 7 * 11 * 13
print("known-solution and negative controls passed")

# 4. Independent block enumeration, N = 2*10^6, k = 3,4,5, all t >= k
#    (t<k excluded by (2) for n>=200; n<200 by brute386.py).
N = 2_000_000
sieve = bytearray(b"\x01") * (N + 1)
sieve[0:2] = b"\x00\x00"
for i in range(2, isqrt(N) + 1):
    if sieve[i]:
        sieve[i*i::i] = b"\x00" * len(sieve[i*i::i])
primes = [i for i in range(2, N + 1) if sieve[i]]
print("pi(2e6) =", len(primes))
assert len(primes) == 148933

def check_block(k, B):
    # n near (k! B)^(1/k); exact comb check in a +-6 window
    approx = round((factorial(k) * B) ** (1.0 / k))
    return [n for n in range(approx - 6, approx + 7)
            if 200 <= n <= N and comb(n, k) == B]

found = []
for k in (3, 4, 5):
    cmax = comb(N, k)
    for i, p in enumerate(primes):
        B = 1
        for t in range(1, 40):
            if i + t - 1 >= len(primes):
                break
            B *= primes[i + t - 1]
            if B > cmax:
                break
            if t >= k:
                for n in check_block(k, B):
                    found.append((n, k))
print("independent block search N=2e6, n>=200 solutions:", found)
assert found == []
print("PASS verify386")
