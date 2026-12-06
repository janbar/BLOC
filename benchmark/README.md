## Performance Benchmarks

Benchmarks executed on **Intel Core i7 (NUC8i7HVK)** comparing **BLOC 3.0** (pure AST interpreter) against **Python 3.14.4** (bytecode VM with adaptive specialization) and **Lua 5.1.5** (register-based bytecode VM). Results are averaged over 3 runs (lower time is better).

| Benchmark | Description | BLOC 3.0 | Python 3.14 | Lua 5.1.5 | Speedup vs Python |
| :--- | :--- | :---: | :---: | :---: | :---: |
| **`strings`** | In-place string concatenation (`concat`), `strpos`, `substr` | **0.003s** | 0.611s | 0.358s | **203.7x** |
| **`pi_count_typed`** | Nested loop arithmetic with type-immutable variables (`$var`) | **2.510s** | 4.731s | 1.475s | **1.88x** |
| **`complex_filter`** | 200k iterations of 2nd-order LC filter using native complex (`ii`) | **0.075s** | 0.144s | 0.036s* | **1.85x** |
| **`pi_count`** | Nested loop arithmetic with dynamically typed variables | **2.516s** | 4.598s | 1.488s | **1.81x** |
| **`tuples`** | 1M iterations of compile-time indexed tuple access (`@rank` / `set@`) | **0.081s** | 0.145s | 0.051s | **1.79x** |
| **`sieve`** | Sieve of Eratosthenes ($N = 10^6$) using typed arrays (`tab`) & `forall` | **0.147s** | 0.150s | 0.084s | **1.02x** |
| **`fib`** | Naive recursive Fibonacci `fib(32)` (7M isolated child contexts) | **0.583s** | 0.270s | 0.255s | 0.46x |
| **`exceptions`** | 200k protected blocks (`begin ... exception`) with 50k zero-divisions | **0.271s** | 0.048s | 0.048s | 0.18x |

*\*Lua 5.1 lacks a native complex number type; the Lua benchmark uses manually unrolled real/imaginary scalar operations.*

### Architectural Highlights
* **Zero-copy in-place mutations (`strings`, `sieve`)**: Mutable string and array methods (`concat`, `put`) combined with a pre-allocated temporary sandbox stack eliminate heap churn.
* **Compile-time resolution (`tuples`, variables)**: Symbol slots and tuple ranks (`@1`, `@2`) are resolved to direct vector indices during parsing, giving $O(1)$ runtime access without hash lookups.
* **Strict context isolation (`fib`)**: Each function invocation runs inside a self-contained, recycled child context (`ctx_cache`), guaranteeing full variable isolation at the cost of a small fixed call overhead.
* **Zero-cost `begin ... end` blocks (`exceptions`)**: Normal execution incurs zero setup overhead; exceptions rely on native C++ stack unwinding only when an error is actually raised.

