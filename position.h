#ifndef POSITION_H
#define POSITION_H

#include <iostream>
#include <string>
#include <string_view>

namespace boardgame {

struct Offset {
    int dRow{0};
    int dCol{0};

    constexpr bool operator==(const Offset& other) const noexcept {
        return dRow == other.dRow && dCol == other.dCol;
    }

    constexpr bool operator!=(const Offset& other) const noexcept {
        return !(*this == other);
    }
};

class Position {
private:
    int row_{0};
    int col_{0};

public:
    static constexpr int BOARD_SIZE = 8;

    static constexpr bool isValid(int row, int col) noexcept {
        return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
    }

    Position(int row, int col);
    explicit Position(std::string_view algebraic);

    int getRow() const noexcept { 
        return row_; 
    }
    int getCol() const noexcept { 
        return col_; 
    }

    void setRow(int row);
    void setCol(int col);

    std::string toAlgebraic() const;

    Position operator+(const Offset& delta) const;
    Position operator-(const Offset& delta) const;
    Offset operator-(const Position& other) const noexcept;

    bool operator==(const Position& other) const noexcept;
    bool operator!=(const Position& other) const noexcept;
    bool operator<(const Position& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Position& pos);
};

} 

#endif 