err_cnt = ok_cnt = 0
for i in range(1, 200001):
    d = i % 4
    try:
        x = 100 // d
        ok_cnt += x
    except ZeroDivisionError:
        err_cnt += 1
print(ok_cnt, err_cnt)
