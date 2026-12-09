import math
L, C, R, acc = 1.8e-3, 14e-6, 8.0, 0.0
for k in range(1, 200001):
    F = 31.5 + (k % 1000)
    ZC = 1.0 / (2.0 * math.pi * F * C * 1j)
    ZL = 2.0 * math.pi * F * L * 1j
    Z = ZL + (R * ZC / (R + ZC))
    acc += abs(Z)
print(int(acc))
