#include "RuleStrategy.h"
#include "GameExceptions.h"

namespace boardgame {

std::string StandardRuleStrategy::getStrategyName() const {
    return "StandardRuleStrategy (Strict King Safety)";
}

void StandardRuleStrategy::validatePostMove(
    const Board& boardAfterMove,
    const Move& move
) const {
    if (boardAfterMove.isInCheck(move.getPlayerColor())) {
        throw KingInCheckException(
            "Move " + move.getFrom().toAlgebraic() + " -> " +
            move.getTo().toAlgebraic() +
            " leaves own King in check. Board state rolled back."
        );
    }
}

std::unique_ptr<IRuleStrategy> StandardRuleStrategy::clone() const {
    return std::make_unique<StandardRuleStrategy>(*this);
}

std::string CasualPracticeRuleStrategy::getStrategyName() const {
    return "CasualPracticeRuleStrategy (Free-Move Training Mode)";
}

void CasualPracticeRuleStrategy::validatePostMove(
    const Board& boardAfterMove,
    const Move& move
) const {
    if (boardAfterMove.findKing(move.getPlayerColor()) == nullptr) {
        throw InvalidMoveException("King is missing on the board.");
    }
}

std::unique_ptr<IRuleStrategy> CasualPracticeRuleStrategy::clone() const {
    return std::make_unique<CasualPracticeRuleStrategy>(*this);
}

} 