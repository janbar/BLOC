local L, C, R, acc, pi = 1.8e-3, 14e-6, 8.0, 0.0, math.pi
for k = 1, 200000 do
    local F = 31.5 + (k % 1000)
    local zc_i = -1.0 / (2.0 * pi * F * C)
    local zl_i = 2.0 * pi * F * L
    local d = R * R + zc_i * zc_i
    local zr = (R * zc_i * zc_i) / d
    local zi = zl_i + (R * R * zc_i) / d
    acc = acc + math.sqrt(zr * zr + zi * zi)
end
print(math.floor(acc))
