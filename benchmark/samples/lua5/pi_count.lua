local sqrt = math.sqrt
local floor = math.floor
local c = 0
for i = 2, 1000000 do
    local limit = floor(sqrt(i) + 1)
    local j = 2
    while j <= limit do
        if (i % j) == 0 then break end
        j = j + 1
    end
    if j > sqrt(i) then
        c = c + 1
    end
end
print(c)
