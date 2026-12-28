# smed — Roadmap

V1.0 lets a user run a simulated trading strategy from the command line on historical Binance Spot trades for one currency pair. The user can check the result by hand on a small example.

## V0.1 — Market data replay

### Run the V0.1 example

From the repository root, build and test with `bash test.sh`, then run

```bash
./build/smed --data test/fixtures/valid/trades.csv --capital 10000
```

V0.1 requires positive starting capital for the CLI. It only replays trades, so the amount does not affect the summary.

### Replay

- [x] Build C++23 with CMake and warnings.
- [x] Set up a runnable example and tests.
- [x] Define [trade fields and CSV rules](ARCHITECTURE.md#csv-input-contract).
- [x] Load a synthetic fixture.
- [x] Validate rows, prices, volumes and timestamp order.
- [x] Verify replay delivers each trade once in file order. For the [fixture](../test/fixtures/valid/trades.csv), prices 100.30 and 100.20 share a timestamp and must arrive in that order. Check empty input.
- [x] Finish CLI and summary. After a clean build, verify invalid inputs and repeat the fixture run with identical output.

Expected summary for the fixture

```text
Trades processed: 5
First timestamp: 1764579600000
Last timestamp: 1764579601500
```

Practice STL, references, const, parsing, error handling, CMake and testing.

## V0.2 — Backtesting engine

Practice classes, RAII, ownership, smart pointers, lifetime, copy/move and polymorphism.

### Engine and validation

- [ ] Check for CSV stream errors after the read loop. Verify that a read failure after a valid row returns an error without partial data.
- [ ] Replace the V0.1 CSV format with [Binance Spot trades](https://github.com/binance/binance-public-data#spot). Test synthetic rows with fractional quantities and timestamps in milliseconds or microseconds. Preserve file order for equal timestamps.
- [ ] Run Buy and Hold. Buy once and keep the asset until the end. The strategy can see only trades replayed so far.
- [ ] Simulate a market order, a request to buy or sell at the next recorded trade price. An order placed after seeing a price of 100 buys at 103 if the next trade is at 103. Without another trade, the order stays unfilled.
- [ ] Use one pair per run. Reject purchases that cost more than the available cash and sales above the quantity owned. Never borrow.
- [ ] Track cash, quantity owned, purchase cost and profit or loss on sold and remaining holdings. Document how amounts are rounded.
- [ ] Check each order decision and the final portfolio value against a small example calculated by hand.
- [ ] Document how to build and test. Run tests automatically in CI and use ASan and UBSan where supported to detect memory errors and undefined behavior.

## V0.3 — Orders, configuration and results

Practice algorithms, Big O, iterator validity, state and precision.

- [ ] Add limit orders. A buyer sets the highest price they will pay and a seller sets the lowest price they will accept. Only later trades at or better than that limit can fill the order, at the recorded trade price. Test both sides and a limit that is never met.
- [ ] Support partial fills. At each eligible trade, fill up to the smaller of the remaining order quantity and the available recorded quantity. Never count the same volume twice. Document that historical volume only approximates what we could have traded.
- [ ] Support Good Till Canceled (GTC) for limit orders in TOML. Keep the remaining quantity open until filled or canceled. Report any unfilled quantity at the end of replay.
- [ ] Test a limit order to buy 10 units at up to 100. Buy 3 at 100, skip a trade at 102, then buy 7 at 99 when 9 are available. Also test canceling after the first 3 so no further purchases occur.
- [ ] Update cash and holdings and deduct trading fees after each fill. Verify that several partial fills can complete a single order.
- [ ] Read the pair, dates, starting capital, data source, built-in C++ strategy and its settings from a TOML file. Report invalid settings before replay.
- [ ] Accept a local Binance-format CSV or download missing Binance Spot data for the requested period. Reuse local files. Verify a sample and document its source and usage terms.
- [ ] Report final portfolio value, percentage gain or loss, largest percentage drop from a previous peak and counts of market trades and completed orders. Check against hand calculations.

## V0.4 — High-performance engine

Practice profiling, memory layout, templates, concepts, mutexes and atomics.

- [ ] Establish repeatable throughput and latency baselines.
- [ ] Record hardware, compiler, flags, dataset, repetitions and method.
- [ ] Profile CPU and memory. Identify bottlenecks and algorithmic costs.
- [ ] Evaluate caching, read-only sharing, padding, alignment and locality.
- [ ] Measure one justified optimization before and after. Verify correctness.
- [ ] Limit how many backtests run at once. Give each run its own strategy state, orders and portfolio.
- [ ] Verify repeatable results against sequential runs. Use TSan where supported.
- [ ] Measure scaling by worker count. Explain scheduling, synchronization and memory costs.
- [ ] Publish measured results and limitations.

## V1.0 — Final strategy and verification

- [ ] Add Moving Average Crossover as the last feature. Use TOML to set two numbers of trades, with `0 < short_window < long_window`. Average the most recent prices in each window. Signal a buy when the short average crosses above the long one and a sale when it crosses below. Test both crossings and verify no signal before both averages are available.
- [ ] Verify a reproducible demo with a clean build, tests and sample data.
- [ ] Review licensing, secrets, limitations and architecture.
- [ ] Owner writes the README with usage, design and measurements.
