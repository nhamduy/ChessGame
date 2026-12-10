#ifndef PIECE_FACTORY_H
#define PIECE_FACTORY_H

#include "GamePiece.h"
#include "Position.h"

#include <memory>

namespace boardgame {

    class PieceFactory {
    public:
        PieceFactory() = delete;

        static std::unique_ptr<GamePiece> createPiece(
            PieceType type,
            PieceColor color,
            const Position& position
        );

        static std::unique_ptr<GamePiece> createFromSymbol(
            char symbol,
            const Position& position
        );
    };

} 

#endif 