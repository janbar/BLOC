#!/usr/bin/env bash

# ==============================================================================
# CONFIGURATION
# ==============================================================================
BLOC_BIN="bloc"
LUA_BIN="lua"      # Remplacez par "luajit" pour tester face à LuaJIT
PY_BIN="python3"   # Utilisé uniquement pour le chronométrage haute précision
RUNS=5

while getopts "n:l:b:" opt; do
  case $opt in
    n) RUNS=$OPTARG ;;
    l) LUA_BIN=$OPTARG ;;
    b) BLOC_BIN=$OPTARG ;;
    *) echo "Usage: $0 [-n passes] [-l binaire_lua] [-b binaire_bloc]"; exit 1 ;;
  esac
done

if ! command -v "$BLOC_BIN" > /dev/null 2>&1; then
  echo "Erreur : binaire BLOC introuvable ($BLOC_BIN)" >&2
  exit 1
fi

WORK_DIR="./bench_lua_tmp"
mkdir -p "$WORK_DIR"

# ==============================================================================
# 1. GÉNÉRATION DES SCRIPTS DE TEST (LUA vs BLOC)
# ==============================================================================

# --- TEST 1 : pi_count (Boucles et arithmétique standard) ---
cat << 'EOF' > "$WORK_DIR/pi_count.bloc"
c = 0;
for I in 2 to 1000000 loop
    for J in 2 to int(sqrt(I) + 1) loop
        if (I % J) == 0 then break; end if;
    end loop;
    if J > sqrt(I) then c = c + 1; end if;
end loop;
print c;
EOF

cat << 'EOF' > "$WORK_DIR/pi_count.lua"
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
EOF

# --- TEST 2 : pi_count_typed (Variables typées $var en BLOC vs locals Lua) ---
cat << 'EOF' > "$WORK_DIR/pi_count_typed.bloc"
$c = 0;
$limit = 0;
for I in 2 to 1000000 loop
    $limit = int(sqrt(I) + 1);
    for J in 2 to $limit loop
        if (I % J) == 0 then break; end if;
    end loop;
    if J > sqrt(I) then $c = $c + 1; end if;
end loop;
print $c;
EOF
cp "$WORK_DIR/pi_count.lua" "$WORK_DIR/pi_count_typed.lua"

# --- TEST 3 : fib (Récursivité et contextes) ---
cat << 'EOF' > "$WORK_DIR/fib.bloc"
function fib(n : integer) return integer is
begin
    if n < 2 then return n; end if;
    return fib(n - 1) + fib(n - 2);
end;
print fib(32);
EOF

cat << 'EOF' > "$WORK_DIR/fib.lua"
local function fib(n)
    if n < 2 then return n end
    return fib(n - 1) + fib(n - 2)
end
print(fib(32))
EOF

# --- TEST 4 : sieve (Tableaux uniformes BLOC vs Tables Lua) ---
cat << 'EOF' > "$WORK_DIR/sieve.bloc"
N = 1000000;
primes = tab(N + 1, true);
primes.put(0, false);
primes.put(1, false);
limit = int(sqrt(N));
for i in 2 to limit loop
    if primes.at(i) then
        for j in (i * i) to N step i loop
            primes.put(j, false);
        end loop;
    end if;
end loop;
count = 0;
forall p in primes loop
    if p then count = count + 1; end if;
end loop;
print count;
EOF

cat << 'EOF' > "$WORK_DIR/sieve.lua"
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
EOF

# --- TEST 5 : strings (Concaténation en place vs immuable Lua) ---
cat << 'EOF' > "$WORK_DIR/strings.bloc"
s = "";
for i in 1 to 20000 loop
    s.concat("BLOC_lang_test_");
    if (i % 100) == 0 then
        pos = strpos(s, "test", strlen(s) - 30);
        sub = substr(s, pos, 4);
        s.concat(upper(sub));
    end if;
end loop;
print strlen(s);
EOF

cat << 'EOF' > "$WORK_DIR/strings.lua"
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
EOF

# --- TEST 6 : tuples (Accès compilé @rank vs table Lua) ---
cat << 'EOF' > "$WORK_DIR/tuples.bloc"
rec = tup(10, 20.5, "BLOC", true);
acc = 0.0;
for i in 1 to 1000000 loop
    acc = acc + rec@1 + rec@2;
    rec.set@1(rec@1 + 1);
end loop;
print int(acc);
EOF

cat << 'EOF' > "$WORK_DIR/tuples.lua"
local rec = {10, 20.5, "BLOC", true}
local acc = 0.0
for i = 1, 1000000 do
    acc = acc + rec[1] + rec[2]
    rec[1] = rec[1] + 1
end
print(math.floor(acc))
EOF

# --- TEST 7 : Native complex arithmetic ---
cat << 'EOF' > "$WORK_DIR/complex_filter.bloc"
L = 1.8e-3; C = 14e-6; R = 8.0; acc = 0.0;
for k in 1 to 200000 loop
    F = 31.5 + (k % 1000);
    ZC = 1.0 / (2.0 * pi * F * C * ii);
    ZL = 2.0 * pi * F * L * ii;
    Z = ZL + (R * ZC / (R + ZC));
    acc = acc + imag(Z);
end loop;
print int(acc);
EOF

cat << 'EOF' > "$WORK_DIR/complex_filter.lua"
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
EOF

# --- TEST 8 : Exception handling & recovery ---
cat << 'EOF' > "$WORK_DIR/exceptions.bloc"
err_cnt = 0; ok_cnt = 0;
for i in 1 to 200000 loop
    d = i % 4;
    begin
        x = 100 / d;
        ok_cnt = ok_cnt + x;
    exception
    when divide_by_zero then
        err_cnt = err_cnt + 1;
    end;
end loop;
print ok_cnt " " err_cnt;
EOF

cat << 'EOF' > "$WORK_DIR/exceptions.lua"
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
EOF

# ==============================================================================
# 2. WARM-UP ET EXÉCUTION SUR N PASSES
# ==============================================================================

TESTS=(
    "pi_count|Loop arithmetic (dynamic)"
    "pi_count_typed|Loop arithmetic (\$typed vars)"
    "fib|Recursion & child contexts"
    "sieve|Uniform arrays & forall"
    "strings|In-place string concat"
    "tuples|Compile-time tuple @rank"
    "complex_filter|Native complex arithmetic"
    "exceptions|Exception handling & recovery"
)

LUA_VER=$($LUA_BIN -v 2>&1 | head -n 1)
echo "Target Lua : $LUA_VER"
echo "Warming up binaries..."
$LUA_BIN -e "" > /dev/null 2>&1
$BLOC_BIN -e "nop;" > /dev/null 2>&1 || true

echo "Running benchmarks (Average over $RUNS passes)..."
echo ""
printf "%-18s %-17s %-17s %-10s %-8s %s\n" "Run Name" "Lua (avg±sd)" "Bloc (avg±sd)" "Speedup" "Status" "Comments"
printf "%-18s %-16s %-16s %-10s %-8s %s\n" "==================" "================" "================" "==========" "========" "================================"

measure_avg() {
    $PY_BIN -c "
import subprocess, time, statistics

cmd = ['$1', '$2']
runs = int('$3')
times = []
out = ''
rc = 0

for _ in range(runs):
    t0 = time.perf_counter()
    res = subprocess.run(cmd, capture_output=True, text=True)
    dt = time.perf_counter() - t0
    times.append(dt)
    out = res.stdout.strip().replace('\n', ' ')
    if res.returncode != 0:
        rc = res.returncode

mean = statistics.mean(times)
stdev = statistics.stdev(times) if runs > 1 else 0.0
print(f'{mean:.3f}|{stdev:.3f}|{out}|{rc}')
"
}

for entry in "${TESTS[@]}"; do
    IFS="|" read -r name comment <<< "$entry"

    # Mesure Lua
    lua_res=$(measure_avg "$LUA_BIN" "$WORK_DIR/${name}.lua" "$RUNS")
    IFS="|" read -r lua_mean lua_sd lua_out lua_rc <<< "$lua_res"

    # Mesure BLOC
    bloc_res=$(measure_avg "$BLOC_BIN" "$WORK_DIR/${name}.bloc" "$RUNS")
    IFS="|" read -r bloc_mean bloc_sd bloc_out bloc_rc <<< "$bloc_res"

    # Vérification de conformité des sorties
    if [[ "$lua_rc" -ne 0 || "$bloc_rc" -ne 0 ]]; then
        status="ERR"
    elif [[ "$lua_out" == "$bloc_out" ]]; then
        status="OK"
    else
        status="MISMATCH"
    fi

    # Ratio de vitesse (Lua / Bloc : > 1.00x signifie que BLOC est plus rapide)
    speedup=$($PY_BIN -c "
l, b = float('$lua_mean'), float('$bloc_mean')
print(f'{l/b:.2f}x' if b > 0 else 'N/A')
")

    lua_fmt="${lua_mean}s ±${lua_sd}"
    bloc_fmt="${bloc_mean}s ±${bloc_sd}"

    printf "%-18s %-17s %-17s %-10s %-8s %s\n" "$name" "$lua_fmt" "$bloc_fmt" "$speedup" "$status" "$comment"
done

rm -rf "$WORK_DIR"

