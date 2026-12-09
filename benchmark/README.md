## Performance Benchmarks

Benchmarks executed on **Intel Core i7 (NUC8i7HVK)** comparing **BLOC 3.0** (pure AST interpreter) against **Python 3.14.4** (bytecode VM with adaptive specialization) and **Lua 5.1.5** (register-based bytecode VM). Results are averaged over 3 runs (lower time is better; BLOC timings reflect the primary reference run).

| Benchmark | Description | BLOC 3.0 | Python 3.14 | Lua 5.1.5 | Speedup vs Python |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **`strings`** | In-place string concatenation (`concat`), `strpos`, `substr` | **0.003s** | 0.614s | 0.429s | **204.7x** |
| **`tuples`** | 1M iterations of compile-time indexed tuple access (`@rank` / `set@`) | **0.070s** | 0.144s | 0.059s | **2.06x** |
| **`pi_count`** | Nested loop arithmetic with dynamically typed variables | **2.358s** | 4.714s | 1.501s | **2.00x** |
| **`pi_count_typed`** | Nested loop arithmetic with type-immutable variables (`$var`) | **2.326s** | 4.611s | 1.694s | **1.98x** |
| **`complex_filter`** | 200k iterations of 2nd-order LC filter using native complex (`ii`) | **0.074s** | 0.142s | 0.041s* | **1.92x** |
| **`sieve`** | Sieve of Eratosthenes ($N = 10^6$) using typed arrays (`tab`) & `forall` | **0.121s** | 0.148s | 0.102s | **1.22x** |
| **`fib`** | Naive recursive Fibonacci `fib(32)` (7M isolated child contexts) | **0.549s** | 0.274s | 0.302s | **0.50x** |
| **`exceptions`** | 200k protected blocks (`begin ... exception`) with 50k zero-divisions | **0.269s** | 0.049s | 0.055s | **0.18x** |

*\*Lua 5.1 lacks a native complex number type; the Lua benchmark uses manually unrolled real/imaginary scalar operations.*

### Architectural Highlights
* **Zero-copy in-place mutations (`strings`, `sieve`)**: Mutable string and array methods (`concat`, `put`) combined with a pre-allocated temporary sandbox stack eliminate heap churn.
* **Compile-time resolution (`tuples`, variables)**: Symbol slots and tuple ranks (`@1`, `@2`) are resolved to direct vector indices during parsing, giving $O(1)$ runtime access without hash lookups.
* **Strict context isolation (`fib`)**: Each function invocation runs inside a self-contained, recycled child context (`ctx_cache`), guaranteeing full variable isolation at the cost of a small fixed call overhead.
* **Zero-cost `begin ... end` blocks (`exceptions`)**: Normal execution incurs zero setup overhead; exceptions rely on native C++ stack unwinding only when an error is actually raised.
