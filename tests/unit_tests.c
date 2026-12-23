#include <assert.h>
#include <stdio.h>
#include "../src/tic_tac_toe.h"

static void test_init_and_validity(void)
{
    char board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);

    assert(board[0][0] == '1');
    assert(board[1][1] == '5');
    assert(board[2][2] == '9');
    assert(isValidMove(board, 1) == 1);
    assert(isValidMove(board, 9) == 1);
    assert(isValidMove(board, 0) == 0);
    assert(isValidMove(board, 10) == 0);
    assert(isBoardFull(board) == 0);
    assert(checkWinner(board) == '\0');

    makeMove(board, 5, 'X');
    assert(board[1][1] == 'X');
    assert(isValidMove(board, 5) == 0);
}

static void test_win_conditions(void)
{
    char board[BOARD_SIZE][BOARD_SIZE];

    /* Row win */
    initBoard(board);
    makeMove(board, 1, 'X');
    makeMove(board, 2, 'X');
    makeMove(board, 3, 'X');
    assert(checkWinner(board) == 'X');

    /* Column win */
    initBoard(board);
    makeMove(board, 2, 'O');
    makeMove(board, 5, 'O');
    makeMove(board, 8, 'O');
    assert(checkWinner(board) == 'O');

    /* Anti-diagonal win */
    initBoard(board);
    makeMove(board, 3, 'X');
    makeMove(board, 5, 'X');
    makeMove(board, 7, 'X');
    assert(checkWinner(board) == 'X');
}

static void test_draw_and_ai_logic(void)
{
    char board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);

    /* AI should block human ('X') winning on cell 3 */
    makeMove(board, 1, 'X');
    makeMove(board, 2, 'X');
    makeMove(board, 5, 'O');
    assert(getComputerMove(board, 'O', 'X') == 3);

    /* AI should take immediate win (cell 6) over blocking human (cell 3) */
    makeMove(board, 4, 'O');
    assert(getComputerMove(board, 'O', 'X') == 6);

    /* Full board draw check: X O X / X O O / O X X */
    char drawBoard[BOARD_SIZE][BOARD_SIZE] = {
        {'X', 'O', 'X'},
        {'X', 'O', 'O'},
        {'O', 'X', 'X'}
    };
    assert(isBoardFull(drawBoard) == 1);
    assert(checkWinner(drawBoard) == '\0');
}

int main(void)
{
    test_init_and_validity();
    test_win_conditions();
    test_draw_and_ai_logic();
    printf("All unit tests passed successfully.\n");
    return 0;
}
