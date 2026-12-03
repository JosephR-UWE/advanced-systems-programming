#include <stdio.h>
#include <stdlib.h>
#include "tictactoe.h"

int main(void)
{
    // Initialise the board with positions 1-9
    char board[9] = {'1','2','3','4','5','6','7','8','9'};

    char current_player = 'X';
    char input[100];
    char *end;
    long position;

    printf("Welcome to TicTacToe!\n");

    // Continue until someone wins or the game draws
    while (1)
    {
        print_board(board);

        printf("Player %c, choose a position (1-9): ", current_player);

        // Read the player's input
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            printf("\nInput ended. Exiting game.\n");
            break;
        }

        // Convert the input into a number
        position = strtol(input, &end, 10);

        // Reject invalid characters or extra input
        while (*end == ' ' || *end == '\t' || *end == '\n')
        {
            end++;
        }

        if (end == input || *end != '\0' || position < 1 || position > 9)
        {
            printf("Invalid input. Choose a number between 1 and 9.\n");
            continue;
        }

        // Reject positions that are already occupied
        if (board[position - 1] == 'X' || board[position - 1] == 'O')
        {
            printf("That position is already taken. Try again.\n");
            continue;
        }

        // Place the player's symbol on the board
        board[position - 1] = current_player;

        // Check whether the current player has won
        if (check_winner(board) != '\0')
        {
            print_board(board);
            printf("Player %c wins!\n", current_player);
            break;
        }

        // Check whether the game is a draw
        if (check_draw(board))
        {
            print_board(board);
            printf("It's a draw!\n");
            break;
        }

        // Switch between X and O
        if (current_player == 'X')
        {
            current_player = 'O';
        }
        else
        {
            current_player = 'X';
        }
    }

    return 0;
}
