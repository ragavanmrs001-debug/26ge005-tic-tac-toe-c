#include <stdio.h>

void initBoard(char board[3][3])
{
    char num = '1';
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            board[r][c] = num;
            num++;
        }
    }
}

void displayBoard(char board[3][3])
{
    int r;
    printf("\n");
    for (r = 0; r < 3; r++) {
        printf("  %c | %c | %c \n", board[r][0], board[r][1], board[r][2]);
        if (r < 2) {
            printf(" ---+---+---\n");
        }
    }
    printf("\n");
}

void showRules(void)
{
    printf("\n===== HOW TO PLAY =====\n");
    printf("1. The board has 9 boxes numbered 1 to 9.\n");
    printf("2. Player 1 uses X and Player 2 (or Computer) uses O.\n");
    printf("3. Take turns entering a box number from 1 to 9.\n");
    printf("4. First player to get 3 marks in a line wins.\n");
    printf("5. If all 9 boxes are filled with no winner, it is a draw.\n");
    printf("=======================\n");
}

void showScoreboard(int xWins, int oWins, int draws)
{
    printf("\n===== SCOREBOARD =====\n");
    printf("Total Games : %d\n", xWins + oWins + draws);
    printf("X Wins      : %d\n", xWins);
    printf("O Wins      : %d\n", oWins);
    printf("Draws       : %d\n", draws);
    printf("======================\n");
}

int isValidMove(char board[3][3], int cell)
{
    int r, c;
    if (cell < 1 || cell > 9) {
        return 0;
    }
    r = (cell - 1) / 3;
    c = (cell - 1) % 3;
    if (board[r][c] == 'X' || board[r][c] == 'O') {
        return 0;
    }
    return 1;
}

void makeMove(char board[3][3], int cell, char mark)
{
    int r = (cell - 1) / 3;
    int c = (cell - 1) % 3;
    board[r][c] = mark;
}

char checkWinner(char board[3][3])
{
    int i;
    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }
    return '\0';
}

int isBoardFull(char board[3][3])
{
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            if (board[r][c] != 'X' && board[r][c] != 'O') {
                return 0;
            }
        }
    }
    return 1;
}

int getComputerMove(char board[3][3])
{
    int i, r, c;
    char saved;

    for (i = 1; i <= 9; i++) {
        if (isValidMove(board, i)) {
            r = (i - 1) / 3;
            c = (i - 1) % 3;
            saved = board[r][c];
            board[r][c] = 'O';
            if (checkWinner(board) == 'O') {
                board[r][c] = saved;
                return i;
            }
            board[r][c] = saved;
        }
    }

    for (i = 1; i <= 9; i++) {
        if (isValidMove(board, i)) {
            r = (i - 1) / 3;
            c = (i - 1) % 3;
            saved = board[r][c];
            board[r][c] = 'X';
            if (checkWinner(board) == 'X') {
                board[r][c] = saved;
                return i;
            }
            board[r][c] = saved;
        }
    }

    if (isValidMove(board, 5)) {
        return 5;
    }

    for (i = 1; i <= 9; i++) {
        if (isValidMove(board, i)) {
            return i;
        }
    }
    return 0;
}

void playGame(int vsComputer, int *xWins, int *oWins, int *draws)
{
    char board[3][3];
    char player = 'X';
    char winner;
    int cell, ch;

    initBoard(board);

    while (1) {
        displayBoard(board);

        if (vsComputer == 1 && player == 'O') {
            cell = getComputerMove(board);
            printf("Computer (O) chooses box: %d\n", cell);
        } else {
            while (1) {
                printf("Player %c, enter box (1-9): ", player);
                if (scanf("%d", &cell) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Please enter a number from 1 to 9.\n");
                    continue;
                }
                if (isValidMove(board, cell)) {
                    break;
                }
                printf("Invalid move. Try another box.\n");
            }
        }

        makeMove(board, cell, player);
        winner = checkWinner(board);

        if (winner == 'X' || winner == 'O') {
            displayBoard(board);
            if (vsComputer == 1 && winner == 'O') {
                printf("Computer (O) wins!\n");
            } else {
                printf("Player %c wins!\n", winner);
            }
            if (winner == 'X') {
                (*xWins)++;
            } else {
                (*oWins)++;
            }
            break;
        }

        if (isBoardFull(board)) {
            displayBoard(board);
            printf("Match ended in a Draw!\n");
            (*draws)++;
            break;
        }

        if (player == 'X') {
            player = 'O';
        } else {
            player = 'X';
        }
    }
}

int main(void)
{
    int choice, ch;
    int xWins = 0, oWins = 0, draws = 0;

    do {
        printf("\n===== TIC-TAC-TOE GAME =====\n");
        printf("1. Player vs Player\n");
        printf("2. Player vs Computer\n");
        printf("3. View Scoreboard\n");
        printf("4. How to Play\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Please enter a number from 1 to 5.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                playGame(0, &xWins, &oWins, &draws);
                break;
            case 2:
                playGame(1, &xWins, &oWins, &draws);
                break;
            case 3:
                showScoreboard(xWins, oWins, draws);
                break;
            case 4:
                showRules();
                break;
            case 5:
                printf("Thank you for playing!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
