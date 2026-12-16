#ifndef GAME_PIECE_H
#define GAME_PIECE_H

#include "Position.h"

#include <memory>
#include <string>

namespace boardgame {

class Board;

enum class PieceColor {
    White,
    Black
};

enum class PieceType {
    King,
    Queen,
    Rook,
    Bishop,
    Knight,
    Pawn
};

class GamePiece {
private:
    PieceColor color_;
    Position position_;
    bool hasMoved_{false};

protected:
    GamePiece(const GamePiece&) = default;
    GamePiece& operator=(const GamePiece&) = default;
    GamePiece(GamePiece&&) noexcept = default;
    GamePiece& operator=(GamePiece&&) noexcept = default;

    bool canMoveToOrCapture(const Position& target, const Board& board) const noexcept;

public:
    GamePiece(PieceColor color, const Position& position) noexcept;
    virtual ~GamePiece() = default;

    PieceColor getColor() const noexcept { 
        return color_; 
    }
    const Position& getPosition() const noexcept { 
        return position_; 
    }
    bool hasMoved() const noexcept { 
        return hasMoved_; 
    }

    void updatePositionAfterMove(const Position& newPos) noexcept;

    virtual PieceType getType() const noexcept = 0;
    virtual std::string getName() const = 0;
    virtual char getSymbol() const noexcept = 0;
    virtual int getPointValue() const noexcept = 0;
    virtual bool isValidMove(const Position& target, const Board& board) const = 0;
    virtual std::unique_ptr<GamePiece> clone() const = 0;
};

} 

#endif 