import math
N = 1000000
primes = [True] * (N + 1)
primes[0] = False
primes[1] = False
for i in range(2, math.isqrt(N) + 1):
    if primes[i]:
        for j in range(i * i, N + 1, i):
            primes[j] = False
print(sum(1 for p in primes if p))
