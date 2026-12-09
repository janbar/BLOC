import math
c = 0
for i in range(2, 1000001):
    for j in range(2, int(math.sqrt(i) + 1) + 1):
        if (i % j) == 0: break
    if j > math.sqrt(i): c += 1
print(c)
