# smed — Product roadmap

Each iteration produces a runnable, verifiable increment. Check items only when implemented and verified; this is also the progress tracker. No separate completed list or fixed deadlines. Aim to reach V0.4 before the April–May 2027 job search; this is a target, not a deadline. Learning objectives guide mentoring and review; use isolated exercises rather than forcing unsuitable constructs into production code. Adjust scope with the owner as evidence changes. V0.1–V0.4 are the portfolio priorities; a reliable V0.2 is already a useful demonstration. Hosting and live trading are not prerequisites for job applications.

## V0.1 — Market data replay
**Objective:** Replay historical or synthetic trade events deterministically through a CLI.

**Learning objectives:** STL, structs, functions, references, const correctness, file parsing, error handling, CMake and testing.

### Foundation
- [x] Initialize repository and a minimal CMake/C++23 build with warnings.
- [ ] Establish a small runnable example and test setup (GoogleTest is a candidate).
### Market data
- [ ] Define trade fields, CSV schema, timestamp units and numeric conventions.
- [ ] Load a small synthetic fixture; add historical data with documented provenance and licensing when available.
- [ ] Validate malformed rows, invalid prices/volumes and timestamp ordering; document rejection policy.
### Replay
- [ ] Process events chronologically with a deterministic tie-break rule.
- [ ] Expose CLI input and a replay summary; test valid and invalid inputs and repeatability.

**Done:** A clean build can replay a fixture and produce the same result on repeated runs.
**Out of scope:** Strategies, orders, networking and optimization.

## V0.2 — Backtesting engine
**Objective:** Run a reference strategy and report reproducible simulated results.

**Learning objectives:** RAII, smart pointers, ownership, object lifetime, copy/move semantics, polymorphism, design patterns and separation of concerns.

### Strategy and events
- [ ] Define strategy interaction with the event loop; prevent look-ahead bias.
- [ ] Implement a simple reference strategy and explicit execution timing (no implicit same-event fills using unavailable information).
### Execution and portfolio
- [ ] Define market orders, order/fill lifecycle and rejection rules.
- [ ] Simulate basic fills with documented price and liquidity assumptions.
- [ ] Track cash, positions, realized/unrealized PnL and equity; define cost basis, rounding and numeric precision.
- [ ] Enforce available capital and position constraints; initially propose one instrument, long-only, no leverage (confirm before implementation).
### Results and correctness
- [ ] Report return, maximum drawdown and trade/fill counts with defined formulas.
- [ ] Test accounting invariants, execution timing, edge cases and an end-to-end fixture with known results.
- [ ] Add reproducible build/test instructions for the owner to incorporate into README; enable CI and ASan/UBSan checks where supported.

**Done:** A strategy can run on a fixture with independently checkable, repeatable results.
**Out of scope:** Limit orders, shared liquidity, partial fills and live trading.

## V0.3 — Realistic execution
**Objective:** Improve execution realism without claiming to reconstruct an exchange.

**Learning objectives:** Data structures, algorithms, Big O, iterator invalidation, state management, numerical precision and design tradeoffs.

### Orders and liquidity
- [ ] Support market and limit orders, cancellation and partial fills.
- [ ] Define order eligibility, price priority and time tie-breaks for competing orders.
- [ ] Implement configurable participation in observed trade volume and shared simulated liquidity across eligible orders/strategies; never allocate more than the modeled event budget.
- [ ] Define fill pricing, fees, rounding and any optional slippage assumptions.
### Verification
- [ ] Test competing orders, partial fills, cancellation, insufficient liquidity, fees and accounting invariants.
- [ ] Document that historical traded volume is not actual available liquidity; queue position, market impact and exchange matching are not reconstructed.

**Done:** Deterministic scenarios demonstrate correct shared allocation and portfolio accounting.
**Out of scope:** Full exchange simulation, live execution and calibrated market impact.

## V0.4 — High-performance engine
**Objective:** Demonstrate measured C++ performance improvements without sacrificing correctness.

**Learning objectives:** Multithreading, thread safety, mutexes, atomics, memory layout, cache locality, templates, concepts, profiling and benchmarking.

### Measurement
- [ ] Create reproducible workloads and baseline throughput/latency measurements (Google Benchmark is a candidate).
- [ ] Record hardware, compiler, flags, dataset, repetitions and measurement methodology.
- [ ] Profile CPU and memory; identify actual bottlenecks and evaluate data structure/algorithm complexity.
### Improvements
- [ ] Implement at least one evidence-driven optimization and compare before/after results with correctness tests.
### Parallel backtests
- [ ] Implement bounded parallel execution of independent backtests with isolated mutable state; preserve shared-liquidity semantics within each simulation.
- [ ] Compare sequential and parallel results for correctness and repeatability; test concurrency with ThreadSanitizer where supported.
- [ ] Benchmark scaling across worker counts and explain synchronization, scheduling and memory tradeoffs. Learn mutexes and atomics without forcing shared state into the engine.
- [ ] Document limitations and results without unsupported performance claims.

**Done:** Reproducible benchmarks, at least one justified optimization and working parallel independent backtests can be demonstrated with verified correctness.
**Out of scope:** Arbitrary latency targets, distributed execution and premature lock-free design.

## V0.5 — Hosted service
**Objective:** Make the engine usable through a hosted interface after core portfolio priorities.

**Learning objectives:** Networking, API design, deployment and operational reliability.
- [ ] Separate reusable engine from CLI/server entry points when justified.
- [ ] Add a minimal REST API with validation, bounded resources and appropriate access controls.
- [ ] Package with Docker; use Terraform and GitHub Actions for reproducible deployment to Hetzner Cloud (region and size chosen from measured needs and budget).
- [ ] Add health checks, logs, monitoring, secret handling and rollback instructions.

**Done:** A documented deployment runs a backtest and returns results securely.
**Out of scope:** Real-money orders.

## V0.6 — Paper trading
**Objective:** Exercise the engine with live market data and simulated execution.

**Learning objectives:** Asynchronous I/O, networking and robust failure handling.
- [ ] Select a provider and document API/data limitations; handle reconnects, duplicates, gaps and stale data.
- [ ] Separate simulated execution from any real execution adapter; paper mode must not submit real orders.
- [ ] Add risk limits, kill switch, reconciliation, monitoring and failure tests.
- [ ] Measure end-to-end and gateway acknowledgement latency (p50/p95/p99 and jitter); distinguish these from exchange matching latency.

**Done:** Paper trading can run and recover safely under documented failure scenarios.
**Out of scope:** Real-money trading.

## V1.0 — Portfolio release
**Objective:** Publish a stable, demonstrable version; an earlier core-only portfolio release is encouraged.
- [ ] Verify clean build, tests, sample data and reproducible demo.
- [ ] Review licensing, secrets, limitations and actual architecture.
- [ ] Owner writes README with usage, design rationale and measured results; tag a release.

**Done:** Another developer can reproduce the advertised functionality.

## Future — Optional live trading
Not a commitment or a prerequisite for the portfolio. Only after paper trading validation and explicit owner approval: evaluate venue, fees, legal/tax obligations, secure credentials, reconciliation, order idempotency, hard exposure/loss limits, kill switch and fail-closed behavior. Default to no leverage; any small real-money experiment (previously discussed around SEK 1,000) requires a separate decision and can lose money. Compare hosting regions using measured network latency before moving from Hetzner. No automatic activation of live orders.
