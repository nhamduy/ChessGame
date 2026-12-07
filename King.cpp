#include "King.h"

#include <cmath>

namespace boardgame {

King::King(PieceColor color, const Position& position) noexcept
    : GamePiece{color, position} {}

PieceType King::getType() const noexcept {
    return PieceType::King;
}

std::string King::getName() const {
    return "King";
}

char King::getSymbol() const noexcept {
    return getColor() == PieceColor::White ? 'K' : 'k';
}

int King::getPointValue() const noexcept {
    return 1000;
}

bool King::isValidMove(const Position& target, const Board& board) const {
    if (!canMoveToOrCapture(target, board)) {
        return false;
    }
    const Offset diff = target - getPosition();
    const int dRow = std::abs(diff.dRow);
    const int dCol = std::abs(diff.dCol);
    return dRow <= 1 && dCol <= 1 && (dRow + dCol > 0);
}

std::unique_ptr<GamePiece> King::clone() const {
    return std::make_unique<King>(*this);
}

} 