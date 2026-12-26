/*
    NEXON VOID - Game 2: TIC TAC TOE
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
int checkWinner(char board[3][3], char symbol);
int checkDraw(char board[3][3]);
int computerMove(char board[3][3]);
void saveResult(int winner, int scoreX, int scoreO, char player1[], char player2[]);

int main()
{
    char board[3][3];
    int position;
    int row, col;
    int moves;
    int winner;
    int playAgain = 1;
    int scoreX = 0;
    int scoreO = 0;
    int mode;
    char player1[20];
    char player2[20];

    srand(time(0));

    printf("=================================\n");
    printf("       TIC TAC TOE GAME\n");
    printf("=================================\n");
    printf("1. Play vs Computer\n");
    printf("2. Two Players\n");
    printf("Enter mode: ");

    while (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
    {
        printf("Invalid choice! Enter 1 or 2: ");

        while (getchar() != '\n');
    }

    if (mode == 1)
    {
        strcpy(player1, "You");
        strcpy(player2, "Computer");
    }
    else
    {
        strcpy(player1, "Player 1");
        strcpy(player2, "Player 2");
    }

    printf("\n%s: X\n", player1);
    printf("%s: O\n", player2);

    while (playAgain == 1)
    {
        initializeBoard(board);

        moves = 0;
        winner = 0;

        printf("\nNew Game Started!\n");

        while (winner == 0 && moves < 9)
        {
            displayBoard(board);

            char symbol;

            if (moves % 2 == 0)
            {
                symbol = 'X';
                printf("\n%s (X), enter position (1-9): ", player1);
            }
            else
            {
                symbol = 'O';

                if (mode == 1)
                {
                    position = computerMove(board);
                    row = (position - 1) / 3;
                    col = (position - 1) % 3;
                    printf("\nComputer (O) chose position %d\n", position);
                    Sleep(700);
                }
                else
                {
                    printf("\n%s (O), enter position (1-9): ", player2);
                }
            }

            if (symbol == 'X' || mode == 2)
            {
                while (1)
                {
                    if (scanf("%d", &position) != 1)
                    {
                        printf("Invalid input! Enter a number: ");

                        while (getchar() != '\n');

                        continue;
                    }

                    if (position < 1 || position > 9)
                    {
                        printf("Invalid position! Enter 1-9: ");
                        continue;
                    }

                    row = (position - 1) / 3;
                    col = (position - 1) % 3;

                    if (board[row][col] == 'X' ||
                        board[row][col] == 'O')
                    {
                        printf("Position already occupied! Try again: ");
                        continue;
                    }
                    break;
                }
            }

            board[row][col] = symbol;
            moves++;

            if (checkWinner(board, symbol))
            {
                winner = (symbol == 'X') ? 1 : 2;
            }
        }

        displayBoard(board);

        if (winner == 1)
        {
            printf("\nCongratulations! %s (X) Wins!\n", player1);
            scoreX++;
        }
        else if (winner == 2)
        {
            if (mode == 1)
                printf("\nComputer (O) Wins! Try again.\n");
            else
                printf("\nCongratulations! %s (O) Wins!\n", player2);

            scoreO++;
        }
        else
        {
            printf("\nGame Draw!\n");
        }

        printf("\n========== SCOREBOARD ==========\n");
        printf("%s (X): %d\n", player1, scoreX);
        printf("%s (O): %d\n", player2, scoreO);
        printf("================================\n");

        saveResult(winner, scoreX, scoreO, player1, player2);

        printf("\nDo you want to play again?\n");
        printf("Enter 1 for Yes or 0 for No: ");

        while (scanf("%d", &playAgain) != 1 ||
               (playAgain != 0 && playAgain != 1))
        {
            printf("Invalid choice! Enter 1 or 0: ");

            while (getchar() != '\n');
        }
    }
    printf("\nThank you for playing Tic Tac Toe!\n");
    printf("Final Score:\n");
    printf("%s (X): %d\n", player1, scoreX);
    printf("%s (O): %d\n", player2, scoreO);

    return 0;
}
void initializeBoard(char board[3][3])
{
    int i, j;
    char number = '1';

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            board[i][j] = number;
            number++;
        }
    }
}

void displayBoard(char board[3][3])
{
    int i, j;

    printf("\n");

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("  %c  ", board[i][j]);

            if (j < 2)
            {
                printf("|");
            }
        }
        printf("\n");

        if (i < 2)
        {
            printf("-------------------\n");
        }
    }
}

int checkWinner(char board[3][3], char symbol)
{
    int i;

    for (i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
        {
            return 1;
        }
    }

    for (i = 0; i < 3; i++)
    {
        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
        {
            return 1;
        }
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
    {
        return 1;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
    {
        return 1;
    }
    return 0;
}

int checkDraw(char board[3][3])
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
            {
                return 0;
            }
        }
    }
    return 1;
}

int computerMove(char board[3][3])
{
    int emptyPositions[9];
    int count = 0;
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (board[i][j] != 'X' && board[i][j] != 'O')
            {
                emptyPositions[count] = i * 3 + j + 1;
                count++;
            }
        }
    }

    return emptyPositions[rand() % count];
}

void saveResult(int winner, int scoreX, int scoreO, char player1[], char player2[])
{
    FILE *fp;

    fp = fopen("tic_tac_toe_results.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to save game result!\n");
        return;
    }

    if (winner == 1)
    {
        fprintf(fp, "%s (X) won the game.\n", player1);
    }
    else if (winner == 2)
    {
        fprintf(fp, "%s (O) won the game.\n", player2);
    }
    else
    {
        fprintf(fp, "The game ended in a draw.\n");
    }

    fprintf(fp, "%s Score: %d\n", player1, scoreX);
    fprintf(fp, "%s Score: %d\n", player2, scoreO);
    fprintf(fp, "-----------------------------\n");

    fclose(fp);
}
