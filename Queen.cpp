#include "Queen.h"
#include "Board.h"

#include <cmath>

namespace boardgame {

Queen::Queen(PieceColor color, const Position& position) noexcept
    : GamePiece{color, position} {}

PieceType Queen::getType() const noexcept {
    return PieceType::Queen;
}

std::string Queen::getName() const {
    return "Queen";
}

char Queen::getSymbol() const noexcept {
    return getColor() == PieceColor::White ? 'Q' : 'q';
}

int Queen::getPointValue() const noexcept {
    return 9;
}

bool Queen::isValidMove(const Position& target, const Board& board) const {
    if (!canMoveToOrCapture(target, board)) {
        return false;
    }
    const Offset diff = target - getPosition();
    const int dRow = std::abs(diff.dRow);
    const int dCol = std::abs(diff.dCol);

    const bool isStraight = (dRow == 0 || dCol == 0);
    const bool isDiagonal = (dRow == dCol);
    if (!isStraight && !isDiagonal) {
        return false;
    }
    return board.isPathClear(getPosition(), target);
}

std::unique_ptr<GamePiece> Queen::clone() const {
    return std::make_unique<Queen>(*this);
}

} 