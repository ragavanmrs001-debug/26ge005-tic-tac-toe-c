/*
 * main.c - Menu-driven entry point for the Tic-Tac-Toe Mini Project
 * Course: 26GE005 Problem Solving Using C
 */
#include <stdio.h>
#include "tic_tac_toe.h"

int main(void)
{
    GameStats stats = {0, 0, 0, 0};
    int choice = 0;

    do {
        printf("\n===== TIC-TAC-TOE GAME (C MINI PROJECT) =====\n");
        printf("1. Play: Player vs Player\n");
        printf("2. Play: Player vs Computer\n");
        printf("3. View Scoreboard\n");
        printf("4. How to Play\n");
        printf("5. Exit\n");

        if (!readIntInput("Enter your choice (1-5): ", &choice)) {
            printf("\nExiting program.\n");
            break;
        }

        switch (choice) {
            case 1:
                playMatch(0, &stats);
                break;
            case 2:
                playMatch(1, &stats);
                break;
            case 3:
                displayScoreboard(&stats);
                break;
            case 4:
                displayRules();
                break;
            case 5:
                printf("Thank you for playing Tic-Tac-Toe!\n");
                break;
            default:
                printf("Invalid choice. Please select 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}
