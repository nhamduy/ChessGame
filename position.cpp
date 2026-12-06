#include "Position.h"

#include <stdexcept>

namespace boardgame {

Position::Position(int row, int col) : row_{row}, col_{col} {
    if (!isValid(row_, col_)) {
        throw std::out_of_range(
            "Invalid Position: (" + std::to_string(row_) + ", " +
            std::to_string(col_) + ") is outside the 8x8 board bounds [0..7]."
        );
    }
}

Position::Position(std::string_view algebraic) {
    if (algebraic.size() != 2) {
        throw std::invalid_argument(
            "Invalid algebraic notation '" + std::string{algebraic} +
            "': expected 2 characters (e.g., 'e4')."
        );
    }

    const char file = algebraic[0];
    const char rank = algebraic[1];

    int col = -1;
    if (file >= 'a' && file <= 'h') {
        col = file - 'a';
    } else if (file >= 'A' && file <= 'H') {
        col = file - 'A';
    }

    const int row = rank - '1';

    if (!isValid(row, col)) {
        throw std::out_of_range(
            "Algebraic position '" + std::string{algebraic} +
            "' is outside the 8x8 board bounds [a1..h8]."
        );
    }

    row_ = row;
    col_ = col;
}

void Position::setRow(int row) {
    if (!isValid(row, col_)) {
        throw std::out_of_range(
            "Invalid row " + std::to_string(row) + ": must be in [0..7]."
        );
    }
    row_ = row;
}

void Position::setCol(int col) {
    if (!isValid(row_, col)) {
        throw std::out_of_range(
            "Invalid col " + std::to_string(col) + ": must be in [0..7]."
        );
    }
    col_ = col;
}

std::string Position::toAlgebraic() const {
    std::string result{};
    result += static_cast<char>('a' + col_);
    result += static_cast<char>('1' + row_);
    return result;
}

Position Position::operator+(const Offset& delta) const {
    return Position{row_ + delta.dRow, col_ + delta.dCol};
}

Position Position::operator-(const Offset& delta) const {
    return Position{row_ - delta.dRow, col_ - delta.dCol};
}

Offset Position::operator-(const Position& other) const noexcept {
    return Offset{row_ - other.row_, col_ - other.col_};
}

bool Position::operator==(const Position& other) const noexcept {
    return row_ == other.row_ && col_ == other.col_;
}

bool Position::operator!=(const Position& other) const noexcept {
    return !(*this == other);
}

bool Position::operator<(const Position& other) const noexcept {
    if (row_ != other.row_) {
        return row_ < other.row_;
    }
    return col_ < other.col_;
}

std::ostream& operator<<(std::ostream& os, const Position& pos) {
    os << pos.toAlgebraic() << "(" << pos.row_ << "," << pos.col_ << ")";
    return os;
}

} 