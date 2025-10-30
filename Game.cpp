#include "Game.h"
#include <iostream>
#include <iosfwd>


void Game::run() {
    while (board.getWinner() == GameResult::ONGOING) {
        draw();
        if (isPlayerTurn) {
            playerMove();
        } else {
            aiMove();
        }
        isPlayerTurn = !isPlayerTurn;
    }

    draw();
    switch (board.getWinner()) {
        case GameResult::PLAYER_WINS:
            std::cout << "You win!\n";
            break;
        case GameResult::AI_WINS:
            std::cout << "AI wins!\n";
            break;
        case GameResult::DRAW:
            std::cout << "It's a draw!\n";
            break;
        default:
            break;
    }
}

void Game::draw() {
    board.print();
}

void Game::playerMove() {
    processInput();
}

void Game::aiMove() {
    Move best = ai.getBestMove(board);
    std::vector<std::pair<int, int>> movePath = { {best.fromX, best.fromY} };

    bool wasCapture = false;
    int dx = best.toX - best.fromX;
    int dy = best.toY - best.fromY;

    int stepX = dx / std::abs(dx);
    int stepY = dy / std::abs(dy);
    int steps = std::abs(dx);

    int x = best.fromX;
    int y = best.fromY;
    int opponentsEncountered = 0;

    for (int i = 1; i < steps; ++i) {
        int cx = x + i * stepX;
        int cy = y + i * stepY;
        Piece mid = board.getPieceAt(cx, cy);

        if (mid != Piece::EMPTY) {
            if (mid == Piece::PLAYER || mid == Piece::PLAYER_KING) {
                opponentsEncountered++;
            } else {
                opponentsEncountered = -100;
                break;
            }
        }
    }

    if (opponentsEncountered == 1) {
        wasCapture = true;
    }

    auto [success, cont] = board.applyMove(best, false);
    movePath.push_back({best.toX, best.toY});

    if (wasCapture && success && cont.has_value()) {
        auto chainMoves = ai.performFullCaptureChain(board, best.toX, best.toY, false);
        for (const auto& m : chainMoves) {
            movePath.push_back({m.toX, m.toY});
        }
    }

    std::cout << "AI played move: ";
    for (size_t i = 0; i < movePath.size(); ++i) {
        char file = 'a' + movePath[i].first;
        char rank = '1' + (7 - movePath[i].second);
        std::cout << file << rank;
        if (i + 1 < movePath.size()) std::cout << " -> ";
    }
    std::cout << "\n";
}



bool Game::parseField(const std::string& input, int& x, int& y) {
    if (input.length() != 2) return false;
    char col = std::tolower(input[0]);
    char row = input[1];
    if (col < 'a' || col > 'h' || row < '1' || row > '8') return false;
    x = col - 'a';
    y = 8 - (row - '0');
    return true;
}

void Game::continueCapture(int fromX, int fromY) {
    std::string to;
    std::cout << "Continue capture from " << static_cast<char>('a' + fromX)
              << (8 - fromY) << ": ";
    std::cin >> to;

    int tx, ty;
    if (!parseField(to, tx, ty)) {
        std::cout << "Invalid input format. Try again.\n";
        continueCapture(fromX, fromY);
        return;
    }

    Move move(fromX, fromY, tx, ty);
    auto [success, cont] = board.applyMove(move, true);
    if (!success) {
        std::cout << "Invalid continuation move. Try again.\n";
        continueCapture(fromX, fromY);
    } else if (cont) {
        draw();
        std::cout << "Another capture available.\n";
        continueCapture(cont->at(0).toX, cont->at(0).toY);
    }
}


void Game::processInput() {
    std::vector<Move> legalMoves = board.getLegalMoves(true);

    std::string from, to;
    std::cout << "Enter move (e.g., a3 b4): ";
    std::cin >> from >> to;

    int x1, y1, x2, y2;
    if (!parseField(from, x1, y1) || !parseField(to, x2, y2)) {
        std::cout << "Invalid input format. Try again.\n";
        playerMove();
        return;
    }

    Move attemptedMove(x1, y1, x2, y2);

    auto it = std::find_if(legalMoves.begin(), legalMoves.end(), [&](const Move &m) {
        return m.fromX == attemptedMove.fromX &&
               m.fromY == attemptedMove.fromY &&
               m.toX == attemptedMove.toX &&
               m.toY == attemptedMove.toY;
    });

    if (it == legalMoves.end()) {
        std::cout << "Invalid or illegal move. Try again.\n";
        playerMove();
        return;
    }

    bool wasCapture = false;
    int dx = attemptedMove.toX - attemptedMove.fromX;
    int dy = attemptedMove.toY - attemptedMove.fromY;

    int stepX = dx / std::abs(dx);
    int stepY = dy / std::abs(dy);
    int steps = std::abs(dx);

    int x = attemptedMove.fromX;
    int y = attemptedMove.fromY;
    int opponentsEncountered = 0;

    for (int i = 1; i < steps; ++i) {
        int cx = x + i * stepX;
        int cy = y + i * stepY;
        Piece mid = board.getPieceAt(cx, cy);

        if (mid != Piece::EMPTY) {
            if (mid == Piece::AI || mid == Piece::AI_KING) {
                opponentsEncountered++;
            } else {
                opponentsEncountered = -100;
                break;
            }
        }
    }

    if (opponentsEncountered == 1) {
        wasCapture = true;
    }

    auto [success, cont] = board.applyMove(attemptedMove, true);
    if (success && cont && wasCapture) {
        draw();
        std::cout << "You must continue the capture chain.\n";
        continueCapture(cont->at(0).toX, cont->at(0).toY);
    }

}



