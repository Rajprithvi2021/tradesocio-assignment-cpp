# Assumptions

1. Single instrument order book for Task 1 command stream.
2. `MODIFY` keeps side unchanged and is treated as cancel + new entry (new time priority).
3. Duplicate order IDs are rejected.
4. Trade execution price is resting order price.
5. Invalid commands/arguments are rejected with explicit errors.
6. Task 2 supports multiple symbols.
7. Floating-point `double` is used for prices for simplicity in this assignment.
8. `PRINT` supports `BOOK`, `PNL`, and `ALL`; `PRINT_BOOK` and `PRINT_PNL` are preserved as aliases.
