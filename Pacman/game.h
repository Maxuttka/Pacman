#include <iostream> 
#include <fstream> 

const int width = 28;
const int height = 31;

enum Direction {
    STOP,
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class IMove {
public:
    virtual void Move(int& x, int& y, int** map, Direction& dir) = 0;
};

class Pacman : public IMove {
public:
    void Move(int& x, int& y, int** map, Direction& dir) override;
    void SetPos(int x, int y);
protected:
    int PacX, PacY;
    Direction dir;
};

class Ghost : public IMove {
public:
    void GhostStartDir(Direction& dir, int& game_time, int time_start);
    void Move(int& x, int& y, int** map, Direction& dir) override;
    void SetPos(int x, int y);
    int GhostX, GhostY;
    Direction dir;
};

class GhostFactory {
public:
    virtual Ghost* CreateGhost() = 0;
};

class SimpleGhostFactory : public GhostFactory {
public:
    Ghost* CreateGhost() override {
        return new Ghost();
    }
};

class Game : Pacman {
public:
    void InitVal();
    Game(std::ifstream& file);
    ~Game();
    void Reset(std::ifstream& file);
    int GetTime();
    void Input();
    void Draw();
    void Death();
    void Logic();
    void Start(Game& obj);
private:
    bool GameOver;
    int** map;
    int kolPoint, HP, level, score, game_time;
    const int PointScore = 10,
        TotalPoint = 244,
        TimeStartPink = 30,
        TimeStartBlue = 60,
        TimeStartOrange = 100;
    GhostFactory* ghostFactory = new SimpleGhostFactory();
    Ghost* Red = ghostFactory->CreateGhost();
    Ghost* Blue = ghostFactory->CreateGhost();
    Ghost* Pink = ghostFactory->CreateGhost();
    Ghost* Orange = ghostFactory->CreateGhost();

};
const int TeleportRightX = 27,
          TeleportLeftX = 0,
          TeleportY = 14;
