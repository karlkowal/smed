# smed — Roadmap

First backtest goal — follow a trade from CSV through a strategy, order and fill to a portfolio result you can verify by hand.

## V0.1 — Market data replay

### Next coding task

- **What** — Replace the hardcoded path in [main.cpp](../src/main.cpp) with one CLI argument. Report argument and loading errors with a nonzero exit.
- **Why** — Replay any CSV without recompiling.
- **Check** — From the repository root, run `./build/smed test/fixtures/valid/trades.csv`. Expect five trades. Try no argument and a missing file. Both should explain the error and fail.

### Replay

- [x] Build C++23 with CMake and warnings.
- [x] Set up a runnable example and tests.
- [x] Define [trade fields and CSV rules](ARCHITECTURE.md#csv-input-contract).
- [x] Load a synthetic fixture.
- [x] Validate rows, prices, volumes and timestamp order.
- [ ] Verify replay delivers each trade once in file order. For the [fixture](../test/fixtures/valid/trades.csv), prices 100.30 and 100.20 share a timestamp and must arrive in that order. Check empty input.
- [ ] Finish CLI and summary. After a clean build, verify invalid inputs and repeat the fixture run with identical output.

Expected summary for the fixture

```text
Trades processed: 5
First timestamp: 1764579600000
Last timestamp: 1764579601500
```

Practice STL, references, const, parsing, error handling, CMake and testing.

## V0.2 — Backtesting engine

Practice classes, RAII, ownership, smart pointers, lifetime, copy/move and polymorphism.

- [ ] Connect a strategy to replay. Expose only data available at decision time.
- [ ] Run a reference strategy with explicit execution timing. Avoid look-ahead and implicit same-event fills.
- [ ] Trace market orders through acceptance or rejection.
- [ ] Simulate fills with explicit pricing and liquidity assumptions.
- [ ] Enforce capital and position limits. Confirm one instrument, long-only and no leverage before implementation.
- [ ] Update cash, positions, cost basis, realized/unrealized PnL and equity. Define precision and rounding.
- [ ] Report return, maximum drawdown and trade/fill counts with formulas.
- [ ] Verify invariants and edge cases against a hand-calculated end-to-end fixture.
- [ ] Replay all trades when no symbols are requested. Otherwise select vectors via symbol-keyed `std::map` and merge chronologically. Test both paths.
- [ ] Verify a [Binance Spot](https://github.com/binance/binance-public-data#spot) sample with documented provenance and licensing.
- [ ] Provide reproducible build/test instructions for the owner's README. Add CI and supported ASan/UBSan checks.

## V0.3 — Realistic execution

Practice algorithms, Big O, iterator validity, state and precision.

- [ ] Support market and limit orders, partial fills and cancellation.
- [ ] Define eligibility, price and time priority.
- [ ] Share modeled liquidity across competing orders and strategies.
- [ ] Define fills, fees, rounding and optional slippage assumptions.
- [ ] Test competition, insufficient liquidity, cancellation, fees and accounting invariants.
- [ ] Document limits of historical volume, queue and market impact modeling.

## V0.4 — High-performance engine

Practice profiling, memory layout, templates, concepts, mutexes and atomics.

- [ ] Establish repeatable throughput and latency baselines.
- [ ] Record hardware, compiler, flags, dataset, repetitions and method.
- [ ] Profile CPU and memory. Identify bottlenecks and algorithmic costs.
- [ ] Evaluate caching, read-only sharing, padding, alignment and locality.
- [ ] Measure one justified optimization before and after. Verify correctness.
- [ ] Bound parallel independent runs. Isolate mutable state and preserve shared liquidity within each run.
- [ ] Verify repeatable results against sequential runs. Use TSan where supported.
- [ ] Measure scaling by worker count. Explain scheduling, synchronization and memory costs.
- [ ] Publish measured results and limitations.

## V0.5 — Hosted service

After core portfolio milestones, practice networking and operations.

- [ ] Separate engine and entry points when justified.
- [ ] Run a backtest via REST with validation, access controls and resource limits.
- [ ] Deploy reproducibly with Docker, Terraform and GitHub Actions to Hetzner Cloud within approved budget.
- [ ] Verify health checks, logs, monitoring, secrets and rollback.

## V1.0 — Portfolio release

- [ ] Verify a reproducible demo with a clean build, tests and sample data.
- [ ] Review licensing, secrets, limitations and architecture.
- [ ] Owner writes README with usage, design and measurements. Tag release.
