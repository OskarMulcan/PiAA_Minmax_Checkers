#include "AI.h"
#define MAX_DEPTH 8


int AI::minimax(Board board, int depth, bool isAITurn, int alpha, int beta) {
    if (depth == 0 || board.isGameOver())
        return board.evaluate();

    std::vector<Move> moves = board.getLegalMoves(isAITurn);

    if (moves.empty())
        return board.evaluate();

    if (isAITurn) {
        int maxEval = std::numeric_limits<int>::min();
        for (const Move& move : moves) {
            Board copy = board;
            auto [success, cont] = copy.applyMove(move, false);
            if (!success) continue;

            if (cont.has_value()) {
                performFullCaptureChain(copy, move.toX, move.toY, false);
            }
            maxEval = std::max(maxEval, minimax(copy, depth - 1, false, alpha, beta));

            alpha = std::max(alpha, maxEval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = std::numeric_limits<int>::max();
        for (const Move& move : moves) {
            Board copy = board;
            auto [success, cont] = copy.applyMove(move, true);
            if (!success) continue;

            if (cont.has_value()) {
                performFullCaptureChain(copy, move.toX, move.toY, true);
            }
            minEval = std::min(minEval, minimax(copy, depth - 1, true, alpha, beta));

            beta = std::min(beta, minEval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}


std::vector<Move> AI::performFullCaptureChain(Board& board, int x, int y, bool forPlayer) {
    std::vector<Move> fullChain;
    while (true) {
        auto continuations = board.getCaptureContinuations(x, y, forPlayer);
        if (continuations.empty()) break;

        Move next = continuations.front();
        auto [success, cont] = board.applyMove(next, forPlayer);
        if (!success) break;

        fullChain.push_back(next);
        if (!cont.has_value()) break;
        x = cont->at(0).toX;
        y = cont->at(0).toY;
    }
    return fullChain;
}



Move AI::getBestMove(const Board& board) {
    int bestScore = std::numeric_limits<int>::min();
    Move bestMove;

    for (const Move& move : board.getLegalMoves(false)) {
        Board copy = board;
        auto [success, cont] = copy.applyMove(move, false);
        if (!success) continue;

        int eval;
        if (cont.has_value()) {
            while (cont->size()) {
                performFullCaptureChain(copy, move.toX, move.toY, false);
                eval = minimax(copy, MAX_DEPTH - 1, false,
                               std::numeric_limits<int>::min(), std::numeric_limits<int>::max());

                if (eval > bestScore) {
                    bestScore = eval;
                    bestMove = move;
                }
                cont->erase(cont->begin());
            }
        } else {

            eval = minimax(copy, MAX_DEPTH - 1, false,
                           std::numeric_limits<int>::min(), std::numeric_limits<int>::max());

            if (eval > bestScore) {
                bestScore = eval;
                bestMove = move;
            }
        }
    }

    return bestMove;
}


