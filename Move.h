#ifndef MOVE_H
#define MOVE_H

#include "GamePiece.h"
#include "Position.h"

#include <iostream>
#include <string>

namespace boardgame {

    class Move {
    private:
        Position from_;
        Position to_;
        PieceType movedPieceType_;
        PieceColor playerColor_;
        bool isCapture_{ false };
        char capturedSymbol_{ '.' };

    public:
        Move(
            const Position& from,
            const Position& to,
            PieceType movedPieceType,
            PieceColor playerColor,
            bool isCapture = false,
            char capturedSymbol = '.'
        ) noexcept;

        const Position& getFrom() const noexcept { return from_; }
        const Position& getTo() const noexcept { return to_; }
        PieceType getMovedPieceType() const noexcept { return movedPieceType_; }
        PieceColor getPlayerColor() const noexcept { return playerColor_; }
        bool isCapture() const noexcept { return isCapture_; }
        char getCapturedSymbol() const noexcept { return capturedSymbol_; }

        std::string toString() const;

        bool operator==(const Move& other) const noexcept;
        bool operator!=(const Move& other) const noexcept;

        friend std::ostream& operator<<(std::ostream& os, const Move& move);
    };

}

#endif 