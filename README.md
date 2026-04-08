# Tradesocio Take-Home Assignment (C++17)

This repository implements both required tasks:

- Task 1: In-memory order matching engine
- Task 2: In-memory position and PnL engine

The implementation is designed for correctness, readability, deterministic behavior, and testability.

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/trading_app
# or async mode
./build/trading_app --async
```

## Test

```bash
ctest --test-dir build --output-on-failure
# or
./build/all_tests
```

Quality build options:

```bash
# strict warnings (default ON)
cmake -S . -B build -DENABLE_WARNINGS=ON

# sanitizers in debug mode
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-debug
ctest --test-dir build-debug --output-on-failure
```

## Supported Commands

### Task 1: Matching Engine

- `NEW <id> <BUY|SELL> <price> <qty>`
- `CANCEL <id>`
- `MODIFY <id> <new_price> <new_qty>`
- `PRINT [BOOK|ALL]`
- Alias: `PRINT_BOOK`

Matching rules:

- BUY matches lowest SELL
- SELL matches highest BUY
- Price-time priority
- Partial fills supported
- Trade price is resting order price
- Commands and side tokens are handled case-insensitively (`new`, `buy`, `print book` also work)

### Task 2: Position & PnL Engine

- `FILL <symbol> <BUY|SELL> <qty> <price>`
- `PRICE <symbol> <mark_price>`
- `PRINT [PNL|ALL]`
- Alias: `PRINT_PNL`

Tracked fields per symbol:

- `netQty`
- `avgPrice`
- `realizedPnL`
- `unrealizedPnL`

## Example Session

```text
NEW s1 SELL 100 10
NEW b1 BUY 101 6
PRINT BOOK
FILL BTCUSD BUY 6 100
PRICE BTCUSD 103
PRINT PNL
EXIT
```

## Design Notes

- Clean separation by module (`orderbook`, `pnl`, `io`, `common`)
- `app/trading_service` centralizes command handling and validation
- Order index enables efficient `CANCEL` / `MODIFY`
- `MODIFY` is implemented as cancel + re-enter at new timestamp (documented assumption)
- Tests cover matching behavior, partial fills, cancel/modify, PnL lifecycle, and end-to-end flow

## Why This Stack Fits The Assignment

- C++17 gives strong performance and explicit memory/control for core engine logic.
- `std::map` + FIFO `std::list` directly model price-time priority.
- `std::unordered_map` order index gives efficient cancel/modify lookup.
- In-memory state keeps design simple and aligned with take-home scope.
- Unit/integration tests plus optional sanitizers provide reliability signals expected from senior submissions.

## Complexity (high-level)

- New/cancel/modify book operations are map/list based and typically `O(log N)` + queue updates
- Matching is linear in the number of resting orders consumed by the incoming order

## Assumptions

See:

- `docs/assumptions.md`
- `docs/architecture.md`
- `docs/complexity.md`

## Concurrency Bonus (Implemented)

Producer-consumer pipeline is implemented via `AsyncProcessor`:

- Single matching thread as writer to order book state
- Input threads push commands into a thread-safe queue
- Preserves deterministic sequencing while allowing concurrent ingestion

You can inspect:

- `include/concurrency/async_processor.hpp`
- `src/concurrency/async_processor.cpp`
