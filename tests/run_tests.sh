#!/usr/bin/env bash
set -euo pipefail

mkdir -p build

echo "=== Test 1: How to Play, Invalid Menu Choice, PvP Win (with invalid/occupied move), Scoreboard, Exit ===" | tee build/test_run.log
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
echo "=== Test 2: PvP Draw Match ===" | tee -a build/test_run.log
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
echo "=== Test 3: Player vs Computer Match ===" | tee -a build/test_run.log
./tictactoe <<'EOF' | tee -a build/test_run.log
2
1
3
7
3
5
EOF

grep -q "Result: Player X wins the match!" build/test_run.log
grep -q "Result: Match ended in a Draw!" build/test_run.log
grep -q "Total Games Played : 1" build/test_run.log
grep -q "Invalid move. Cell must be 1-9 and unoccupied." build/test_run.log
grep -q "Invalid input. Please enter a numeric value." build/test_run.log
grep -q "Invalid choice. Please select 1 to 5." build/test_run.log
echo "All CLI integration tests passed!"
