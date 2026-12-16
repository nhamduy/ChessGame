#include "GamePiece.h"
#include "Board.h"

namespace boardgame {
//HAM KHOI TAO CO NHIEM VU THIET LAP TRANG THAI BAN DAU
GamePiece::GamePiece(PieceColor color, const Position& position) noexcept
    : color_{color}, position_{position}, hasMoved_{false} {}

bool GamePiece::canMoveToOrCapture(const Position& target, const Board& board) const noexcept {
    if (target == position_) {
        return false;
    }
    const GamePiece* occupant = board.getPieceAt(target);
    if (occupant == nullptr) {
        return true;
    }
    return occupant->getColor() != color_;
}

void GamePiece::updatePositionAfterMove(const Position& newPos) noexcept {
    position_ = newPos;
    hasMoved_ = true;
}

}