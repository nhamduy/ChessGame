#include "ReplayStorage.h"
#include "GameExceptions.h"
#include "PieceFactory.h"

#include <fstream>
#include <sstream>

namespace boardgame {

namespace {

char pieceTypeToChar(PieceType type) noexcept {
    switch (type) {
        case PieceType::King:   return 'K';
        case PieceType::Queen:  return 'Q';
        case PieceType::Rook:   return 'R';
        case PieceType::Bishop: return 'B';
        case PieceType::Knight: return 'N';
        case PieceType::Pawn:   return 'P';
    }
    return '?';
}

PieceType charToPieceType(char ch) {
    switch (ch) {
        case 'K': return PieceType::King;
        case 'Q': return PieceType::Queen;
        case 'R': return PieceType::Rook;
        case 'B': return PieceType::Bishop;
        case 'N': return PieceType::Knight;
        case 'P': return PieceType::Pawn;
        default:
            throw FileIOException(
                "Corrupted move piece type '" + std::string(1, ch) + "' in replay file."
            );
    }
}

}

void ReplayStorage::saveGame(const Game& game, const std::string& filePath) {
    std::ofstream out{filePath};
    if (!out.is_open()) {
        throw FileIOException("Cannot open file for writing: " + filePath);
    } 

    out << "TURN " << (game.getCurrentTurn() == PieceColor::White ? 'W' : 'B') << '\n';
    out << "PIECES " << game.getBoard().getPieceCount() << '\n';

    for (int r = 0; r < Position::BOARD_SIZE; ++r) {
        for (int c = 0; c < Position::BOARD_SIZE; ++c) {
            const Position pos{r, c};
            const GamePiece* piece = game.getBoard().getPieceAt(pos);
            if (piece != nullptr) {
                out << piece->getSymbol() << ' ' << pos.toAlgebraic() << ' '
                    << (piece->hasMoved() ? 1 : 0) << '\n';
            }
        }
    }

    const auto& history = game.getMoveHistory();
    out << "MOVES " << history.size() << '\n';
    for (const auto& move : history) {
        out << (move.getPlayerColor() == PieceColor::White ? 'W' : 'B') << ' '
            << pieceTypeToChar(move.getMovedPieceType()) << ' '
            << move.getFrom().toAlgebraic() << ' '
            << move.getTo().toAlgebraic() << ' '
            << (move.isCapture() ? 1 : 0) << ' '
            << move.getCapturedSymbol() << '\n';
    }

    if (!out.good()) {
        throw FileIOException("Failed while writing data to file: " + filePath);
    }
}

Game ReplayStorage::loadGame(const std::string& filePath) {
    std::ifstream in{filePath};
    if (!in.is_open()) {
        throw FileIOException("Cannot open file for reading: " + filePath);
    }

    std::string headerTag{};
    char turnChar{'W'};
    if (!(in >> headerTag >> turnChar) || headerTag != "TURN" ||
        (turnChar != 'W' && turnChar != 'B')) {
        throw FileIOException("Invalid TURN header in file: " + filePath);
    }
    const PieceColor turn = (turnChar == 'W') ? PieceColor::White : PieceColor::Black;

    std::size_t pieceCount = 0;
    if (!(in >> headerTag >> pieceCount) || headerTag != "PIECES") {
        throw FileIOException("Invalid PIECES header in file: " + filePath);
    }

    Board loadedBoard{};
    for (std::size_t i = 0; i < pieceCount; ++i) {
        char symbol{};
        std::string squareStr{};
        int movedFlag = 0;
        if (!(in >> symbol >> squareStr >> movedFlag)) {
            throw FileIOException("Corrupted piece entry in file: " + filePath);
        }
        try {
            Position pos{squareStr};
            auto piece = PieceFactory::createFromSymbol(symbol, pos);
            if (movedFlag != 0) {
                piece->updatePositionAfterMove(pos);
            }
            loadedBoard.placePiece(std::move(piece));
        } catch (const std::exception& ex) {
            throw FileIOException(
                "Invalid piece data in '" + filePath + "': " + ex.what()
            );
        }
    }

    std::size_t moveCount = 0;
    if (!(in >> headerTag >> moveCount) || headerTag != "MOVES") {
        throw FileIOException("Invalid MOVES header in file: " + filePath);
    }

    Game loadedGame{std::move(loadedBoard), turn};
    for (std::size_t i = 0; i < moveCount; ++i) {
        char colorCh{};
        char typeCh{};
        std::string fromStr{};
        std::string toStr{};
        int captureFlag = 0;
        char capturedSym{'.'};

        if (!(in >> colorCh >> typeCh >> fromStr >> toStr >> captureFlag >> capturedSym)) {
            throw FileIOException("Corrupted move record in file: " + filePath);
        }

        const PieceColor moveColor =
            (colorCh == 'W') ? PieceColor::White : PieceColor::Black;
        const PieceType moveType = charToPieceType(typeCh);

        try {
            Position fromPos{fromStr};
            Position toPos{toStr};
            loadedGame.recordLoadedMove(
                Move{fromPos, toPos, moveType, moveColor, captureFlag != 0, capturedSym}
            );
        } catch (const std::exception& ex) {
            throw FileIOException(
                "Invalid move coordinates in '" + filePath + "': " + ex.what()
            );
        }
    }

    return loadedGame;
}

}