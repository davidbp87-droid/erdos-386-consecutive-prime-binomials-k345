#!/usr/bin/env python3
"""Independent brute force for Erdős #386, k = 3,4,5, n <= 100000:
factor C(n,k) exactly (via smallest-prime-factor sieve on the falling
factorial terms) and check whether it is a product of consecutive
primes (squarefree, prime support a consecutive block).  This covers
all small n, in particular every n <= 1000 left out of blocks386.c,
and must recover exactly (7,3), (10,4), (14,4) in this range
(up to the symmetry k <-> n-k)."""
import json
from math import comb, factorial

N = 100000
spf = list(range(N + 1))
for i in range(2, int(N ** 0.5) + 1):
    if spf[i] == i:
        for j in range(i * i, N + 1, i):
            if spf[j] == j:
                spf[j] = i
primes = [i for i in range(2, N + 1) if spf[i] == i]
pindex = {p: i for i, p in enumerate(primes)}

def factorize(m):
    f = {}
    while m > 1:
        p = spf[m]
        while m % p == 0:
            m //= p
            f[p] = f.get(p, 0) + 1
    return f

solutions = []
for k in (3, 4, 5):
    fk = factorize(factorial(k))
    for n in range(2 * k, N + 1):          # k <= n/2 w.l.o.g. by symmetry C(n,k)=C(n,n-k)
        exp = {}
        for i in range(k):
            for p, e in factorize(n - i).items():
                exp[p] = exp.get(p, 0) + e
        for p, e in fk.items():
            exp[p] -= e
            if exp[p] == 0:
                del exp[p]
        if any(e != 1 for e in exp.values()):
            continue                        # not squarefree
        idx = sorted(pindex[p] for p in exp)
        if idx[-1] - idx[0] + 1 == len(idx):   # consecutive primes
            solutions.append([n, k, sorted(exp)])
            # exact recheck
            prod = 1
            for p in exp: prod *= p
            assert prod == comb(n, k)

print("solutions n<=100000, k in 3,4,5:", solutions)
assert [(n, k) for n, k, _ in solutions] == [(7, 3), (10, 4), (14, 4)]
with open("results_brute.json", "w") as f:
    json.dump({"bound": N, "solutions": solutions}, f, indent=2)
print("PASS brute386")
