#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <mmsystem.h>

#define WIDTH 29
#define HEIGHT 15

int gameOver, score;
int pacX, pacY;
int ghostX, ghostY;
int lives;
int ghostMoveCounter;
int gameWon;



char maze[HEIGHT][WIDTH + 1] =
{
    "#############################",
    "#...........................#",
    "#.######.###########.######.#",
    "#......#......#......#......#",
    "#.#####..###########..#####.#",
    "#......#.............#......#",
    "######.#####.....#####.######",
    "#...........................#",
    "#.######.#####.#####.######.#",
    "#......#.............#......#",
    "#.#####..###########..#####.#",
    "#......#......#......#......#",
    "#.######.###########.######.#",
    "#...........................#",
    "#############################"
};


void setup()
{
    gameOver = 0;
    score = 0;
    lives = 3;
    ghostMoveCounter = 0;
    gameWon = 0;
    pacX = 1;
    pacY = 1;

    ghostX = WIDTH - 2;
    ghostY = HEIGHT - 2;
}

void draw()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = {0,0};
    SetConsoleCursorPosition(hOut, coord);


    for(int i = 0; i < HEIGHT; i++)
    {
        for ( int j = 0; j< WIDTH; j++)
        {
            if (i == pacY && j == pacX)
            {
                SetConsoleTextAttribute(hOut, 14);
                printf("ᗧ");
            }
            else if (i == ghostY && j == ghostX)
            { 
                SetConsoleTextAttribute(hOut, 12);
                printf("☻");
            }
            else if (maze[i][j] == '#')
            {
                SetConsoleTextAttribute(hOut, 9);
                printf("#");
            }
            else
            {
                SetConsoleTextAttribute(hOut, 15);
                printf("%c", maze[i][j]);
            }
        }
        SetConsoleTextAttribute(hOut, 11);
        printf("\n");
    }
    int foodLeft = 0;

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (maze[i][j] == '.')
               foodLeft++;
        }
    }

    SetConsoleTextAttribute(hOut, 14);
    printf("\n========== PAC-MAN ==========\n");

    SetConsoleTextAttribute(hOut, 11);
    printf(" SCORE: %-6d  FOOD: %-4d\n", score, foodLeft);

    SetConsoleTextAttribute(hOut, 12);
    printf(" LIVES: ");

    for (int i = 0; i < 3; i++)
    {
        if (i < lives)
            printf("<3 ");
        else
            printf("   ");
    };

    SetConsoleTextAttribute(hOut, 15);
    printf("\n============================\n");
    printf(" CONTROLS: W A S D | M: EXIT\n");

}

void input()
{
    int newX = pacX;
    int newY = pacY;

    if (GetAsyncKeyState('W') & 0x8000)
        newY--;
    else if (GetAsyncKeyState('S') & 0x8000)
        newY++;
    else if (GetAsyncKeyState('A') & 0x8000)
        newX--;
    else if (GetAsyncKeyState('D') & 0x8000)
        newX++;
    else if (GetAsyncKeyState('M') & 0x8000)
        gameOver = 1;
    
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze[newY][newX] != '#')
    {
        pacX = newX;
        pacY = newY;
    }    
}

void checkCollision()
{
    if (pacX == ghostX && pacY == ghostY)
    {
        lives--;

        if (lives <= 0)
        {
            gameOver = 1;
            PlaySound(TEXT("death.wav"), NULL, SND_FILENAME | SND_SYNC);
        }
        else
        {
            PlaySound(TEXT("intermission.wav"), NULL, SND_FILENAME | SND_ASYNC);
            
            pacX = 1;
            pacY = 1;

            ghostX = WIDTH -2;
            ghostY = HEIGHT -2;

            ghostMoveCounter = 0;
        }
    }
}

void logic()
{

    checkCollision();

    if (gameOver)
        return;

    if (maze[pacY][pacX] == '.')
    {
        score += 10;
        maze[pacY][pacX] = ' ';

        PlaySound(TEXT("munch.wav"), NULL, SND_FILENAME | SND_ASYNC);

        int foodLeft = 0;

        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                if (maze[i][j] == '.')
                    foodLeft++;
            }
        }

        if (foodLeft == 0)
        {
            gameWon = 1;
            gameOver = 1;
        }
    }

    ghostMoveCounter++;

    if (ghostMoveCounter >= 2)
    {
        ghostMoveCounter = 0;

        int newGX = ghostX;
        int newGY = ghostY;

        if (pacX < ghostX) newGX--;
        else if (pacX > ghostX) newGX++;
        else if (pacY < ghostY) newGY--;
        else if (pacY > ghostY) newGY++;

        if (newGX >= 0 && newGX < WIDTH && newGY >= 0 && newGY < HEIGHT && maze[newGY][newGX] != '#')
        {
            ghostX = newGX;
            ghostY = newGY;
        }

        checkCollision();

        if (gameOver)
            return;
    }

    

}

void titleScreen()
{
    system("cls");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(hOut, 14);
    printf("\n\n");
    printf("       P A C - M A N\n");

    SetConsoleTextAttribute(hOut, 9);
    printf("\n");
    printf("    =====================\n");

    SetConsoleTextAttribute(hOut, 15);
    printf("\n");
    printf("       COLLECT THE DOTS\n");
    printf("       AVOID THE GHOST\n");

    SetConsoleTextAttribute(hOut, 11);
    printf("\n\n");
    printf("     PRESS ANY KEY TO START");

    _getch();

    system("cls");


}

void gameOverScreen()
{
    system("cls");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(hOut, 14);
    printf("\n\n");
    printf("          P A C - M A N\n");

    SetConsoleTextAttribute(hOut, 12);
    printf("\n");
    printf("          G A M E  O V E R\n");

    SetConsoleTextAttribute(hOut, 11);
    printf("\n\n");
    printf("          FINAL SCORE: %d\n", score);

    SetConsoleTextAttribute(hOut, 15);
    printf("\n\n");
    printf("          THANKS FOR PLAYING!\n");
    printf("\n");

    _getch();
}

void winScreen()
{
    system("cls");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(hOut, 14);
    printf("\n\n");
    printf("          P A C - M A N\n");

    SetConsoleTextAttribute(hOut, 10);
    printf("\n");
    printf("          Y O U  W I N !\n");

    SetConsoleTextAttribute(hOut, 11);
    printf("\n\n");
    printf("          FINAL SCORE: %d\n", score);

    SetConsoleTextAttribute(hOut, 15);
    printf("\n\n");
    printf("          ALL DOTS COLLECTED!\n");
    printf("          THANKS FOR PLAYING!\n");

    printf("\n");
    _getch();
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    setup();

    PlaySound(TEXT("ready.wav"), NULL, SND_FILENAME | SND_ASYNC);

    titleScreen();


    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);

    system("cls");

    int pacMoveCounter = 0;

    while (!gameOver)
    {
        draw();
        
        pacMoveCounter++;

        if (pacMoveCounter >= 1)
        {
            input();
            pacMoveCounter = 0;
        }

        logic();
        Sleep(100);
    }


    if (gameWon)
        winScreen();
    else
        gameOverScreen();

    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    return 0;
}