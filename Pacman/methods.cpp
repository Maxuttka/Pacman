#include <iostream>
#include "game.h"
#include <conio.h>
#include <fstream>
#include <ctime>
#include <Windows.h>

void cls()
{
    static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    COORD topLeft = { 0, 0 };
    std::cout.flush();
    if (!GetConsoleScreenBufferInfo(hOut, &csbi)) {
        abort();
    }
    DWORD length = csbi.dwSize.X * csbi.dwSize.Y;
    DWORD written;
    FillConsoleOutputCharacter(hOut, TEXT(' '), length, topLeft, &written);
    FillConsoleOutputAttribute(hOut, csbi.wAttributes, length, topLeft, &written);
    SetConsoleCursorPosition(hOut, topLeft);
}

void setCursorPosition(int x, int y)
{
    static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    std::cout.flush();
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, coord);
}

void Ghost::SetPos(int x, int y) {
    GhostX = x;
    GhostY = y;
};

void Pacman::SetPos(int x, int y) {
    PacX = x;
    PacY = y;
};

int Game::GetTime() {
    return game_time;
};

void Game::InitVal() {


    Pacman::dir = STOP;
    Pacman::SetPos(13, 23);
    Red->SetPos(13, 11);
    Pink->SetPos(13, 14);
    Blue->SetPos(11, 14);
    Orange->SetPos(16, 14);

    kolPoint = 0;
    score = 0;
    HP = 3;
    game_time = 0;
    GameOver = false;
}

Game::Game(std::ifstream& file) {
    map = new int* [height];
    for (int i = 0; i < height; ++i) {
        map[i] = new int[width];
    }

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            file >> map[i][j];
        }
    }

    InitVal();
    level = 1;
};

void Game::Reset(std::ifstream& file) {
    map = new int* [height];
    for (int i = 0; i < height; ++i) {
        map[i] = new int[width];
    }

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            file >> map[i][j];
        }
    }

    InitVal();
    level++;
}

void Game::Input() {
    Direction LastDir = Pacman::dir;

    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            if (map[PacY][PacX - 1] == 4) {
                Pacman::dir = LastDir;
            }
            else {
                Pacman::dir = LEFT;
            }
            break;

        case 'd':
            if (map[PacY][PacX + 1] == 4) {
                Pacman::dir = LastDir;
            }
            else {
                Pacman::dir = RIGHT;
            }
            break;

        case 'w':
            if (map[PacY - 1][PacX] == 4) {
                Pacman::dir = LastDir;
            }
            else {
                Pacman::dir = UP;
            }
            break;

        case 's':
            if (map[PacY + 1][PacX] == 4) {
                Pacman::dir = LastDir;
            }
            else {
                Pacman::dir = DOWN;
            }
            break;

        case 'x':
            GameOver = true;
            break;
        }
    }
}

void Game::Draw() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == PacY && j == PacX) {
                setCursorPosition(j, i);
                std::cout << u8"ᗧ";
                std::cout.flush();
            }
            else if ((i == Red->GhostY && j == Red->GhostX) || (i == Blue->GhostY && j == Blue->GhostX) ||
                     (i == Pink->GhostY && j == Pink->GhostX) || (i == Orange->GhostY && j == Orange->GhostX)) {
                       setCursorPosition(j, i);
                       std::cout << u8"⋒";
                       std::cout.flush();
                }
            else if (map[i][j] == 1) {
                     setCursorPosition(j, i);
                     std::cout << u8"•";
                     std::cout.flush();
                    }
            else if (map[i][j] == 0) {
                     setCursorPosition(j, i);
                     std::cout << u8" ";
                     std::cout.flush();
                        }
            else {
                  setCursorPosition(j, i);
                  std::cout << u8"▇";
                  std::cout.flush();
                        }
            }
        std::cout << "\n";
    }

    std::cout << "HP: " << HP << "  Level " << level << "     Score: " << score << "\n\n";;
};

void Ghost::GhostStartDir(Direction& dir, int& game_time, int time_start) {
    if (time_start == game_time) {
        if (rand() % 2 == 1) {
            dir = RIGHT;
        }
        else {
            dir = LEFT;
        }
    }
}

void Ghost::Move(int& x, int& y, int** map, Direction& dir) {
    if (y == 14 && (x == 11 || x == 13 || x == 16)) {
        x = 13;
        y = 11;
    }

    switch (dir) {
    case UP:
        if (rand() % 2 == 1) {
            if (rand() % 2 == 1 && map[y - 1][x] != 4)
                dir = UP;
            else if (map[y][x + 1] != 4)
                     dir = RIGHT;
            else if (map[y][x - 1] != 4)
                     dir = LEFT;
            else
                dir = UP;
        }
        else {
            if (rand() % 2 == 1 && map[y - 1][x] != 4)
                dir = UP;
            else if (map[y][x - 1] != 4)
                     dir = LEFT;
            else if (map[y][x + 1] != 4)
                     dir = RIGHT;
            else
                dir = UP;
        }
        break;

    case DOWN:
        if (rand() % 2 == 1) {
            if (rand() % 2 == 1 && map[y + 1][x] != 4)
                dir = DOWN;
            else if (map[y][x + 1] != 4)
                     dir = RIGHT;
            else if (map[y][x - 1] != 4)
                     dir = LEFT;
            else
                dir = DOWN;
        }
        else {
            if (rand() % 2 == 1 && map[y + 1][x] != 4)
                dir = DOWN;
            else if (map[y][x - 1] != 4)
                     dir = LEFT;
            else if (map[y][x + 1] != 4)
                     dir = RIGHT;
            else
                dir = DOWN;
        }
        break;

    case RIGHT:
        if (rand() % 2 == 1) {
            if (rand() % 2 == 1 && map[y][x + 1] != 4)
                dir = RIGHT;
            else if (map[y + 1][x] != 4)
                     dir = DOWN;
            else if (map[y - 1][x] != 4)
                     dir = UP;
            else
                dir = RIGHT;
        }
        else {
            if (rand() % 2 == 1 && map[y][x + 1] != 4)
                dir = RIGHT;
            else if (map[y - 1][x] != 4)
                     dir = UP;
            else if (map[y + 1][x] != 4)
                     dir = DOWN;
            else
                dir = RIGHT;
        }
        break;

    case LEFT:
        if (rand() % 2 == 1) {
            if (rand() % 2 == 1 && map[y][x - 1] != 4)
                dir = LEFT;
            else if (map[y + 1][x] != 4)
                     dir = DOWN;
            else if (map[y - 1][x] != 4)
                     dir = UP;
            else
                dir = LEFT;
        }
        else {
            if (rand() % 2 == 1 && map[y][x - 1] != 4)
                dir = LEFT;
            else if (map[y - 1][x] != 4)
                     dir = UP;
            else if (map[y + 1][x] != 4)
                     dir = DOWN;
        }
        break;
    }

    switch (dir) {
    case UP:
        y--;
        break;

    case DOWN:
        y++;
        break;

    case LEFT:
        x--;
        break;

    case RIGHT:
        x++;
        break;

    case STOP:
        break;
    }

    if (x == TeleportRightX && y == TeleportY && dir == RIGHT)
        x = TeleportLeftX;
    if (x == TeleportLeftX && y == TeleportY && dir == LEFT)
        x = TeleportRightX;
};

void Pacman::Move(int& x, int& y, int** map, Direction& dir) {
    switch (dir) {
    case UP:
        if (map[y - 1][x] == 4)
            dir = STOP;
        else
            y--;
        break;

    case DOWN:
        if (map[y + 1][x] == 4)
            dir = STOP;
        else
            y++;
        break;

    case LEFT:
        if (map[y][x - 1] == 4)
            dir = STOP;
        else
            x--;
        break;

    case RIGHT:
        if (map[y][x + 1] == 4)
            dir = STOP;
        else
            x++;
        break;

    case STOP:
        break;
    }

    if (x == TeleportRightX && y == TeleportY && dir == RIGHT)
        x = TeleportLeftX;
    if (x == TeleportLeftX && y == TeleportY && dir == LEFT)
        x = TeleportRightX;
};

void Game::Death() {
    if (
        ((PacX == Red->GhostX) && (PacY == Red->GhostY)) ||
        ((PacX == Pink->GhostX) && (PacY == Pink->GhostY)) ||
        ((PacX == Blue->GhostX) && (PacY == Blue->GhostY)) ||
        ((PacX == Orange->GhostX) && (PacY == Orange->GhostY))
        ) {
        HP--;
        Pacman::SetPos(13, 23);
        game_time = 0;
        Red->SetPos(13, 11);
        Blue->SetPos(11, 14);
        Pink->SetPos(13, 14);
        Orange->SetPos(16, 14);
        Pacman::dir = STOP;
        Red->dir = STOP;
        Blue->dir = STOP;
        Pink->dir = STOP;
        Orange->dir = STOP;
    }
};

void Game::Logic() {
    std::ifstream in("Map.txt");

    if (kolPoint == TotalPoint)
        Reset(in);

    if (HP == 0)
        GameOver = true;
    game_time++;

    Red->GhostStartDir(Red->dir, game_time, 1);
    Red->Move(Red->GhostX, Red->GhostY, map, Red->dir);
    if (game_time >= TimeStartPink) {
        Pink->GhostStartDir(Pink->dir, game_time, 30);
        Pink->Move(Pink->GhostX, Pink->GhostY, map, Pink->dir);
    }
    if (game_time >= TimeStartBlue) {
        Blue->GhostStartDir(Blue->dir, game_time, 60);
        Blue->Move(Blue->GhostX, Blue->GhostY, map, Blue->dir);
    }
    if (game_time >= TimeStartOrange) {
        Orange->GhostStartDir(Orange->dir, game_time, 100);
        Orange->Move(Orange->GhostX, Orange->GhostY, map, Orange->dir);
    }

    Death();
    Pacman::Move(PacX, PacY, map, Pacman::dir);
    Death();

    if (map[PacY][PacX] == 1) {
        map[PacY][PacX] = 0;
        score += PointScore;
        kolPoint++;
    }
};

void Game::Start(Game& obj) {
    while (!obj.GameOver) {
        Sleep(120);
        obj.Draw();
        obj.Input();
        obj.Logic();
    }
};

Game::~Game() {
    delete Red;
    delete Pink;
    delete Blue;
    delete Orange;
}