rec = [10, 20.5, "BLOC", True]
acc = 0.0
for i in range(1, 1000001):
    acc = acc + rec[0] + rec[1]
    rec[0] = rec[0] + 1
print(int(acc))
