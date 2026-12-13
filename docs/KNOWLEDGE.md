# smed — Knowledge checklist

Each section describes what you should be able to explain and demonstrate by the end of that [roadmap](ROADMAP.md) iteration. Earlier skills carry forward. Later skills can wait unless a current decision depends on them. Optional topics never block progress.

An empty box means there is not yet enough evidence to assess the skill. A check records understanding demonstrated under the [mentoring criteria](../.agent/MENTOR.md#assessing-understanding). Track feature completion separately in the roadmap.

## V0.1 — Market data replay

- [ ] Choose fields and numeric types for a Trade struct and justify their ranges and units.
- [ ] Split a parser into functions and explain each function’s inputs, result and failure cases.
- [ ] Choose between passing a value, a reference and a const reference for a concrete parameter.
- [ ] Explain what const protects in a function and what the caller can still change.
- [ ] Trace a local variable’s scope and lifetime and identify a dangling reference.
- [ ] Explain how a header declaration and a definition in a translation unit fit together.
- [ ] Justify using std::vector for trades and use STL iteration to process them.
- [ ] Trace a CSV row through parsing and detect invalid fields, trailing characters and invalid ranges.
- [ ] Decide where to report a parsing error and explain how a caller can locate the bad input.
- [ ] Define deterministic replay order and predict the result for equal timestamps.
- [ ] Explain how CLI arguments affect replay and how invalid input is reported.
- [ ] Trace a source file through a CMake target, compilation and linking.
- [ ] Design a boundary test and a repeatability test with independently derived expectations.
- [ ] Use a diagnostic or debugger to isolate a fault and verify the fix.

## V0.2 — Backtesting engine

- [ ] Design a class that preserves an invariant and justify its public interface.
- [ ] Explain RAII by tracing resource cleanup on normal return and during exception unwinding.
- [ ] Identify owners and borrowers and predict when an object or pointer becomes invalid.
- [ ] Justify value ownership, unique_ptr or shared_ptr for a specific lifetime requirement.
- [ ] Trace copies and moves in a concrete example and explain safe use after a move.
- [ ] Separate strategy, execution and accounting responsibilities and justify a polymorphism choice for the Strategy pattern.
- [ ] Select instruments using std::map and merge event streams while preserving chronological order.
- [ ] Trace what a strategy knows at decision time and detect look-ahead bias.
- [ ] Explain order acceptance, rejection and fill timing under capital and position constraints.
- [ ] Calculate cash, cost basis, positions, realized and unrealized PnL and equity for a small fixture.
- [ ] Derive return, maximum drawdown and fill counts and test an accounting invariant.
- [ ] Explain what CI runs and interpret an ASan or UBSan diagnostic.

## V0.3 — Realistic execution

- [ ] Compare time and space complexity in Big O for two order storage or lookup approaches.
- [ ] Identify when a container operation invalidates iterators or references and show a safe alternative.
- [ ] Trace market and limit order states through partial fills and cancellation.
- [ ] Apply eligibility, price and time priority to competing orders without exceeding shared liquidity.
- [ ] Show how precision, rounding, fees and fill price affect a portfolio calculation.
- [ ] Explain the limits of historical volume as a liquidity model and test a competing-order scenario.

## V0.4 — High-performance engine

- [ ] Design a reproducible throughput and latency benchmark and explain variation across runs.
- [ ] Use CPU and memory profiles to justify an optimization and verify correctness before comparing results.
- [ ] Explain how padding, alignment and cache locality affect a proposed data layout.
- [ ] Use a template and a C++ concept to constrain an example and justify compile-time or runtime dispatch.
- [ ] Separate shared read-only data from mutable simulation state and preserve shared liquidity within each run.
- [ ] Demonstrate a data race and explain how to avoid it and a potential deadlock.
- [ ] Choose between a mutex, an atomic operation and independent state for a concrete example.
- [ ] Bound worker count, evaluate scheduling and memory costs and explain measured scaling.
- [ ] Compare parallel results with sequential runs and explain what ThreadSanitizer can check.

## V0.5 — Hosted service

- [ ] Trace an HTTP request through a REST endpoint to the engine and back.
- [ ] Justify API validation, resource limits and access controls.
- [ ] Explain the roles of Docker, Terraform and GitHub Actions in a reproducible deployment.
- [ ] Diagnose a failed deployment using health checks, logs and monitoring and describe rollback and secret handling.

## V1.0 — Portfolio release

- [ ] Demonstrate how another developer can build, test and reproduce an advertised result.
- [ ] Defend an architectural decision and explain measured results and simulation limitations.
- [ ] Review sample data permissions, licensing and secrets before publishing.

## Optional depth

- [ ] Explain when a lock-free design might justify its complexity.
- [ ] Evaluate an isolated C++26 experiment against the C++23 implementation.
