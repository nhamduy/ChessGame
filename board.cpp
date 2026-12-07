#include "Board.h"
#include "GameExceptions.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace boardgame {

Board Board::clone() const {
    Board copy{};
    copy.pieces_.reserve(pieces_.size());
    for (const auto& piece : pieces_) {
        if (piece != nullptr) {
            copy.pieces_.push_back(piece->clone());
        }
    }
    return copy;
}

void Board::placePiece(std::unique_ptr<GamePiece> piece) {
    if (piece == nullptr) {
        throw std::invalid_argument("Cannot place a null GamePiece on the board.");
    }
    const Position& pos = piece->getPosition();
    if (getPieceAt(pos) != nullptr) {
        throw std::logic_error(
            "Square " + pos.toAlgebraic() + " is already occupied."
        );
    }
    if (piece->getType() == PieceType::King && findKing(piece->getColor()) != nullptr) {
        throw std::logic_error(
            "Cannot place more than one King of the same color on the board."
        );
    }
    pieces_.push_back(std::move(piece));
}

const GamePiece* Board::getPieceAt(const Position& pos) const noexcept {
    const auto it = std::find_if(
        pieces_.begin(),
        pieces_.end(),
        [&pos](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr && p->getPosition() == pos;
        }
    );
    return (it != pieces_.end()) ? it->get() : nullptr;
}

GamePiece* Board::findPieceMutable(const Position& pos) noexcept {
    const auto it = std::find_if(
        pieces_.begin(),
        pieces_.end(),
        [&pos](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr && p->getPosition() == pos;
        }
    );
    return (it != pieces_.end()) ? it->get() : nullptr;
}

const GamePiece* Board::findKing(PieceColor color) const noexcept {
    const auto it = std::find_if(
        pieces_.begin(),
        pieces_.end(),
        [color](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr &&
                   p->getColor() == color &&
                   p->getType() == PieceType::King;
        }
    );
    return (it != pieces_.end()) ? it->get() : nullptr;
}

bool Board::isSquareAttacked(const Position& target, PieceColor attackerColor) const noexcept {
    return std::any_of(
        pieces_.begin(),
        pieces_.end(),
        [this, &target, attackerColor](const std::unique_ptr<GamePiece>& p) {
            return p != nullptr &&
                   p->getColor() == attackerColor &&
                   p->isValidMove(target, *this);
        }
    );
}

bool Board::isInCheck(PieceColor kingColor) const {
    const GamePiece* king = findKing(kingColor);
    if (king == nullptr) {
        throw std::logic_error("Board invariant violated: King not found on the board.");
    }
    const PieceColor opponentColor =
        (kingColor == PieceColor::White) ? PieceColor::Black : PieceColor::White;
    return isSquareAttacked(king->getPosition(), opponentColor);
}

bool Board::isPathClear(const Position& from, const Position& to) const noexcept {
    const Offset diff = to - from;

    const int stepRow = (diff.dRow == 0) ? 0 : (diff.dRow > 0 ? 1 : -1);
    const int stepCol = (diff.dCol == 0) ? 0 : (diff.dCol > 0 ? 1 : -1);

    if (diff.dRow != 0 && diff.dCol != 0 && std::abs(diff.dRow) != std::abs(diff.dCol)) {
        return false;
    }

    int curRow = from.getRow() + stepRow;
    int curCol = from.getCol() + stepCol;

    while (curRow != to.getRow() || curCol != to.getCol()) {
        if (getPieceAt(Position{curRow, curCol}) != nullptr) {
            return false;
        }
        curRow += stepRow;
        curCol += stepCol;
    }
    return true;
}

void Board::movePiece(const Position& from, const Position& to) {
    GamePiece* movingPiece = findPieceMutable(from);
    if (movingPiece == nullptr) {
        throw InvalidMoveException(
            "No piece found at source square " + from.toAlgebraic() + "."
        );
    }

    if (!movingPiece->isValidMove(to, *this)) {
        throw InvalidMoveException(
            "Illegal move for " + movingPiece->getName() + " from " +
            from.toAlgebraic() + " to " + to.toAlgebraic() + "."
        );
    }

    const GamePiece* targetOccupant = getPieceAt(to);
    if (targetOccupant != nullptr && targetOccupant->getType() == PieceType::King) {
        throw InvalidMoveException(
            "Cannot capture a King directly at square " + to.toAlgebraic() + "."
        );
    }

    std::erase_if(pieces_, [&to](const std::unique_ptr<GamePiece>& p) {
        return p != nullptr && p->getPosition() == to;
    });

    movingPiece->updatePositionAfterMove(to);
}

int Board::calculateMaterialScore(PieceColor color) const noexcept {
    return std::accumulate(
        pieces_.begin(),
        pieces_.end(),
        0,
        [color](int sum, const std::unique_ptr<GamePiece>& piece) {
            if (piece != nullptr && piece->getColor() == color &&
                piece->getType() != PieceType::King) {
                return sum + piece->getPointValue();
            }
            return sum;
        }
    );
}

void Board::display(std::ostream& os) const {
    os << "  a b c d e f g h\n";
    for (int r = Position::BOARD_SIZE - 1; r >= 0; --r) {
        os << (r + 1) << ' ';
        for (int c = 0; c < Position::BOARD_SIZE; ++c) {
            const GamePiece* piece = getPieceAt(Position{r, c});
            os << (piece != nullptr ? piece->getSymbol() : '.') << ' ';
        }
        os << (r + 1) << '\n';
    }
    os << "  a b c d e f g h\n";
}

} 