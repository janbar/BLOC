s = ""
for i in range(1, 20001):
    s += "BLOC_lang_test_"
    if (i % 100) == 0:
        pos = s.find("test", len(s) - 30)
        sub = s[pos:pos + 4]
        s += sub.upper()
print(len(s))
