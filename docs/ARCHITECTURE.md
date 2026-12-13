# smed — Architecture

## Current implementation

[main](../src/main.cpp) loads a [synthetic CSV fixture](../test/fixtures/valid/trades.csv) through `getMarketData` and exits. CLI input and event replay remain open in the [V0.1 roadmap](ROADMAP.md#v01--market-data-replay).

## Design decisions

- **Module boundary.** The [application](../CMakeLists.txt) and [tests](../test/CMakeLists.txt) link the same [static CSV library](../src/input/csv/CMakeLists.txt). This lets the tests exercise the reader independently of `main`.
- **Trade representation.** [Trade](../src/input/csv/csv_input.hpp) stores a millisecond timestamp (`std::int64_t`), price (`double`) and volume (`int`). Some decimal prices require rounding, and volume is limited to whole units.
- **Batch loading.** The [reader](../src/input/csv/csv_input.cpp) returns a `std::vector<Trade>` by value. The caller owns the complete sequence after the file closes. Memory use grows with the number of trades.

## Replay and subscriptions

For V0.1, [replay](../src/replay/replay.hpp) will call the supplied `TradeCallback` once per trade in input order. File order breaks ties between equal timestamps. A test can record the delivery order without running a strategy. The [loop](../src/replay/replay.cpp) does not yet invoke the callback.

When symbol filtering is introduced, replay will act as the **publisher** and the strategy as a **subscriber**. The strategy will specify which symbols it needs. Replay will deliver matching trades in order, and the strategy will decide whether to act on each trade.

## CSV input contract

The [reader](../src/input/csv/csv_input.cpp) applies these rules during loading.

- **Validation.** The header must match `timestamp,price,volume` exactly. Each numeric conversion must consume its entire field. Prices must be finite and positive, and volumes must be positive integers. The reader ignores extra columns after volume.
- **Ordering.** The reader preserves file order and rejects decreasing timestamps. It compares the first timestamp against zero, so negative timestamps fail. Trades with equal timestamps retain their input order.
- **Error handling.** A file open failure, header mismatch or detected invalid field stops loading with `std::runtime_error`. The caller receives no partial vector. Open errors include the path, and field errors include the line number, counting the header as line 1.

## Verification

The [CSV tests](../test/csv/csv_input_test.cpp) check the valid fixture's trade count and error messages for missing files, invalid headers, malformed numbers, range violations, nonpositive prices and volumes, and decreasing timestamps. They do not verify individual trade values or the order of equal timestamps.
