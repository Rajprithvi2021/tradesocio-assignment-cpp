#!/usr/bin/env bash
set -euo pipefail

cmake -S . -B build
cmake --build build

cat << 'CMDS' | ./build/trading_app
NEW s1 SELL 100 10
NEW b1 BUY 101 6
PRINT BOOK
FILL BTCUSD BUY 6 100
PRICE BTCUSD 103
PRINT PNL
EXIT
CMDS
