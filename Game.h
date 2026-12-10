#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "GameExceptions.h"
#include "Move.h"
#include "Player.h"
#include "RuleStrategy.h"

#include <cstddef>
#include <iostream>
#include <map>
#include <memory>
#include <vector>

namespace boardgame {

    class MoveRollbackGuard {
    private:
        Board& targetBoard_;
        Board backupSnapshot_;
        bool committed_{ false };

    public:
        explicit MoveRollbackGuard(Board& board)
            : targetBoard_{ board }, backupSnapshot_{ board.clone() }, committed_{ false } {
        }

        ~MoveRollbackGuard() noexcept {
            if (!committed_) {
                targetBoard_.swap(backupSnapshot_);
            }
        }

        MoveRollbackGuard(const MoveRollbackGuard&) = delete;
        MoveRollbackGuard& operator=(const MoveRollbackGuard&) = delete;
        MoveRollbackGuard(MoveRollbackGuard&&) = delete;
        MoveRollbackGuard& operator=(MoveRollbackGuard&&) = delete;

        void commit() noexcept { committed_ = true; }
    };

    class Game {
    private:
        Board board_{};
        Player whitePlayer_{ "White Player", PieceColor::White };
        Player blackPlayer_{ "Black Player", PieceColor::Black };
        PieceColor currentTurn_{ PieceColor::White };
        bool isGameOver_{ false };
        std::vector<Move> moveHistory_{};
        std::unique_ptr<IRuleStrategy> ruleStrategy_{ std::make_unique<StandardRuleStrategy>() };

    public:
        Game() = default;
        explicit Game(
            Board initialBoard,
            PieceColor startingTurn = PieceColor::White,
            std::unique_ptr<IRuleStrategy> strategy = std::make_unique<StandardRuleStrategy>()
        );

        const Board& getBoard() const noexcept { return board_; }
        const Player& getWhitePlayer() const noexcept { return whitePlayer_; }
        const Player& getBlackPlayer() const noexcept { return blackPlayer_; }
        const Player& getCurrentPlayer() const noexcept;
        PieceColor getCurrentTurn() const noexcept { return currentTurn_; }
        bool isGameOver() const noexcept { return isGameOver_; }
        void endGame() noexcept { isGameOver_ = true; }
        const std::vector<Move>& getMoveHistory() const noexcept { return moveHistory_; }

        void setRuleStrategy(std::unique_ptr<IRuleStrategy> strategy);
        const IRuleStrategy& getRuleStrategy() const noexcept { return *ruleStrategy_; }

        void setupStandardBoard();
        void placeInitialPiece(std::unique_ptr<GamePiece> piece);
        void recordLoadedMove(const Move& move);
        void setCurrentTurn(PieceColor turn) noexcept { currentTurn_ = turn; }

        Move executeMoveWithRollback(const Position& from, const Position& to);

        std::size_t countCaptureMoves() const noexcept;

        std::size_t countCaptureMovesByColor(PieceColor color) const noexcept;

        std::map<PieceType, std::size_t> getMoveCountByPieceType() const;

        const GamePiece* findKingOnBoard(PieceColor color) const noexcept;

        void replayMoveHistory(std::ostream& os = std::cout) const;

        void simulateReplayOnBoard(const Board& initialBoard, std::ostream& os = std::cout) const;
    };

} 

#endif 