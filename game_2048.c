/*
    NEXON VOID - Game 3: 2048 xs
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4

void initializeBoard(int board[SIZE][SIZE]);
void displayBoard(int board[SIZE][SIZE]);
void addRandomTile(int board[SIZE][SIZE]);
void moveLeft(int board[SIZE][SIZE]);
void moveRight(int board[SIZE][SIZE]);
void moveUp(int board[SIZE][SIZE]);
void moveDown(int board[SIZE][SIZE]);
int checkWin(int board[SIZE][SIZE]);
int checkGameOver(int board[SIZE][SIZE]);
int boardChanged(int oldBoard[SIZE][SIZE], int board[SIZE][SIZE]);
int biggestTile(int board[SIZE][SIZE]);

int main()
{
    int board[SIZE][SIZE];
    int oldBoard[SIZE][SIZE];
    char choice;
    int gameOver = 0;
    int moved;
    int i, j;

    srand(time(0));

    initializeBoard(board);

    addRandomTile(board);
    addRandomTile(board);

    printf("\n========== 2048 GAME ==========\n");

    do
    {
        displayBoard(board);

        printf("\nMove (W=Up, S=Down, A=Left, D=Right, Q=Quit): ");
        scanf(" %c", &choice);

        /* save a copy of the board to check if the move changed anything */
        for(i = 0; i < SIZE; i++)
        {
            for(j = 0; j < SIZE; j++)
            {
                oldBoard[i][j] = board[i][j];
            }
        }

        moved = 1;

        switch(choice)
        {
            case 'a':
            case 'A':
                moveLeft(board);
                break;

            case 'd':
            case 'D':
                moveRight(board);
                break;

            case 'w':
            case 'W':
                moveUp(board);
                break;

            case 's':
            case 'S':
                moveDown(board);
                break;

            case 'q':
            case 'Q':
                printf("\nGame Quit!\n");
                gameOver = 1;
                moved = 0;
                break;

            default:
                printf("\nInvalid choice!\n");
                moved = 0;
        }

        /* new tile only if the board really moved */
        if(gameOver == 0 && moved == 1 && boardChanged(oldBoard, board))
        {
            addRandomTile(board);

            if(checkWin(board))
            {
                displayBoard(board);
                printf("\nCongratulations! You reached 2048!\n");
                gameOver = 1;
            }
            else if(checkGameOver(board))
            {
                displayBoard(board);
                printf("\nGame Over! No more moves available.\n");
                gameOver = 1;
            }
        }

    } while(gameOver == 0);

    printf("Your biggest tile: %d\n", biggestTile(board));

    return 0;
}


void initializeBoard(int board[SIZE][SIZE])
{
    int i, j;

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            board[i][j] = 0;
        }
    }
}


void displayBoard(int board[SIZE][SIZE])
{
    int i, j;

    printf("\n+------+------+------+------+\n");

    for(i = 0; i < SIZE; i++)
    {
        printf("|");

        for(j = 0; j < SIZE; j++)
        {
            if(board[i][j] == 0)
                printf("      |");
            else
                printf("%5d |", board[i][j]);
        }

        printf("\n+------+------+------+------+\n");
    }
}


void addRandomTile(int board[SIZE][SIZE])
{
    int row, col, num;

    do
    {
        row = rand() % 4;
        col = rand() % 4;

    } while(board[row][col] != 0);

    num = (rand() % 2 + 1) * 2;

    board[row][col] = num;
}





void moveLeft(int board[SIZE][SIZE])
{
    int i, j, k;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE - 1; j++)
        {
            if (board[i][j] == 0)
            {
                for (k = j + 1; k < SIZE; k++)
                {
                    if (board[i][k] != 0)
                    {
                        board[i][j] = board[i][k];
                        board[i][k] = 0;
                        break;
                    }
                }
            }
        }

        for (j = 0; j < SIZE - 1; j++)
        {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1])
            {
                board[i][j] = board[i][j] * 2;
                board[i][j + 1] = 0;
            }
        }

        for (j = 0; j < SIZE - 1; j++)
        {
            if (board[i][j] == 0)
            {
                for (k = j + 1; k < SIZE; k++)
                {
                    if (board[i][k] != 0)
                    {
                        board[i][j] = board[i][k];
                        board[i][k] = 0;
                        break;
                    }
                }
            }
        }
    }
}


void moveRight(int board[SIZE][SIZE])
{
    int i, j, k;

    for (i = 0; i < SIZE; i++)
    {
        for (j = SIZE - 1; j > 0; j--)
        {
            if (board[i][j] == 0)
            {
                for (k = j - 1; k >= 0; k--)
                {
                    if (board[i][k] != 0)
                    {
                        board[i][j] = board[i][k];
                        board[i][k] = 0;
                        break;
                    }
                }
            }
        }

        for (j = SIZE - 1; j > 0; j--)
        {
            if (board[i][j] != 0 && board[i][j] == board[i][j - 1])
            {
                board[i][j] = board[i][j] * 2;
                board[i][j - 1] = 0;
            }
        }

        for (j = SIZE - 1; j > 0; j--)
        {
            if (board[i][j] == 0)
            {
                for (k = j - 1; k >= 0; k--)
                {
                    if (board[i][k] != 0)
                    {
                        board[i][j] = board[i][k];
                        board[i][k] = 0;
                        break;
                    }
                }
            }
        }
    }
}


void moveUp(int board[SIZE][SIZE])
{
    int i, j, k;

    for (j = 0; j < SIZE; j++)
    {
        for (i = 0; i < SIZE - 1; i++)
        {
            if (board[i][j] == 0)
            {
                for (k = i + 1; k < SIZE; k++)
                {
                    if (board[k][j] != 0)
                    {
                        board[i][j] = board[k][j];
                        board[k][j] = 0;
                        break;
                    }
                }
            }
        }

        for (i = 0; i < SIZE - 1; i++)
        {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j])
            {
                board[i][j] *= 2;
                board[i + 1][j] = 0;
            }
        }

        for (i = 0; i < SIZE - 1; i++)
        {
            if (board[i][j] == 0)
            {
                for (k = i + 1; k < SIZE; k++)
                {
                    if (board[k][j] != 0)
                    {
                        board[i][j] = board[k][j];
                        board[k][j] = 0;
                        break;
                    }
                }
            }
        }
    }
}


void moveDown(int board[SIZE][SIZE])
{
    int i, j, k;

    for (j = 0; j < SIZE; j++)
    {
        for (i = SIZE - 1; i > 0; i--)
        {
            if (board[i][j] == 0)
            {
                for (k = i - 1; k >= 0; k--)
                {
                    if (board[k][j] != 0)
                    {
                        board[i][j] = board[k][j];
                        board[k][j] = 0;
                        break;
                    }
                }
            }
        }

        for (i = SIZE - 1; i > 0; i--)
        {
            if (board[i][j] != 0 && board[i][j] == board[i - 1][j])
            {
                board[i][j] *= 2;
                board[i - 1][j] = 0;
            }
        }

        for (i = SIZE - 1; i > 0; i--)
        {
            if (board[i][j] == 0)
            {
                for (k = i - 1; k >= 0; k--)
                {
                    if (board[k][j] != 0)
                    {
                        board[i][j] = board[k][j];
                        board[k][j] = 0;
                        break;
                    }
                }
            }
        }
    }
}


int checkWin(int board[SIZE][SIZE])
{
    int i, j;

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            if(board[i][j] >= 2048)
                return 1;
        }
    }

    return 0;
}


int checkGameOver(int board[SIZE][SIZE])
{
    int i, j;

    for(i = 0; i < SIZE; i++)
    {
        for(j = 0; j < SIZE; j++)
        {
            if(board[i][j] == 0)
                return 0;

            if(j < SIZE - 1 && board[i][j] == board[i][j + 1])
                return 0;

            if(i < SIZE - 1 && board[i][j] == board[i + 1][j])
                return 0;
        }
    }

    return 1;
}


int boardChanged(int oldBoard[SIZE][SIZE], int board[SIZE][SIZE])
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (oldBoard[i][j] != board[i][j])
                return 1;
        }
    }

    return 0;
}


int biggestTile(int board[SIZE][SIZE])
{
    int i, j;
    int big = 0;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] > big)
                big = board[i][j];
        }
    }

    return big;
}
