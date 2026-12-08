#include "Bishop.h"
#include "Board.h"

#include <cmath>

namespace boardgame {

Bishop::Bishop(PieceColor color, const Position& position) noexcept
    : GamePiece{color, position} {}

PieceType Bishop::getType() const noexcept {
    return PieceType::Bishop;
}

std::string Bishop::getName() const {
    return "Bishop";
}

char Bishop::getSymbol() const noexcept {
    return getColor() == PieceColor::White ? 'B' : 'b';
}

int Bishop::getPointValue() const noexcept {
    return 3;
}

bool Bishop::isValidMove(const Position& target, const Board& board) const {
    if (!canMoveToOrCapture(target, board)) {
        return false;
    }
    const Offset diff = target - getPosition();
    if (std::abs(diff.dRow) != std::abs(diff.dCol)) {
        return false;
    }
    return board.isPathClear(getPosition(), target);
}

std::unique_ptr<GamePiece> Bishop::clone() const {
    return std::make_unique<Bishop>(*this);
}

} 