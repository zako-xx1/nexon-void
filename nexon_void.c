/*
    NEXON VOID - Game Hub Project
    Programming Fundamentals (C Language)

    Games:
    1. Snake        
    2. Tic Tac Toe  vs Computer or 2 Players)
    3. 2048         
    4. Exit

   

    Team Leader: Muhammad Zakwan
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define SIZE 4
#define WIDTH 30
#define HEIGHT 15
#define MAX_RECORDS 10

enum Games
{
    SNAKE = 1,
    TICTACTOE = 2,
    GAME2048 = 3,
    EXIT = 4
};

enum Direction
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct Position
{
    int x;
    int y;
};

union Result
{
    int score;
    char winner;
    int bestTile;
};

struct Record
{
    int game;
    char player[20];
    union Result result;
};

struct Record records[MAX_RECORDS];
int totalRecords = 0;

void showMenu();
void showRecords();
void addRecord(int game, const char player[], union Result result);
void showThankYou();
void gotoxy(int x, int y);

void playSnake();
void placeFood(struct Position *food, struct Position snake[], int length);
void drawSnake(struct Position snake[], int length, struct Position food, int score);

void playTicTacToe();
void initializeTicBoard(char board[3][3]);
void displayTicBoard(char board[3][3]);
int checkWinner(char board[3][3], char symbol);
int checkDraw(char board[3][3]);
int computerMove(char board[3][3]);

void play2048();
void initialize2048Board(int board[SIZE][SIZE]);
void display2048Board(int board[SIZE][SIZE]);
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
    int choice;

    srand(time(0));

    do
    {
        showMenu();

        while (scanf("%d", &choice) != 1 || choice < 1 || choice > 4)
        {
            printf("Invalid choice! Enter 1-4: ");

            while (getchar() != '\n');
        }

        switch (choice)
        {
            case SNAKE:
                playSnake();
                break;

            case TICTACTOE:
                playTicTacToe();
                break;

            case GAME2048:
                play2048();
                break;

            case EXIT:
                showThankYou();
                break;
        }

    } while (choice != EXIT);

    return 0;
}

/* ===================== HUB FUNCTIONS =====================
   Menu, results and thank you screen
   Made by: Muhammad Zakwan (Leader) - merged all games here
*/

void showMenu()
{
    system("cls");

    printf("=================================\n");
    printf("           NEXON VOID\n");
    printf("         ( GAME HUB )\n");
    printf("=================================\n");

    showRecords();

    printf("\n1. Snake\n");
    printf("2. Tic Tac Toe\n");
    printf("3. 2048\n");
    printf("4. Exit\n");
    printf("\nEnter your choice: ");
}

void showRecords()
{
    int i;

    printf("\n--------- LAST RESULTS ---------\n");

    if (totalRecords == 0)
    {
        printf("No game played yet.\n");
    }

    for (i = 0; i < totalRecords; i++)
    {
        if (records[i].game == SNAKE)
        {
            printf("%d. Snake       - %s - Score: %d\n", i + 1, records[i].player, records[i].result.score);
        }
        else if (records[i].game == TICTACTOE)
        {
            if (records[i].result.winner == 'D')
                printf("%d. Tic Tac Toe - Draw\n", i + 1);
            else
                printf("%d. Tic Tac Toe - %s (%c) won\n", i + 1, records[i].player, records[i].result.winner);
        }
        else if (records[i].game == GAME2048)
        {
            printf("%d. 2048        - %s - Best Tile: %d\n", i + 1, records[i].player, records[i].result.bestTile);
        }
    }

    printf("--------------------------------\n");
}

void addRecord(int game, const char player[], union Result result)
{
    int i;
    FILE *fp;

    if (totalRecords == MAX_RECORDS)
    {
        for (i = 1; i < MAX_RECORDS; i++)
        {
            records[i - 1] = records[i];
        }
        totalRecords--;
    }

    records[totalRecords].game = game;
    strcpy(records[totalRecords].player, player);
    records[totalRecords].result = result;
    totalRecords++;

    fp = fopen("nexon_void_results.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to save game result!\n");
        return;
    }

    if (game == SNAKE)
    {
        fprintf(fp, "Snake: %s scored %d\n", player, result.score);
    }
    else if (game == TICTACTOE)
    {
        if (result.winner == 'D')
            fprintf(fp, "Tic Tac Toe: The game ended in a draw.\n");
        else
            fprintf(fp, "Tic Tac Toe: %s (%c) won the game.\n", player, result.winner);
    }
    else if (game == GAME2048)
    {
        fprintf(fp, "2048: %s reached tile %d\n", player, result.bestTile);
    }

    fclose(fp);
}

void showThankYou()
{
    system("cls");

    printf("=================================\n");
    printf("   THANK YOU FOR PLAYING\n");
    printf("         NEXON VOID\n");
    printf("=================================\n");
    printf("\nGames played: %d\n", totalRecords);
    printf("Results saved in nexon_void_results.txt\n");
    printf("\nTeam Leader: Muhammad Zakwan\n");
    printf("\nSee you again. Goodbye!\n");
    printf("=================================\n");
}

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

/* ===================== SNAKE =====================
   Made by: Muhammad Zakwan & Abdullah
   (main() of snake.c became playSnake())
*/

void playSnake()
{
    struct Position snake[WIDTH * HEIGHT];
    struct Position food;
    struct Position head;
    union Result result;
    int length = 3;
    int direction = RIGHT;
    int score = 0;
    int speed = 150;
    int gameOver = 0;
    int key;
    int i;

    for (i = 0; i < length; i++)
    {
        snake[i].x = WIDTH / 2 - i;
        snake[i].y = HEIGHT / 2;
    }

    placeFood(&food, snake, length);

    system("cls");

    while (gameOver == 0)
    {
        drawSnake(snake, length, food, score);

        if (_kbhit())
        {
            key = _getch();

            if (key == 0 || key == 224)
            {
                key = _getch();

                if (key == 72) key = 'w';
                else if (key == 80) key = 's';
                else if (key == 75) key = 'a';
                else if (key == 77) key = 'd';
            }

            if ((key == 'w' || key == 'W') && direction != DOWN)
                direction = UP;
            else if ((key == 's' || key == 'S') && direction != UP)
                direction = DOWN;
            else if ((key == 'a' || key == 'A') && direction != RIGHT)
                direction = LEFT;
            else if ((key == 'd' || key == 'D') && direction != LEFT)
                direction = RIGHT;
            else if (key == 'q' || key == 'Q')
                gameOver = 1;
        }

        if (gameOver == 1)
        {
            break;
        }

        head = snake[0];

        if (direction == UP)
            head.y--;
        else if (direction == DOWN)
            head.y++;
        else if (direction == LEFT)
            head.x--;
        else if (direction == RIGHT)
            head.x++;

        if (head.x < 0 || head.x >= WIDTH || head.y < 0 || head.y >= HEIGHT)
        {
            gameOver = 1;
            break;
        }

        for (i = 0; i < length; i++)
        {
            if (snake[i].x == head.x && snake[i].y == head.y)
            {
                gameOver = 1;
            }
        }

        if (gameOver == 1)
        {
            break;
        }

        for (i = length; i > 0; i--)
        {
            snake[i] = snake[i - 1];
        }
        snake[0] = head;

        if (head.x == food.x && head.y == food.y)
        {
            score++;
            length++;

            if (speed > 60)
            {
                speed = speed - 5;
            }

            placeFood(&food, snake, length);
        }

        Sleep(speed);
    }

    drawSnake(snake, length, food, score);
    printf("\nGame Over! Your score is %d\n", score);

    result.score = score;
    addRecord(SNAKE, "Player", result);

    printf("\n");
    system("pause");
}

void placeFood(struct Position *food, struct Position snake[], int length)
{
    int i;
    int onSnake;

    do
    {
        food->x = rand() % WIDTH;
        food->y = rand() % HEIGHT;
        onSnake = 0;

        for (i = 0; i < length; i++)
        {
            if (snake[i].x == food->x && snake[i].y == food->y)
            {
                onSnake = 1;
            }
        }

    } while (onSnake == 1);
}

void drawSnake(struct Position snake[], int length, struct Position food, int score)
{
    char screen[HEIGHT][WIDTH];
    int i, j;

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            screen[i][j] = ' ';
        }
    }

    screen[food.y][food.x] = '@';

    for (i = 1; i < length; i++)
    {
        screen[snake[i].y][snake[i].x] = 'o';
    }
    screen[snake[0].y][snake[0].x] = 'O';

    gotoxy(0, 0);

    printf("========== SNAKE ==========\n");
    printf("Score: %d   (W A S D to move, Q to quit)\n", score);

    printf("+");
    for (j = 0; j < WIDTH; j++)
        printf("-");
    printf("+\n");

    for (i = 0; i < HEIGHT; i++)
    {
        printf("|");

        for (j = 0; j < WIDTH; j++)
        {
            printf("%c", screen[i][j]);
        }

        printf("|\n");
    }

    printf("+");
    for (j = 0; j < WIDTH; j++)
        printf("-");
    printf("+\n");
}

/* ===================== TIC TAC TOE =====================
   Made by: Bilal & Talha
   (main() of tic_tac_toe.c became playTicTacToe(),
    initializeBoard -> initializeTicBoard, displayBoard -> displayTicBoard
    because 2048 also had functions with the same names)
*/

void playTicTacToe()
{
    char board[3][3];
    char symbol;
    char player1[20];
    char player2[20];
    int position;
    int row, col;
    int moves;
    int winner;
    int mode;
    int playAgain = 1;
    int scoreX = 0;
    int scoreO = 0;
    union Result result;

    system("cls");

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
        initializeTicBoard(board);

        moves = 0;
        winner = 0;

        printf("\nNew Game Started!\n");

        while (winner == 0 && moves < 9)
        {
            displayTicBoard(board);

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

        displayTicBoard(board);

        if (winner == 1)
        {
            printf("\nCongratulations! %s (X) Wins!\n", player1);
            scoreX++;
            result.winner = 'X';
            addRecord(TICTACTOE, player1, result);
        }
        else if (winner == 2)
        {
            if (mode == 1)
                printf("\nComputer (O) Wins! Try again.\n");
            else
                printf("\nCongratulations! %s (O) Wins!\n", player2);

            scoreO++;
            result.winner = 'O';
            addRecord(TICTACTOE, player2, result);
        }
        else
        {
            printf("\nGame Draw!\n");
            result.winner = 'D';
            addRecord(TICTACTOE, "Both", result);
        }

        printf("\n========== SCOREBOARD ==========\n");
        printf("%s (X): %d\n", player1, scoreX);
        printf("%s (O): %d\n", player2, scoreO);
        printf("================================\n");

        printf("\nDo you want to play again?\n");
        printf("Enter 1 for Yes or 0 for No: ");

        while (scanf("%d", &playAgain) != 1 ||
               (playAgain != 0 && playAgain != 1))
        {
            printf("Invalid choice! Enter 1 or 0: ");

            while (getchar() != '\n');
        }
    }

    printf("\nFinal Score:\n");
    printf("%s (X): %d\n", player1, scoreX);
    printf("%s (O): %d\n", player2, scoreO);
    printf("\n");
    system("pause");
}

void initializeTicBoard(char board[3][3])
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

void displayTicBoard(char board[3][3])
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
            printf("-----------------\n");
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

/* ===================== 2048 =====================
   Made by: Usman & Elaf
   (main() of game_2048.c became play2048(),
    initializeBoard -> initialize2048Board, displayBoard -> display2048Board)
*/

void play2048()
{
    int board[SIZE][SIZE];
    int oldBoard[SIZE][SIZE];
    char choice;
    int gameOver = 0;
    int moved;
    int i, j;
    union Result result;

    initialize2048Board(board);

    addRandomTile(board);
    addRandomTile(board);

    do
    {
        display2048Board(board);

        printf("\nMove (W=Up, S=Down, A=Left, D=Right, Q=Quit): ");
        scanf(" %c", &choice);

        for (i = 0; i < SIZE; i++)
        {
            for (j = 0; j < SIZE; j++)
            {
                oldBoard[i][j] = board[i][j];
            }
        }

        moved = 1;

        switch (choice)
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

        if (gameOver == 0 && moved == 1 && boardChanged(oldBoard, board))
        {
            addRandomTile(board);

            if (checkWin(board))
            {
                display2048Board(board);
                printf("\nCongratulations! You reached 2048!\n");
                gameOver = 1;
            }
            else if (checkGameOver(board))
            {
                display2048Board(board);
                printf("\nGame Over! No more moves available.\n");
                gameOver = 1;
            }
        }

    } while (gameOver == 0);

    printf("Your biggest tile: %d\n", biggestTile(board));

    result.bestTile = biggestTile(board);
    addRecord(GAME2048, "Player", result);

    printf("\n");
    system("pause");
}

void initialize2048Board(int board[SIZE][SIZE])
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            board[i][j] = 0;
        }
    }
}

void display2048Board(int board[SIZE][SIZE])
{
    int i, j;

    system("cls");

    printf("========== 2048 GAME ==========\n");
    printf("\n+------+------+------+------+\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("|");

        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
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

    } while (board[row][col] != 0);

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

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] >= 2048)
                return 1;
        }
    }

    return 0;
}

int checkGameOver(int board[SIZE][SIZE])
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] == 0)
                return 0;

            if (j < SIZE - 1 && board[i][j] == board[i][j + 1])
                return 0;

            if (i < SIZE - 1 && board[i][j] == board[i + 1][j])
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
