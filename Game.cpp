#include "Game.h"
#include "PieceFactory.h"

#include <algorithm>
#include <stdexcept>

namespace boardgame {

    Game::Game(
        Board initialBoard,
        PieceColor startingTurn,
        std::unique_ptr<IRuleStrategy> strategy
    )
        : board_{ std::move(initialBoard) },
        currentTurn_{ startingTurn },
        isGameOver_{ false },
        moveHistory_{},
        ruleStrategy_{ std::move(strategy) } {
        if (ruleStrategy_ == nullptr) {
            throw std::invalid_argument("RuleStrategy cannot be null.");
        }
    }

    const Player& Game::getCurrentPlayer() const noexcept {
        return (currentTurn_ == PieceColor::White) ? whitePlayer_ : blackPlayer_;
    }

    void Game::setRuleStrategy(std::unique_ptr<IRuleStrategy> strategy) {
        if (strategy == nullptr) {
            throw std::invalid_argument("Cannot set a null RuleStrategy.");
        }
        ruleStrategy_ = std::move(strategy);
    }

    void Game::setupStandardBoard() {
        Board freshBoard{};
        const PieceType backRank[8] = {
            PieceType::Rook, PieceType::Knight, PieceType::Bishop, PieceType::Queen,
            PieceType::King, PieceType::Bishop, PieceType::Knight, PieceType::Rook
        };

        for (int col = 0; col < Position::BOARD_SIZE; ++col) {
            freshBoard.placePiece(
                PieceFactory::createPiece(backRank[col], PieceColor::White, Position{ 0, col })
            );
            freshBoard.placePiece(
                PieceFactory::createPiece(PieceType::Pawn, PieceColor::White, Position{ 1, col })
            );
            freshBoard.placePiece(
                PieceFactory::createPiece(PieceType::Pawn, PieceColor::Black, Position{ 6, col })
            );
            freshBoard.placePiece(
                PieceFactory::createPiece(backRank[col], PieceColor::Black, Position{ 7, col })
            );
        }

        board_.swap(freshBoard);
        moveHistory_.clear();
        currentTurn_ = PieceColor::White;
        isGameOver_ = false;
    }

    void Game::placeInitialPiece(std::unique_ptr<GamePiece> piece) {
        if (!moveHistory_.empty() || isGameOver_) {
            throw std::logic_error(
                "Cannot place initial pieces after the match has already started or ended."
            );
        }
        board_.placePiece(std::move(piece));
    }

    void Game::recordLoadedMove(const Move& move) {
        moveHistory_.push_back(move);
    }

    Move Game::executeMoveWithRollback(const Position& from, const Position& to) {
        if (isGameOver_) {
            throw GameOverException(
                "Cannot execute move " + from.toAlgebraic() + " -> " +
                to.toAlgebraic() + ": the game is already over."
            );
        }

        const GamePiece* sourcePiece = board_.getPieceAt(from);
        if (sourcePiece == nullptr) {
            throw InvalidMoveException(
                "No piece at source position " + from.toAlgebraic() + "."
            );
        }

        if (sourcePiece->getColor() != currentTurn_) {
            const std::string turnName =
                (currentTurn_ == PieceColor::White) ? "White" : "Black";
            throw InvalidMoveException(
                "Turn violation: it is currently " + turnName + "'s turn."
            );
        }

        const PieceType movedType = sourcePiece->getType();
        const PieceColor movedColor = sourcePiece->getColor();

        const GamePiece* targetOccupant = board_.getPieceAt(to);
        const bool isCapture = (targetOccupant != nullptr);
        const char capturedSym = isCapture ? targetOccupant->getSymbol() : '.';

        Move recordedMove{ from, to, movedType, movedColor, isCapture, capturedSym };

        MoveRollbackGuard rollbackGuard{ board_ };

        board_.movePiece(from, to);

        ruleStrategy_->validatePostMove(board_, recordedMove);
        moveHistory_.push_back(recordedMove);

        rollbackGuard.commit();
        currentTurn_ = (currentTurn_ == PieceColor::White)
            ? PieceColor::Black
            : PieceColor::White;

        return recordedMove;
    }

    std::size_t Game::countCaptureMoves() const noexcept {
        return static_cast<std::size_t>(
            std::count_if(
                moveHistory_.begin(),
                moveHistory_.end(),
                [](const Move& move) { return move.isCapture(); }
            )
            );
    }

    std::size_t Game::countCaptureMovesByColor(PieceColor color) const noexcept {
        return static_cast<std::size_t>(
            std::count_if(
                moveHistory_.begin(),
                moveHistory_.end(),
                [color](const Move& move) {
                    return move.isCapture() && move.getPlayerColor() == color;
                }
            )
            );
    }

    std::map<PieceType, std::size_t> Game::getMoveCountByPieceType() const {
        std::map<PieceType, std::size_t> counts{};
        std::for_each(
            moveHistory_.begin(),
            moveHistory_.end(),
            [&counts](const Move& move) {
                ++counts[move.getMovedPieceType()];
            }
        );
        return counts;
    }

    const GamePiece* Game::findKingOnBoard(PieceColor color) const noexcept {
        return board_.findKing(color);
    }

    void Game::replayMoveHistory(std::ostream& os) const {
        os << "=== REPLAY MOVE HISTORY (" << moveHistory_.size() << " moves) ===\n";
        std::size_t stepNumber = 1;
        std::for_each(
            moveHistory_.begin(),
            moveHistory_.end(),
            [&os, &stepNumber](const Move& move) {
                os << "Step " << stepNumber++ << ": " << move << '\n';
            }
        );
    }

    void Game::simulateReplayOnBoard(const Board& initialBoard, std::ostream& os) const {
        Board replayBoard = initialBoard.clone();
        os << "=== INITIAL BOARD STATE ===\n";
        replayBoard.display(os);

        std::size_t stepNumber = 1;
        std::for_each(
            moveHistory_.begin(),
            moveHistory_.end(),
            [&replayBoard, &os, &stepNumber](const Move& move) {
                os << "\n--- Replay Step " << stepNumber++ << ": " << move << " ---\n";
                replayBoard.movePiece(move.getFrom(), move.getTo());
                replayBoard.display(os);
            }
        );
    }

}