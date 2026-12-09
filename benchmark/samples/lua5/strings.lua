local s = ""
for i = 1, 20000 do
    s = s .. "BLOC_lang_test_"
    if (i % 100) == 0 then
        local pos = string.find(s, "test", #s - 30, true)
        local sub = string.sub(s, pos, pos + 3)
        s = s .. string.upper(sub)
    end
end
print(#s)
