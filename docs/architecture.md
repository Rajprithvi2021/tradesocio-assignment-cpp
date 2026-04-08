# Architecture

## Modules

- `common`: shared types and side parsing
- `app`: command dispatcher (`TradingService`) that centralizes command logic
- `orderbook`: in-memory data structures and matching logic
- `pnl`: position accounting and PnL calculation
- `concurrency`: producer-consumer async wrapper (`AsyncProcessor`)
- `io`: line parser and output helper

## Task 1 Engine

Data structures:

- Buy side: `std::map<double, std::list<OrderNode>, std::greater<double>>`
- Sell side: `std::map<double, std::list<OrderNode>, std::less<double>>`
- Index: `std::unordered_map<OrderId, OrderRef>` for direct cancel/modify lookup

Why this design:

- Map preserves sorted price levels
- List preserves FIFO at each price for time priority
- Direct index avoids expensive search on cancel/modify

## Task 2 Engine

- `unordered_map<Symbol, Position>` stores state per symbol
- Fills update net quantity, weighted average, and realized PnL
- Mark updates drive unrealized PnL

## Testing Strategy

- Unit tests for orderbook behavior
- Unit tests for position/PnL transitions
- Unit tests for command dispatch (`PRINT` and alias compatibility)
- Unit tests for async producer-consumer behavior
- Integration test for matching + PnL flow
