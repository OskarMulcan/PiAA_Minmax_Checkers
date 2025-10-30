#include "Board.h"
#include <utility>
#include <optional>

Board::Board() : board(8, std::vector<Piece>(8, Piece::EMPTY)) {
    for (int y = 0; y < 3; ++y) {
        for (int x = (y + 1) % 2; x < 8; x += 2)
            board[y][x] = Piece::AI;
    }
    for (int y = 5; y < 8; ++y) {
        for (int x = (y + 1) % 2; x < 8; x += 2)
            board[y][x] = Piece::PLAYER;
    }
}

void Board::print() const {
    const std::string RESET = "\033[0m";
    const std::string RED = "\033[31m";

    std::cout << "  a b c d e f g h\n";
    for (int y = 0; y < 8; ++y) {
        std::cout << 8 - y << ' ';
        for (int x = 0; x < 8; ++x) {
            char c = '.';
            std::string color = "";

            switch (board[y][x]) {
                case Piece::PLAYER:        c = 'W'; break;
                case Piece::PLAYER_KING:   c = 'K'; break;
                case Piece::AI:
                    c = 'R';
                    color = RED;
                    break;
                case Piece::AI_KING:
                    c = 'K';
                    color = RED;
                    break;
                default: break;
            }

            std::cout << color << c << RESET << ' ';
        }
        std::cout << 8 - y << '\n';
    }
    std::cout << "  a b c d e f g h\n";
}

std::pair<bool, std::optional<std::vector<Move>>> Board::applyMove(const Move& move, bool forPlayer) {
    if (move.fromX < 0 || move.fromX >= 8 || move.fromY < 0 || move.fromY >= 8 ||
        move.toX < 0 || move.toX >= 8 || move.toY < 0 || move.toY >= 8)
        return {false, std::nullopt};

    if (!isValidMove(move, forPlayer)) return {false, std::nullopt};

    Piece& from = board[move.fromY][move.fromX];
    Piece& to = board[move.toY][move.toX];
    to = from;
    from = Piece::EMPTY;

    int dx = move.toX - move.fromX;
    int dy = move.toY - move.fromY;
    if (std::abs(dx) > 1 && std::abs(dy) > 1) {
        int steps = std::abs(dx);
        int stepX = dx / steps;
        int stepY = dy / steps;
        for (int i = 1; i < steps; ++i) {
            int cx = move.fromX + i * stepX;
            int cy = move.fromY + i * stepY;
            if (cx < 0 || cx >= 8 || cy < 0 || cy >= 8) return {false, std::nullopt};
            board[cy][cx] = Piece::EMPTY;
        }
    }

    if (to == Piece::PLAYER && move.toY == 0) to = Piece::PLAYER_KING;
    if (to == Piece::AI && move.toY == 7) to = Piece::AI_KING;


    auto cont = getCaptureContinuations(move.fromX, move.fromY, forPlayer);
    if (!cont.empty()) return {true, cont};
    return {true, std::nullopt};
}


bool Board::isValidMove(const Move& move, bool forPlayer) const {
    if (move.fromX < 0 || move.fromX >= 8 || move.toX < 0 || move.toX >= 8 ||
        move.fromY < 0 || move.fromY >= 8 || move.toY < 0 || move.toY >= 8)
        return false;

    Piece src = board[move.fromY][move.fromX];
    Piece dst = board[move.toY][move.toX];
    if (dst != Piece::EMPTY) return false;

    int dx = move.toX - move.fromX;
    int dy = move.toY - move.fromY;
    if (std::abs(dx) != std::abs(dy)) return false;

    int stepX = (dx > 0) ? 1 : -1;
    int stepY = (dy > 0) ? 1 : -1;
    int distance = std::abs(dx);

    bool isPlayerPiece = (src == Piece::PLAYER || src == Piece::PLAYER_KING);
    bool isKing = (src == Piece::PLAYER_KING || src == Piece::AI_KING);
    if (forPlayer != isPlayerPiece) return false;

    if (!isKing) {
        if ((forPlayer && dy > 0) || (!forPlayer && dy < 0)) {
            return false;
        }

        if (distance == 2) {
            int midX = move.fromX + dx / 2;
            int midY = move.fromY + dy / 2;
            Piece mid = board[midY][midX];
            if (mid == Piece::EMPTY ||
                (forPlayer && (mid == Piece::PLAYER || mid == Piece::PLAYER_KING)) ||
                (!forPlayer && (mid == Piece::AI || mid == Piece::AI_KING))) {
                return false;
            }
            return true;
        }

        return distance == 1;
    }

    int capturedCount = 0;
    for (int i = 1; i < distance; ++i) {
        int cx = move.fromX + i * stepX;
        int cy = move.fromY + i * stepY;
        Piece mid = board[cy][cx];
        if (mid != Piece::EMPTY) {
            if ((forPlayer && (mid == Piece::PLAYER || mid == Piece::PLAYER_KING)) ||
                (!forPlayer && (mid == Piece::AI || mid == Piece::AI_KING))) {
                return false;
            }
            ++capturedCount;
        }
    }

    return capturedCount <= 1;
}


bool Board::isGameOver() const {
    bool playerExists = false, aiExists = false;
    for (const auto& row : board) {
        for (Piece p : row) {
            if (p == Piece::PLAYER || p == Piece::PLAYER_KING) playerExists = true;
            if (p == Piece::AI || p == Piece::AI_KING) aiExists = true;
        }
    }
    return !(playerExists && aiExists);
}

std::vector<Move> Board::getLegalMoves(bool forPlayer) const {
    std::vector<Move> capturingMoves;
    std::vector<Move> normalMoves;

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece p = board[y][x];
            if ((forPlayer && (p == Piece::PLAYER || p == Piece::PLAYER_KING)) ||
                (!forPlayer && (p == Piece::AI || p == Piece::AI_KING))) {

                bool isKing = (p == Piece::PLAYER_KING || p == Piece::AI_KING);
                std::vector<std::pair<int, int>> directions = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};

                for (auto [dx, dy] : directions) {
                    int step = 1;
                    while (true) {
                        int nx = x + dx * step;
                        int ny = y + dy * step;
                        if (nx < 0 || nx >= 8 || ny < 0 || ny >= 8) break;

                        Move m(x, y, nx, ny);
                        std::shared_ptr<Board> temp = std::make_shared<Board>(*this);
                        auto [success, _] = temp->applyMove(m, forPlayer);
                        if (success) {
                            bool isCapture = false;
                            if (std::abs(m.toX - m.fromX) > 1 && std::abs(m.toY - m.fromY) > 1) {
                                int capturedCount = 0;
                                int dx = (m.toX - m.fromX) / std::abs(m.toX - m.fromX);
                                int dy = (m.toY - m.fromY) / std::abs(m.toY - m.fromY);
                                int steps = std::abs(m.toX - m.fromX);
                                for (int i = 1; i < steps; ++i) {
                                    int cx = m.fromX + i * dx;
                                    int cy = m.fromY + i * dy;
                                    Piece mid = board[cy][cx];
                                    if (mid != Piece::EMPTY &&
                                        ((forPlayer && (mid == Piece::AI || mid == Piece::AI_KING)) ||
                                         (!forPlayer && (mid == Piece::PLAYER || mid == Piece::PLAYER_KING)))) {
                                        capturedCount++;
                                    }
                                }
                                isCapture = (capturedCount == 1);
                            }

                            if (isCapture)
                                capturingMoves.push_back(m);
                            else
                                normalMoves.push_back(m);
                        }
                        ++step;
                        if (!isKing && step > 2) break;
                    }
                }
            }
        }
    }
/*
    std::cout << "Capturing\n";
    for (auto m : capturingMoves){
        std::cout << m.fromX << " " << m.fromY << " " << m.toX << " " << m.toY << "\n";
    }
    std::cout << "Normal\n";
    for (auto m : normalMoves){
        std::cout << m.fromX << " " << m.fromY << " " << m.toX << " " << m.toY << "\n";
    }
*/

    if (!capturingMoves.empty()) return capturingMoves;
    return normalMoves;
}



std::vector<Move> Board::getCaptureContinuations(int x, int y, bool forPlayer) const {
    std::vector<Move> continuations;
    if (x < 0 || x >= 8 || y < 0 || y >= 8) return continuations;

    Piece p = board[y][x];
    if (p == Piece::EMPTY) return continuations;

    std::vector<std::pair<int, int>> directions = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};

    bool isKing = (p == Piece::PLAYER_KING || p == Piece::AI_KING);
    int maxStep = isKing ? 7 : 2;

    for (auto [dx, dy] : directions) {
        for (int step = 2; step <= maxStep; ++step) {
            int nx = x + dx * step;
            int ny = y + dy * step;
            if (nx < 0 || nx >= 8 || ny < 0 || ny >= 8)
                break;

            Move m(x, y, nx, ny);
            if (isValidMove(m, forPlayer)) {
                int captured = 0;
                int stepX = dx;
                int stepY = dy;
                for (int i = 1; i < step; ++i) {
                    int cx = x + i * stepX;
                    int cy = y + i * stepY;
                    Piece mid = board[cy][cx];
                    if (mid != Piece::EMPTY) {
                        ++captured;
                    }
                }
                if (captured == 1) {
                    continuations.push_back(m);
                }
            }
        }
    }

    return continuations;
}



int Board::evaluate() const {
    int score = 0;
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece p = board[y][x];
            switch (p) {
                case Piece::PLAYER:       score -= 1; break;
                case Piece::PLAYER_KING:  score -= 3; break;
                case Piece::AI:           score += 1; break;
                case Piece::AI_KING:      score += 3; break;
                default: break;
            }
        }
    }
    return score;
}

GameResult Board::getWinner() const {
    bool playerHasMoves = !getLegalMoves(true).empty();
    bool aiHasMoves = !getLegalMoves(false).empty();

    bool playerHasPieces = false, aiHasPieces = false;
    for (const auto& row : board) {
        for (const auto& p : row) {
            if (p == Piece::PLAYER || p == Piece::PLAYER_KING)
                playerHasPieces = true;
            if (p == Piece::AI || p == Piece::AI_KING)
                aiHasPieces = true;
        }
    }

    if (!playerHasPieces || !playerHasMoves) {
        if (!aiHasPieces || !aiHasMoves) return GameResult::DRAW;
        return GameResult::AI_WINS;
    }
    if (!aiHasPieces || !aiHasMoves) {
        if(!playerHasPieces || !playerHasMoves) return GameResult::DRAW;
        return GameResult::PLAYER_WINS;
    }

    return GameResult::ONGOING;
}

Piece Board::getPieceAt(int x, int y) const {
    return board[y][x];
}
