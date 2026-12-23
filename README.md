# Tic-Tac-Toe Game using Two-Dimensional Arrays and Functions in C

**Course:** `26GE005` — Problem Solving Using C (Mini Project)  
**Institution:** Bannari Amman Institute of Technology, Sathyamangalam  

---

## Project Description

A simple console **Tic-Tac-Toe** game written in C using a `3x3` two-dimensional character array (`char board[3][3]`) and beginner-friendly functions.

### Features
- **Player vs Player:** Two players take turns placing `X` and `O` on boxes `1`–`9`.
- **Player vs Computer:** Play against the computer (`O`), which tries to win, block `X`, take the center (`5`), or pick the next free box.
- **Scoreboard:** Keeps count of total games, `X` wins, `O` wins, and draws.
- **How to Play:** Shows the game rules inside the menu.
- **Input Check:** Rejects already-taken boxes, out-of-range numbers, and non-numeric input.

---

## Project Files

```text
.
├── Makefile
├── README.md
├── tic_tac_toe.c
├── tests/
│   └── run_tests.sh
└── screenshots/
    ├── 01_pvp_win.png
    └── 02_pvc_and_scoreboard.png
```

---

## How to Compile and Run

### Using `make`
```bash
make
./tictactoe
```

### Using `gcc`
```bash
gcc -Wall -Wextra -std=c11 tic_tac_toe.c -o tictactoe
./tictactoe
```

*(On Windows with MinGW, run `tictactoe.exe` after compiling.)*

### Run Tests
```bash
make test
```

---

## Output Screenshots

### Player vs Player Match
![Player vs Player Match](screenshots/01_pvp_win.png)

### Player vs Computer & Scoreboard
![Player vs Computer and Scoreboard](screenshots/02_pvc_and_scoreboard.png)

---

## Team Members

> **Team Number:** `[Team no.]`  
> **Department:** `ARTIFICIAL INTELLIGENCE AND DATA SCIENCE`  
> **Course Faculty:** `[Faculty name]`

| No. | Name of the Student | Register Number | Contribution |
| :-: | :--- | :--- | :--- |
| 1 | `RAGAVAN R` | `[Register no.]` | Board setup, display, and main menu |
| 2 | `RAJAVARMA J` | `[Register no.]` | Move check, winner check, and computer move |
| 3 | `[Student name 3]` | `293` | Testing, screenshots, report, and GitHub |
