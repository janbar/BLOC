local rec = {10, 20.5, "BLOC", true}
local acc = 0.0
for i = 1, 1000000 do
    acc = acc + rec[1] + rec[2]
    rec[1] = rec[1] + 1
end
print(math.floor(acc))
