/*
    NEXON VOID - Game 1: SNAKE
    Made by: Muhammad Zakwan (Team Leader) & Abdullah

    Controls: W A S D (or arrow keys) to move, Q to quit
    Eat the food (@) to grow. s
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 30
#define HEIGHT 15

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

int playSnake();
void placeFood(struct Position *food, struct Position snake[], int length);
void drawSnake(struct Position snake[], int length, struct Position food, int score);
void gotoxy(int x, int y);
void saveScore(int score, int highScore);

int main()
{
    int score;
    int highScore = 0;
    int playAgain = 1;

    srand(time(0));

    while (playAgain == 1)
    {
        score = playSnake();

        if (score > highScore)
        {
            highScore = score;
            printf("New High Score!\n");
        }

        printf("\n========== SCOREBOARD ==========\n");
        printf("Your Score : %d\n", score);
        printf("High Score : %d\n", highScore);
        printf("================================\n");

        saveScore(score, highScore);

        while (_kbhit())
        {
            _getch();
        }

        printf("\nDo you want to play again?\n");
        printf("Enter 1 for Yes or 0 for No: ");

        while (scanf("%d", &playAgain) != 1 ||
               (playAgain != 0 && playAgain != 1))
        {
            printf("Invalid choice! Enter 1 or 0: ");

            while (getchar() != '\n');
        }
    }

    printf("\nThank you for playing Snake!\n");
    printf("High Score: %d\n", highScore);

    return 0;
}

int playSnake()
{
    struct Position snake[WIDTH * HEIGHT];
    struct Position food;
    struct Position head;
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

    return score;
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

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void saveScore(int score, int highScore)
{
    FILE *fp;

    fp = fopen("snake_results.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to save game result!\n");
        return;
    }

    fprintf(fp, "Score: %d\n", score);
    fprintf(fp, "High Score: %d\n", highScore);
    fprintf(fp, "-----------------------------\n");

    fclose(fp);
}
