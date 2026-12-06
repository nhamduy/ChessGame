#ifndef GAME_EXCEPTIONS_H
#define GAME_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace boardgame {

class GameException : public std::runtime_error {
public:
    explicit GameException(const std::string& message)
        : std::runtime_error{message} {}
    ~GameException() override = default;
};

class InvalidMoveException final : public GameException {
public:
    explicit InvalidMoveException(const std::string& message)
        : GameException{"[InvalidMove] " + message} {}
};

class GameOverException final : public GameException {
public:
    explicit GameOverException(const std::string& message)
        : GameException{"[GameOver] " + message} {}
};

class KingInCheckException final : public GameException {
public:
    explicit KingInCheckException(const std::string& message)
        : GameException{"[KingInCheck - Rollback Triggered] " + message} {}
};
class FileIOException final : public GameException {
public:
    explicit FileIOException(const std::string& message)
        : GameException{"[FileIOError] " + message} {}
};

}

#endif 