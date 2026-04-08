# Complexity

Let `L` be number of price levels, `Q` be queue size at a level, and `M` be matched resting orders.

## Order Book

- `NEW` (no match): `O(log L)` to create/find price level + `O(1)` enqueue
- `NEW` (with match): `O(M)` queue processing + map updates when levels empty
- `CANCEL`: `O(1)` lookup + `O(log L)` level lookup + `O(1)` list erase
- `MODIFY`: `CANCEL + NEW`
- `PRINT`: `O(total resting orders)` for aggregation

## PnL Engine

- `FILL`: average case `O(1)`
- `PRICE`: average case `O(1)`
- `PRINT`: `O(number of symbols)`
