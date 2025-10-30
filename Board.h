#ifndef CHECKERS_BOARD_H
#define CHECKERS_BOARD_H
#pragma once
#include <vector>
#include <iostream>
#include <optional>
#include "GameResult.h"

enum class Piece { EMPTY, PLAYER, AI, PLAYER_KING, AI_KING };

struct Move {
    int fromX, fromY, toX, toY;
    Move(int fx=0, int fy=0, int tx=0, int ty=0)
            : fromX(fx), fromY(fy), toX(tx), toY(ty) {}
};

class Board {
public:
    Board();
    void print() const;
    std::pair<bool, std::optional<std::vector<Move>>> applyMove(const Move& move, bool forPlayer);
    std::vector<Move> getLegalMoves(bool forPlayer) const;
    bool isGameOver() const;

    std::vector<std::vector<Piece>> board;
    bool isValidMove(const Move& move, bool forPlayer) const;
    std::vector<Move> getCaptureContinuations(int x, int y, bool forPlayer) const;
    int evaluate() const;

    GameResult getWinner() const;

    Piece getPieceAt(int x, int y) const;
};


#endif //CHECKERS_BOARD_H
