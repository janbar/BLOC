local err_cnt, ok_cnt = 0, 0
local function div(d)
    if d == 0 then error("div0") end
    return math.floor(100 / d)
end
for i = 1, 200000 do
    local ok, res = pcall(div, i % 4)
    if ok then ok_cnt = ok_cnt + res else err_cnt = err_cnt + 1 end
end
print(ok_cnt .. " " .. err_cnt)
