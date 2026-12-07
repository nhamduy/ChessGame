#ifndef ROOK_H
#define ROOK_H

#include "GamePiece.h"

namespace boardgame {

class Rook final : public GamePiece {
public:
    Rook(PieceColor color, const Position& position) noexcept;
    ~Rook() override = default;

    PieceType getType() const noexcept override;
    std::string getName() const override;
    char getSymbol() const noexcept override;
    int getPointValue() const noexcept override;
    bool isValidMove(const Position& target, const Board& board) const override;
    std::unique_ptr<GamePiece> clone() const override;
};

} 

#endif 