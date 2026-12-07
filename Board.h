#ifndef BOARD_H
#define BOARD_H

#include "GamePiece.h"
#include "Position.h"

#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

namespace boardgame {

class Board {
private:
    std::vector<std::unique_ptr<GamePiece>> pieces_{};

    GamePiece* findPieceMutable(const Position& pos) noexcept;

public:
    Board() = default;
    ~Board() = default;

    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;
    Board(Board&&) noexcept = default;
    Board& operator=(Board&&) noexcept = default;

    void swap(Board& other) noexcept { pieces_.swap(other.pieces_); }

    Board clone() const;

    void placePiece(std::unique_ptr<GamePiece> piece);
    const GamePiece* getPieceAt(const Position& pos) const noexcept;

    const GamePiece* findKing(PieceColor color) const noexcept;

    bool isSquareAttacked(const Position& target, PieceColor attackerColor) const noexcept;
    bool isInCheck(PieceColor kingColor) const;

    bool isPathClear(const Position& from, const Position& to) const noexcept;
    void movePiece(const Position& from, const Position& to);

    std::size_t getPieceCount() const noexcept { return pieces_.size(); }
    int calculateMaterialScore(PieceColor color) const noexcept;

    void display(std::ostream& os = std::cout) const;
};

} 

#endif 