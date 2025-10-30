#ifndef CHECKERS_GAME_H
#define CHECKERS_GAME_H
#pragma once
#include "Board.h"
#include "AI.h"

class Game {
public:
    void run();
private:
    Board board;
    AI ai;
    bool isPlayerTurn = true;
    void playerMove();
    void aiMove();
    void draw();
    void processInput();

    bool parseField(const std::string &input, int &x, int &y);

    void continueCapture(int fromX, int fromY);
};


#endif //CHECKERS_GAME_H
