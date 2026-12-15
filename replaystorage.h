#ifndef REPLAY_STORAGE_H
#define REPLAY_STORAGE_H

#include "Game.h"

#include <string>

namespace boardgame {


class ReplayStorage {
public:
    ReplayStorage() = delete;

    static void saveGame(const Game& game, const std::string& filePath);
    static Game loadGame(const std::string& filePath);
};

} 

#endif 