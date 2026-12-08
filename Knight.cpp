#include "Knight.h"

#include <cmath>

namespace boardgame {

Knight::Knight(PieceColor color, const Position& position) noexcept
    : GamePiece{color, position} {}

PieceType Knight::getType() const noexcept {
    return PieceType::Knight;
}

std::string Knight::getName() const {
    return "Knight";
}

char Knight::getSymbol() const noexcept {
    return getColor() == PieceColor::White ? 'N' : 'n';
}

int Knight::getPointValue() const noexcept {
    return 3;
}

bool Knight::isValidMove(const Position& target, const Board& board) const {
    if (!canMoveToOrCapture(target, board)) {
        return false;
    }
    const Offset diff = target - getPosition();
    const int dRow = std::abs(diff.dRow);
    const int dCol = std::abs(diff.dCol);
    return (dRow == 2 && dCol == 1) || (dRow == 1 && dCol == 2);
}

std::unique_ptr<GamePiece> Knight::clone() const {
    return std::make_unique<Knight>(*this);
}

} 