#ifndef KING_H
#define KING_H

#include "GamePiece.h"

namespace boardgame {

class King final : public GamePiece {
public:
    King(PieceColor color, const Position& position) noexcept;
    ~King() override = default;

    PieceType getType() const noexcept override;
    std::string getName() const override;
    char getSymbol() const noexcept override;
    int getPointValue() const noexcept override;
    bool isValidMove(const Position& target, const Board& board) const override;
    std::unique_ptr<GamePiece> clone() const override;
};

} 

#endif