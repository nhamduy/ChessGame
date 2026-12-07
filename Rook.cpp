#include "Rook.h"
#include "Board.h"

namespace boardgame {

Rook::Rook(PieceColor color, const Position& position) noexcept
    : GamePiece{color, position} {}

PieceType Rook::getType() const noexcept {
    return PieceType::Rook;
}

std::string Rook::getName() const {
    return "Rook";
}

char Rook::getSymbol() const noexcept {
    return getColor() == PieceColor::White ? 'R' : 'r';
}

int Rook::getPointValue() const noexcept {
    return 5;
}

bool Rook::isValidMove(const Position& target, const Board& board) const {
    if (!canMoveToOrCapture(target, board)) {
        return false;
    }
    const Offset diff = target - getPosition();
    if (diff.dRow != 0 && diff.dCol != 0) {
        return false;
    }
    return board.isPathClear(getPosition(), target);
}

std::unique_ptr<GamePiece> Rook::clone() const {
    return std::make_unique<Rook>(*this);
}

}