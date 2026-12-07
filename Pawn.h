#ifndef PAWN_H
#define PAWN_H

#include "GamePiece.h"

namespace boardgame {

class Pawn final : public GamePiece {
public:
    Pawn(PieceColor color, const Position& position);
    ~Pawn() override = default;

    PieceType getType() const noexcept override;
    std::string getName() const override;
    char getSymbol() const noexcept override;
    int getPointValue() const noexcept override;
    bool isValidMove(const Position& target, const Board& board) const override;
    std::unique_ptr<GamePiece> clone() const override;
};

} 

#endif