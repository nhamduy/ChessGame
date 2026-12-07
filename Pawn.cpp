#include "Pawn.h"
#include "Board.h"

#include <cmath>
#include <stdexcept>

namespace boardgame {

Pawn::Pawn(PieceColor color, const Position& position)
    : GamePiece{color, position} {
    if (position.getRow() == 0 || position.getRow() == Position::BOARD_SIZE - 1) {
        throw std::invalid_argument(
            "Invalid Pawn placement at " + position.toAlgebraic() +
            ": Pawns cannot be placed on the first or last rank."
        );
    }
}

PieceType Pawn::getType() const noexcept {
    return PieceType::Pawn;
}

std::string Pawn::getName() const {
    return "Pawn";
}

char Pawn::getSymbol() const noexcept {
    return getColor() == PieceColor::White ? 'P' : 'p';
}

int Pawn::getPointValue() const noexcept {
    return 1;
}

bool Pawn::isValidMove(const Position& target, const Board& board) const {
    if (!canMoveToOrCapture(target, board)) {
        return false;
    }

    const int direction = (getColor() == PieceColor::White) ? 1 : -1;
    const int startRow = (getColor() == PieceColor::White) ? 1 : 6;
    const Offset diff = target - getPosition();
    const GamePiece* occupant = board.getPieceAt(target);

    // Di thang 1 o (o dich phai trong)
    if (diff.dCol == 0 && diff.dRow == direction) {
        return occupant == nullptr;
    }

    // Di thang 2 o tu vi tri xuat phat khi chua di chuyen (ca o giua va o dich phai trong)
    if (diff.dCol == 0 && diff.dRow == 2 * direction &&
        getPosition().getRow() == startRow && !hasMoved()) {
        return occupant == nullptr && board.isPathClear(getPosition(), target);
    }

    // An cheo 1 o ve phia truoc (o dic phai co quan doi phuong)
    if (std::abs(diff.dCol) == 1 && diff.dRow == direction) {
        return occupant != nullptr && occupant->getColor() != getColor();
    }

    return false;
}

std::unique_ptr<GamePiece> Pawn::clone() const {
    return std::make_unique<Pawn>(*this);
}

} 