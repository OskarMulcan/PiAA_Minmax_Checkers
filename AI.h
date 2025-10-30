#ifndef CHECKERS_AI_H
#define CHECKERS_AI_H
#pragma once
#include "Board.h"

class AI {
public:
    Move getBestMove(const Board& board);
    int minimax(Board board, int depth, bool isAITurn, int alpha, int beta);
    std::vector<Move> performFullCaptureChain(Board &board, int x, int y, bool forPlayer);
};

#endif //CHECKERS_AI_H
