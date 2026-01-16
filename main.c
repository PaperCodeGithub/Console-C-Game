#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define SPACEBAR 32
#define PLAYER_SYMBOL_LEFTONE ">"
#define PLAYER_SYMBOL_RIGHTONE "<"

#define MAX_ENEMIES 10
#define ENEMY_SYMBOL "#"

int HIT = 0;
int SCORE = 0;

typedef struct {
    COORD pos;
    int active;
} Enemy;


void hideCursor(HANDLE hConsole) {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void printAtPosition(HANDLE hConsole, COORD pos, const char* str) {
    SetConsoleCursorPosition(hConsole, pos);
    printf("%s", str);
}

void createBox(int x1, int y1, int x2, int y2) {
    system("cls");
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord;

    for (int x = x1; x <= x2; x++) {
        coord.X = x; coord.Y = y1;
        SetConsoleCursorPosition(hConsole, coord);
        printf("O");
        coord.Y = y2;
        SetConsoleCursorPosition(hConsole, coord);
        printf("O");
    }

    for (int y = y1; y <= y2; y++) {
        coord.X = x1; coord.Y = y;
        SetConsoleCursorPosition(hConsole, coord);
        printf("O");
        coord.X = x2;
        SetConsoleCursorPosition(hConsole, coord);
        printf("O");
    }
}

void shootBullet(COORD startPos, int direction) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = startPos.X + 2;
    pos.Y = startPos.Y;

    printAtPosition(hConsole, startPos, PLAYER_SYMBOL_LEFTONE);

    while(pos.X < 90){
        SetConsoleCursorPosition(hConsole, pos);
        printf("-");

        pos.X += direction;
    }
    Sleep(50);  
    system("cls");
    createBox(0, 0, 91, 31);
}

void spawnEnemy(Enemy enemies[], int count) {
    for (int i = 0; i < count; i++) {
        if (!enemies[i].active) {
            enemies[i].active = 1;
            enemies[i].pos.X = 90;                 
            enemies[i].pos.Y = 1 + rand() % 29;    
            break;
        }
    }
}

void updateEnemies(HANDLE hConsole, Enemy enemies[], int count) {
    for (int i = 0; i < count; i++) {
        if (enemies[i].active) {

            SetConsoleCursorPosition(hConsole, enemies[i].pos);
            printf(" ");

            enemies[i].pos.X--;

            if (enemies[i].pos.X <= 1) {
                enemies[i].active = 0;
                HIT++;
                continue;
            }

            SetConsoleCursorPosition(hConsole, enemies[i].pos);
            printf(ENEMY_SYMBOL);
        }
    }
}

void gameOverScreen(HANDLE hConsole) {
    Sleep(300);
    system("cls");
    createBox(0, 0, 91, 31);
    COORD gameOverPos = {40, 15};
    printAtPosition(hConsole, gameOverPos, "GAME OVER!");
    Sleep(1000);
    system("cls");
    createBox(0, 0, 91, 31);
    SetConsoleCursorPosition(hConsole, gameOverPos);
    printf("HITS TAKEN: %d", HIT);
    Sleep(2000);
    system("cls");
    createBox(0, 0, 91, 31);
    SetConsoleCursorPosition(hConsole, gameOverPos);
    printf("SCORE: %d", SCORE);
    Sleep(2000);
    system("cls");
}


int main() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coord = {10, 5};
    char ch;

    hideCursor(hConsole);

    createBox(0, 0, 91, 31);

    Enemy enemies[MAX_ENEMIES] = {0};
    int frame = 0;

    srand(time(NULL));

    while (1) {
        SetConsoleCursorPosition(hConsole, coord);
        printf(PLAYER_SYMBOL_LEFTONE);

        if (kbhit()) {
            ch = getch();

            if (ch == 'q') break;

            SetConsoleCursorPosition(hConsole, coord);
            printf(" ");

            if (ch == 'w' && coord.Y > 1) coord.Y--;
            if (ch == 's' && coord.Y < 30) coord.Y++;
            if (ch == 'a' && coord.X > 1) coord.X--;
            if (ch == 'd' && coord.X < 90) coord.X++;
            if(ch == SPACEBAR) {
                shootBullet(coord, 1);
                for(int i = 0; i < MAX_ENEMIES; i++) {
                    int enemyYpos = enemies[i].pos.Y;
                    if (enemyYpos == coord.Y && enemies[i].active) {
                        enemies[i].active = 0;
                        printAtPosition(hConsole, enemies[i].pos, "*");
                        Sleep(50);
                        printAtPosition(hConsole, enemies[i].pos, " ");
                        SCORE++;
                    }
                }
            }

        }

        if (frame % 20 == 0) {
            spawnEnemy(enemies, MAX_ENEMIES);
        }

        updateEnemies(hConsole, enemies, MAX_ENEMIES);

        for(int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].active && enemies[i].pos.X == coord.X && enemies[i].pos.Y == coord.Y) {
                printAtPosition(hConsole, coord, "X");
                gameOverScreen(hConsole);
                return 0;
            }
        }

        frame++;
        Sleep(30);
    }

    return 0;
}
