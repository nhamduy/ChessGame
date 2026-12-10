#include "Move.h"

namespace boardgame {

    namespace {

        std::string pieceTypeToString(PieceType type) {
            switch (type) {
            case PieceType::King:   return "King";
            case PieceType::Queen:  return "Queen";
            case PieceType::Rook:   return "Rook";
            case PieceType::Bishop: return "Bishop";
            case PieceType::Knight: return "Knight";
            case PieceType::Pawn:   return "Pawn";
            }
            return "Unknown";
        }

    } // namespace

    Move::Move(
        const Position& from,
        const Position& to,
        PieceType movedPieceType,
        PieceColor playerColor,
        bool isCapture,
        char capturedSymbol
    ) noexcept
        : from_{ from },
        to_{ to },
        movedPieceType_{ movedPieceType },
        playerColor_{ playerColor },
        isCapture_{ isCapture },
        capturedSymbol_{ capturedSymbol } {
    }

    std::string Move::toString() const {
        const std::string colorStr = (playerColor_ == PieceColor::White) ? "White" : "Black";
        std::string desc = "[" + colorStr + "] " + pieceTypeToString(movedPieceType_) +
            ": " + from_.toAlgebraic() + " -> " + to_.toAlgebraic();
        if (isCapture_) {
            desc += " (captures '";
            desc += capturedSymbol_;
            desc += "')";
        }
        return desc;
    }

    bool Move::operator==(const Move& other) const noexcept {
        return from_ == other.from_ &&
            to_ == other.to_ &&
            movedPieceType_ == other.movedPieceType_ &&
            playerColor_ == other.playerColor_ &&
            isCapture_ == other.isCapture_ &&
            capturedSymbol_ == other.capturedSymbol_;
    }

    bool Move::operator!=(const Move& other) const noexcept {
        return !(*this == other);
    }

    std::ostream& operator<<(std::ostream& os, const Move& move) {
        os << move.toString();
        return os;
    }

}