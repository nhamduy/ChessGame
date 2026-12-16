#include "Board.h"
#include "Game.h"
#include "GameExceptions.h"
#include "Move.h"
#include "PieceFactory.h"
#include "Position.h"
#include "ReplayStorage.h"
#include "RuleStrategy.h"

#include <iostream>
#include <memory>
#include <string>

namespace {

using namespace boardgame;

void runAutomatedArchitectureDemo() {
    std::cout << "========================================================\n";
    std::cout << "   DEMO 5 KICH BAN (USE CASES) - CHU DE 35 (C++20)      \n";
    std::cout << "========================================================\n\n";

    std::cout << "[UC01] Khoi tao ban co chien thuat qua PieceFactory...\n";
    Board tacticalBoard{};
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('K', Position{"e1"}));
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('R', Position{"e2"})); 
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('Q', Position{"d1"}));
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('B', Position{"f1"}));
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('N', Position{"g1"}));
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('P', Position{"d4"}));

    tacticalBoard.placePiece(PieceFactory::createFromSymbol('k', Position{"g8"}));
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('r', Position{"e8"})); 
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('b', Position{"c8"}));
    tacticalBoard.placePiece(PieceFactory::createFromSymbol('p', Position{"c5"}));

    Board initialSnapshot = tacticalBoard.clone();
    Game game{std::move(tacticalBoard), PieceColor::White};
    game.getBoard().display();

    std::cout << "\n[UC02] Kiem tra RAII Rollback khi Xe Trang (e2 -> a2) lam lo Vua:\n";
    try {
        game.executeMoveWithRollback(Position{"e2"}, Position{"a2"});
    } catch (const KingInCheckException& ex) {
        std::cout << " -> Bat ngoai le thanh cong: " << ex.what() << "\n";
        std::cout << " -> Xac nhan Xe Trang van o e2: "
                  << (game.getBoard().getPieceAt(Position{"e2"}) != nullptr ? "OK" : "FAILED")
                  << "\n";
    }

    std::cout << "\n[UC03] Thuc thi luot di & Doi RuleStrategy luc chay:\n";
    std::cout << "Chien luoc hien tai: " << game.getRuleStrategy().getStrategyName() << "\n";
    std::cout << " - Nuoc 1: " << game.executeMoveWithRollback(Position{"d4"}, Position{"c5"}) << "\n";
    std::cout << " - Nuoc 2: " << game.executeMoveWithRollback(Position{"e8"}, Position{"e2"}) << "\n";
    std::cout << " - Nuoc 3: " << game.executeMoveWithRollback(Position{"e1"}, Position{"e2"}) << "\n";

    game.setRuleStrategy(std::make_unique<CasualPracticeRuleStrategy>());
    std::cout << "Da chuyen sang chien luoc: " << game.getRuleStrategy().getStrategyName() << "\n";
    std::cout << " - Nuoc 4: " << game.executeMoveWithRollback(Position{"g8"}, Position{"f7"}) << "\n";

    std::cout << "\n[UC04] Thong ke bang thuat toan STL (<algorithm> & std::map):\n";
    const GamePiece* whiteKing = game.findKingOnBoard(PieceColor::White);
    if (whiteKing != nullptr) {
        std::cout << " - Vi tri Vua Trang (std::find_if): " << whiteKing->getPosition() << "\n";
    }
    std::cout << " - Tong so nuoc an quan (std::count_if): " << game.countCaptureMoves() << "\n";
    std::cout << " - Diem vat chat con lai cua Trang (std::accumulate): "
              << game.getBoard().calculateMaterialScore(PieceColor::White) << "\n";

    const auto moveByType = game.getMoveCountByPieceType();
    std::cout << " - So loai quan da tham gia di chuyen (std::map): " << moveByType.size() << "\n\n";

    game.replayMoveHistory(std::cout);

    std::cout << "\n[UC05] Luu va tai lai van dau tu file 'match_snapshot.txt':\n";
    const std::string saveFile = "match_snapshot.txt";
    ReplayStorage::saveGame(game, saveFile);
    Game loadedGame = ReplayStorage::loadGame(saveFile);
    std::cout << " -> Da tai thanh cong " << loadedGame.getMoveHistory().size()
              << " nuoc di va " << loadedGame.getBoard().getPieceCount() << " quan co!\n";
    loadedGame.getBoard().display();

    try {
        ReplayStorage::loadGame("non_existent_file.txt");
    } catch (const FileIOException& ex) {
        std::cout << " -> Kiem tra bat loi FileIOException: " << ex.what() << "\n";
    }

    (void)initialSnapshot;
}

}

int main() {
    try {
        runAutomatedArchitectureDemo();
    } catch (const std::exception& ex) {
        std::cerr << "Unhandled fatal error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}