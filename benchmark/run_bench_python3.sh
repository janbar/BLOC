#!/usr/bin/env bash

# ==============================================================================
# CONFIGURATION
# ==============================================================================
BLOC_BIN="bloc"
PY_BIN="python3"
RUNS=5  # Nombre de passes par défaut

# Gestion de l'option -n (ex: ./run_bench.sh -n 5)
while getopts "n:b:" opt; do
  case $opt in
    n) RUNS=$OPTARG ;;
    b) BLOC_BIN=$OPTARG ;;
    *) echo "Usage: $0 [-n passes] [-b binaire_bloc]"; exit 1 ;;
  esac
done

if ! command -v "$BLOC_BIN" > /dev/null 2>&1; then
  echo "Erreur : binaire BLOC introuvable ($BLOC_BIN)" >&2
  exit 1
fi

WORK_DIR="./bench_suite_tmp"
mkdir -p "$WORK_DIR"

# ==============================================================================
# 1. GÉNÉRATION DES SCRIPTS DE TEST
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

cat << 'EOF' > "$WORK_DIR/pi_count.py"
import math
c = 0
for i in range(2, 1000001):
    for j in range(2, int(math.sqrt(i) + 1) + 1):
        if (i % j) == 0: break
    if j > math.sqrt(i): c += 1
print(c)
EOF

# --- TEST 2 : pi_count_typed (Variables typées immuables $var en BLOC) ---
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
cp "$WORK_DIR/pi_count.py" "$WORK_DIR/pi_count_typed.py"

# --- TEST 3 : fib (Récursivité et contextes enfants) ---
cat << 'EOF' > "$WORK_DIR/fib.bloc"
function fib(n : integer) return integer is
begin
    if n < 2 then return n; end if;
    return fib(n - 1) + fib(n - 2);
end;
print fib(32);
EOF

cat << 'EOF' > "$WORK_DIR/fib.py"
def fib(n: int) -> int:
    if n < 2: return n
    return fib(n - 1) + fib(n - 2)
print(fib(32))
EOF

# --- TEST 4 : sieve (Tableaux uniformes et forall) ---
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

cat << 'EOF' > "$WORK_DIR/sieve.py"
import math
N = 1000000
primes = [True] * (N + 1)
primes[0] = False
primes[1] = False
for i in range(2, math.isqrt(N) + 1):
    if primes[i]:
        for j in range(i * i, N + 1, i):
            primes[j] = False
print(sum(1 for p in primes if p))
EOF

# --- TEST 5 : strings (Manipulation en place vs immuable) ---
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

cat << 'EOF' > "$WORK_DIR/strings.py"
s = ""
for i in range(1, 20001):
    s += "BLOC_lang_test_"
    if (i % 100) == 0:
        pos = s.find("test", len(s) - 30)
        sub = s[pos:pos + 4]
        s += sub.upper()
print(len(s))
EOF

# --- TEST 6 : tuples (Accès compilé @rank vs liste Python) ---
cat << 'EOF' > "$WORK_DIR/tuples.bloc"
rec = tup(10, 20.5, "BLOC", true);
acc = 0.0;
for i in 1 to 1000000 loop
    acc = acc + rec@1 + rec@2;
    rec.set@1(rec@1 + 1);
end loop;
print int(acc);
EOF

cat << 'EOF' > "$WORK_DIR/tuples.py"
rec = [10, 20.5, "BLOC", True]
acc = 0.0
for i in range(1, 1000001):
    acc = acc + rec[0] + rec[1]
    rec[0] = rec[0] + 1
print(int(acc))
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

cat << 'EOF' > "$WORK_DIR/complex_filter.py"
import math
L, C, R, acc = 1.8e-3, 14e-6, 8.0, 0.0
for k in range(1, 200001):
    F = 31.5 + (k % 1000)
    ZC = 1.0 / (2.0 * math.pi * F * C * 1j)
    ZL = 2.0 * math.pi * F * L * 1j
    Z = ZL + (R * ZC / (R + ZC))
    acc += abs(Z)
print(int(acc))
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

cat << 'EOF' > "$WORK_DIR/exceptions.py"
err_cnt = ok_cnt = 0
for i in range(1, 200001):
    d = i % 4
    try:
        x = 100 // d
        ok_cnt += x
    except ZeroDivisionError:
        err_cnt += 1
print(ok_cnt, err_cnt)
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

PY_VER=$($PY_BIN --version 2>&1 | head -n 1)
echo "Target Python : $PY_VER"
echo "Warming up binaries..."
$PY_BIN -c "pass" > /dev/null 2>&1
$BLOC_BIN -e "nop;" > /dev/null 2>&1 || true

echo "Running benchmarks (Average over $RUNS passes)..."
echo ""
printf "%-18s %-17s %-17s %-10s %-8s %s\n" "Run Name" "Python3 (avg±sd)" "Bloc (avg±sd)" "Speedup" "Status" "Comments"
printf "%-18s %-16s %-16s %-10s %-8s %s\n" "==================" "================" "================" "==========" "========" "================================"

# Fonction de mesure sur N passes (moyenne + écart-type)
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

    # Mesure Python 3
    py_res=$(measure_avg "$PY_BIN" "$WORK_DIR/${name}.py" "$RUNS")
    IFS="|" read -r py_mean py_sd py_out py_rc <<< "$py_res"

    # Mesure BLOC
    bloc_res=$(measure_avg "$BLOC_BIN" "$WORK_DIR/${name}.bloc" "$RUNS")
    IFS="|" read -r bloc_mean bloc_sd bloc_out bloc_rc <<< "$bloc_res"

    # Vérification de conformité des sorties
    if [[ "$py_rc" -ne 0 || "$bloc_rc" -ne 0 ]]; then
        status="ERR"
    elif [[ "$py_out" == "$bloc_out" ]]; then
        status="OK"
    else
        status="MISMATCH"
    fi

    # Calcul du ratio de vitesse (Speedup)
    speedup=$($PY_BIN -c "
p, b = float('$py_mean'), float('$bloc_mean')
print(f'{p/b:.2f}x' if b > 0 else 'N/A')
")

    py_fmt="${py_mean}s ±${py_sd}"
    bloc_fmt="${bloc_mean}s ±${bloc_sd}"

    printf "%-18s %-17s %-17s %-10s %-8s %s\n" "$name" "$py_fmt" "$bloc_fmt" "$speedup" "$status" "$comment"
done

# Nettoyage
rm -rf "$WORK_DIR"

