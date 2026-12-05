
Warming up binaries...
Running benchmarks (Average over 5 passes)...

Run Name           Python3 (avg±sd) Bloc (avg±sd)    Speedup    Status   Comments
================== ================ ================ ========== ======== ================================
pi_count           4.577s ±0.114    3.319s ±0.034    1.38x      OK       Loop arithmetic (dynamic)
pi_count_typed     4.548s ±0.154    3.313s ±0.056    1.37x      OK       Loop arithmetic ($typed vars)
fib                0.271s ±0.002    0.680s ±0.001    0.40x      OK       Recursion & child contexts
sieve              0.142s ±0.009    0.168s ±0.010    0.85x      OK       Uniform arrays & forall
strings            0.607s ±0.002    0.004s ±0.000    151.75x    OK       In-place string concat
tuples             0.145s ±0.009    0.084s ±0.000    1.73x      OK       Compile-time tuple @rank

