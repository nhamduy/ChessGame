#include "Player.h"

#include <stdexcept>
#include <utility>

namespace boardgame {

    Player::Player(std::string name, PieceColor color)
        : name_{ std::move(name) }, color_{ color } {
        if (name_.empty()) {
            throw std::invalid_argument("Player name cannot be empty.");
        }
    }

    void Player::setName(std::string name) {
        if (name.empty()) {
            throw std::invalid_argument("Player name cannot be empty.");
        }
        name_ = std::move(name);
    }

    std::ostream& operator<<(std::ostream& os, const Player& player) {
        const char* colorStr = (player.color_ == PieceColor::White) ? "White" : "Black";
        os << player.name_ << " (" << colorStr << ")";
        return os;
    }

}