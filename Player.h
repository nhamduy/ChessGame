#ifndef PLAYER_H
#define PLAYER_H

#include "GamePiece.h"

#include <iostream>
#include <string>

namespace boardgame {

    class Player {
    private:
        std::string name_;
        PieceColor color_;

    public:
        Player(std::string name, PieceColor color);

        const std::string& getName() const noexcept { return name_; }
        PieceColor getColor() const noexcept { return color_; }

        void setName(std::string name);

        friend std::ostream& operator<<(std::ostream& os, const Player& player);
    };

} 

#endif 