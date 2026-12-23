#!/usr/bin/env bash
set -euo pipefail

mkdir -p build

echo "=== Test 1: Rules, Invalid Choice, PvP Win (with invalid move), Scoreboard, Exit ===" | tee build/test_run.log
./tictactoe <<'EOF' | tee -a build/test_run.log
4
9
1
1
1
10
abc
4
2
5
3
3
5
EOF

echo "" | tee -a build/test_run.log
echo "=== Test 2: PvP Draw ===" | tee -a build/test_run.log
./tictactoe <<'EOF' | tee -a build/test_run.log
1
1
2
3
5
4
7
6
9
8
3
5
EOF

echo "" | tee -a build/test_run.log
echo "=== Test 3: Player vs Computer ===" | tee -a build/test_run.log
./tictactoe <<'EOF' | tee -a build/test_run.log
2
1
3
7
3
5
EOF

grep -q "Player X wins!" build/test_run.log
grep -q "Match ended in a Draw!" build/test_run.log
grep -q "Computer (O) wins!" build/test_run.log
grep -q "Invalid move. Try another box." build/test_run.log
grep -q "Please enter a number from 1 to 9." build/test_run.log
grep -q "Invalid choice. Try again." build/test_run.log
echo "All tests passed!"
