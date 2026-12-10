#include "PieceFactory.h"
#include "Bishop.h"
#include "GameExceptions.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Queen.h"
#include "Rook.h"

#include <cctype>
#include <stdexcept>
#include <string>

namespace boardgame {

    std::unique_ptr<GamePiece> PieceFactory::createPiece(
        PieceType type,
        PieceColor color,
        const Position& position
    ) {
        switch (type) {
        case PieceType::King:
            return std::make_unique<King>(color, position);
        case PieceType::Queen:
            return std::make_unique<Queen>(color, position);
        case PieceType::Rook:
            return std::make_unique<Rook>(color, position);
        case PieceType::Bishop:
            return std::make_unique<Bishop>(color, position);
        case PieceType::Knight:
            return std::make_unique<Knight>(color, position);
        case PieceType::Pawn:
            return std::make_unique<Pawn>(color, position);
        }
        throw std::invalid_argument("Unsupported PieceType in PieceFactory::createPiece.");
    }

    std::unique_ptr<GamePiece> PieceFactory::createFromSymbol(
        char symbol,
        const Position& position
    ) {
        const PieceColor color = std::isupper(static_cast<unsigned char>(symbol))
            ? PieceColor::White
            : PieceColor::Black;
        const char upperSym = static_cast<char>(
            std::toupper(static_cast<unsigned char>(symbol))
            );

        switch (upperSym) {
        case 'K': return createPiece(PieceType::King, color, position);
        case 'Q': return createPiece(PieceType::Queen, color, position);
        case 'R': return createPiece(PieceType::Rook, color, position);
        case 'B': return createPiece(PieceType::Bishop, color, position);
        case 'N': return createPiece(PieceType::Knight, color, position);
        case 'P': return createPiece(PieceType::Pawn, color, position);
        default:
            throw InvalidMoveException(
                "Unknown piece symbol '" + std::string(1, symbol) + "' in PieceFactory."
            );
        }
    }

} 