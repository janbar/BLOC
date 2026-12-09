local N = 1000000
local primes = {}
for i = 0, N do primes[i] = true end
primes[0] = false
primes[1] = false

local limit = math.floor(math.sqrt(N))
for i = 2, limit do
    if primes[i] then
        for j = i * i, N, i do
            primes[j] = false
        end
    end
end

local count = 0
for i = 0, N do
    if primes[i] then count = count + 1 end
end
print(count)
