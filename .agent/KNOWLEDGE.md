# smed — Knowledge checklist

Practice through the [roadmap](../docs/ROADMAP.md). Assess by iteration end using [mentor criteria](MENTOR.md#assessment). Unchecked means evidence is pending.

## V0.1 — Market data replay

- [x] Justify Trade field types, ranges and units.
- [ ] Split parsing into functions with clear inputs, outputs and failures.
- [x] Justify value, reference or const reference parameters.
- [x] Explain const protection and caller mutations.
- [x] Trace scope and lifetime. Spot dangling references.
- [x] Connect header declarations to definitions across translation units.
- [x] Justify std::vector and iterate over trades.
- [ ] Trace CSV parsing, malformed fields, trailing characters and range errors.
- [ ] Choose where to report errors and locate bad input.
- [ ] Predict replay order including timestamp ties.
- [ ] Explain CLI arguments and invalid input handling.
- [ ] Trace CMake target compilation and linking.
- [ ] Design boundary and repeatability tests with independent expectations.
- [ ] Diagnose and verify a fix using diagnostics or a debugger.

## V0.2 — Backtesting engine

- [ ] Design a class interface preserving an invariant.
- [ ] Trace RAII cleanup on return and exception unwinding.
- [ ] Identify owners, borrowers and invalidation.
- [ ] Justify values, unique_ptr or shared_ptr by lifetime.
- [ ] Trace copies, moves and safe post-move use.
- [ ] Separate strategy, execution and accounting. Justify Strategy pattern dispatch.
- [ ] Select symbols via std::map and merge chronologically.
- [ ] Detect look-ahead from decision-time data.
- [ ] Explain acceptance, rejection and fill timing under portfolio limits.
- [ ] Calculate cash, cost basis, positions, realized/unrealized PnL and equity.
- [ ] Derive return, maximum drawdown and fill counts. Test an invariant.
- [ ] Explain CI and interpret ASan or UBSan diagnostics.

## V0.3 — Realistic execution

- [ ] Compare time and space complexity of two order containers.
- [ ] Predict iterator/reference invalidation and show a safe alternative.
- [ ] Trace market and limit orders through partial fills and cancellation.
- [ ] Apply eligibility, price and time priority within shared liquidity.
- [ ] Calculate effects of precision, rounding, fees and fill price.
- [ ] Test competing orders and explain historical volume limitations.

## V0.4 — High-performance engine

- [ ] Benchmark throughput and latency reproducibly. Explain variation.
- [ ] Justify optimization with CPU/memory profiles and verify correctness.
- [ ] Explain padding, alignment and cache locality.
- [ ] Constrain a template with a concept. Justify dispatch timing.
- [ ] Isolate simulation state while preserving shared liquidity per run.
- [ ] Demonstrate a race and explain race and deadlock prevention.
- [ ] Justify mutexes, atomics or independent state.
- [ ] Bound workers and explain scheduling, memory and scaling.
- [ ] Compare parallel and sequential results. Explain TSan coverage.

## V0.5 — Hosted service

- [ ] Trace a REST request through the engine and back.
- [ ] Justify validation, resource limits and access controls.
- [ ] Explain Docker, Terraform and GitHub Actions in deployment.
- [ ] Diagnose deployment via health checks, logs and monitoring. Explain rollback and secrets.

## V1.0 — Portfolio release

- [ ] Reproduce build, tests and demo independently.
- [ ] Defend design, measurements and simulation limits.
- [ ] Review data permissions, licensing and secrets.

## Optional depth

- [ ] Justify lock-free complexity.
- [ ] Compare isolated C++26 and C++23 implementations.
