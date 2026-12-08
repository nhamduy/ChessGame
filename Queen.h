#ifndef QUEEN_H
#define QUEEN_H

#include "GamePiece.h"

namespace boardgame {

class Queen final : public GamePiece {
public:
    Queen(PieceColor color, const Position& position) noexcept;
    ~Queen() override = default;

    PieceType getType() const noexcept override;
    std::string getName() const override;
    char getSymbol() const noexcept override;
    int getPointValue() const noexcept override;
    bool isValidMove(const Position& target, const Board& board) const override;
    std::unique_ptr<GamePiece> clone() const override;
};

}

#endif 