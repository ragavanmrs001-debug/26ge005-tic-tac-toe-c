#ifndef TIC_TAC_TOE_H
#define TIC_TAC_TOE_H

#define BOARD_SIZE 3
#define TOTAL_CELLS (BOARD_SIZE * BOARD_SIZE)

/* Stores cumulative match statistics for the current session */
typedef struct {
    int gamesPlayed;
    int xWins;
    int oWins;
    int draws;
} GameStats;

/* Board setup and display */
void initBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void displayBoard(const char board[BOARD_SIZE][BOARD_SIZE]);
void displayRules(void);
void displayScoreboard(const GameStats *stats);

/* Move validation and placement */
int isValidMove(const char board[BOARD_SIZE][BOARD_SIZE], int cell);
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int cell, char mark);

/* Game state checks */
char checkWinner(const char board[BOARD_SIZE][BOARD_SIZE]);
int isBoardFull(const char board[BOARD_SIZE][BOARD_SIZE]);

/* Computer player and match control */
int getComputerMove(char board[BOARD_SIZE][BOARD_SIZE], char aiMark, char humanMark);
int readIntInput(const char *prompt, int *outValue);
void playMatch(int vsComputer, GameStats *stats);

#endif /* TIC_TAC_TOE_H */
