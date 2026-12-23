/*
 * game.c - Core game logic for Tic-Tac-Toe using 2D arrays and functions
 * Concepts: 2D character arrays, modular functions, pointers to structures,
 *           loops, conditional statements, and input validation.
 */
#include <stdio.h>
#include "tic_tac_toe.h"

/* Clear remaining characters up to newline to prevent infinite scanf loops */
static void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* Safely read an integer from stdin; returns 1 on success, 0 on EOF */
int readIntInput(const char *prompt, int *outValue)
{
    int status;
    while (1) {
        printf("%s", prompt);
        status = scanf("%d", outValue);
        if (status == 1) {
            clearInputBuffer();
            return 1;
        }
        if (status == EOF) {
            return 0;
        }
        clearInputBuffer();
        printf("Invalid input. Please enter a numeric value.\n");
    }
}

/* Populate the 3x3 board with cell numbers '1' through '9' */
void initBoard(char board[BOARD_SIZE][BOARD_SIZE])
{
    char label = '1';
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            board[r][c] = label++;
        }
    }
}

/* Print the current 3x3 board in a formatted grid */
void displayBoard(const char board[BOARD_SIZE][BOARD_SIZE])
{
    printf("\n");
    for (int r = 0; r < BOARD_SIZE; r++) {
        printf("  %c | %c | %c \n", board[r][0], board[r][1], board[r][2]);
        if (r < BOARD_SIZE - 1) {
            printf(" ---+---+---\n");
        }
    }
    printf("\n");
}

/* Display game instructions and cell numbering */
void displayRules(void)
{
    printf("\n============= HOW TO PLAY =============\n");
    printf("1. The board is a 3x3 grid numbered 1 to 9.\n");
    printf("2. Player 1 uses 'X' and Player 2 (or Computer) uses 'O'.\n");
    printf("3. Players take turns entering a cell number (1-9).\n");
    printf("4. First player to align 3 marks in a row, column,\n");
    printf("   or diagonal wins the round.\n");
    printf("5. If all 9 cells are filled with no winner, it is a draw.\n");
    printf("=======================================\n");
}

/* Print cumulative session statistics using a pointer to GameStats */
void displayScoreboard(const GameStats *stats)
{
    printf("\n============= SCOREBOARD ==============\n");
    printf("Total Games Played : %d\n", stats->gamesPlayed);
    printf("Player X Wins      : %d\n", stats->xWins);
    printf("Player O Wins      : %d\n", stats->oWins);
    printf("Draws              : %d\n", stats->draws);
    printf("=======================================\n");
}

/* Return 1 if cell is within 1..9 and not yet occupied by 'X' or 'O' */
int isValidMove(const char board[BOARD_SIZE][BOARD_SIZE], int cell)
{
    if (cell < 1 || cell > TOTAL_CELLS) {
        return 0;
    }
    int r = (cell - 1) / BOARD_SIZE;
    int c = (cell - 1) % BOARD_SIZE;
    return (board[r][c] != 'X' && board[r][c] != 'O');
}

/* Place mark ('X' or 'O') at the given 1-based cell position */
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int cell, char mark)
{
    int r = (cell - 1) / BOARD_SIZE;
    int c = (cell - 1) % BOARD_SIZE;
    board[r][c] = mark;
}

/* Return 'X' or 'O' if a winning line exists, otherwise '\0' */
char checkWinner(const char board[BOARD_SIZE][BOARD_SIZE])
{
    /* Check rows and columns */
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    /* Check main and anti-diagonals */
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return '\0';
}

/* Return 1 if every cell is occupied by 'X' or 'O', else 0 */
int isBoardFull(const char board[BOARD_SIZE][BOARD_SIZE])
{
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                return 0;
            }
        }
    }
    return 1;
}

/* Helper: return a cell (1..9) that gives `mark` an immediate win, or 0 */
static int findWinningCell(char board[BOARD_SIZE][BOARD_SIZE], char mark)
{
    for (int cell = 1; cell <= TOTAL_CELLS; cell++) {
        if (isValidMove(board, cell)) {
            int r = (cell - 1) / BOARD_SIZE;
            int c = (cell - 1) % BOARD_SIZE;
            char saved = board[r][c];
            board[r][c] = mark;
            char winner = checkWinner(board);
            board[r][c] = saved;
            if (winner == mark) {
                return cell;
            }
        }
    }
    return 0;
}

/*
 * Choose a strategic move for the computer:
 *   1. Win immediately if possible
 *   2. Block the human player's winning move
 *   3. Take the center (5), then a corner (1, 3, 7, 9), then any open cell
 */
int getComputerMove(char board[BOARD_SIZE][BOARD_SIZE], char aiMark, char humanMark)
{
    const int priorityCells[TOTAL_CELLS] = {5, 1, 3, 7, 9, 2, 4, 6, 8};

    int move = findWinningCell(board, aiMark);
    if (move != 0) {
        return move;
    }

    move = findWinningCell(board, humanMark);
    if (move != 0) {
        return move;
    }

    for (int i = 0; i < TOTAL_CELLS; i++) {
        if (isValidMove(board, priorityCells[i])) {
            return priorityCells[i];
        }
    }

    return 0;
}

/* Run one complete match (vsComputer = 0 for PvP, 1 for PvC) and update stats */
void playMatch(int vsComputer, GameStats *stats)
{
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer = 'X';
    char winner = '\0';
    int cell = 0;

    initBoard(board);
    printf("\n--- New Match (%s) ---\n",
           vsComputer ? "Player X vs Computer O" : "Player X vs Player O");

    while (1) {
        displayBoard(board);

        if (vsComputer && currentPlayer == 'O') {
            cell = getComputerMove(board, 'O', 'X');
            printf("Computer (O) chooses cell: %d\n", cell);
        } else {
            char prompt[48];
            snprintf(prompt, sizeof(prompt),
                     "Player %c, enter cell (1-9): ", currentPlayer);
            while (1) {
                if (!readIntInput(prompt, &cell)) {
                    printf("\nInput ended. Returning to menu.\n");
                    return;
                }
                if (isValidMove(board, cell)) {
                    break;
                }
                printf("Invalid move. Cell must be 1-9 and unoccupied.\n");
            }
        }

        makeMove(board, cell, currentPlayer);
        winner = checkWinner(board);

        if (winner != '\0') {
            displayBoard(board);
            if (vsComputer && winner == 'O') {
                printf("Result: Computer (O) wins the match!\n");
            } else {
                printf("Result: Player %c wins the match!\n", winner);
            }
            stats->gamesPlayed++;
            if (winner == 'X') {
                stats->xWins++;
            } else {
                stats->oWins++;
            }
            break;
        }

        if (isBoardFull(board)) {
            displayBoard(board);
            printf("Result: Match ended in a Draw!\n");
            stats->gamesPlayed++;
            stats->draws++;
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}
