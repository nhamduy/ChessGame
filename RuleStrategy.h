#ifndef RULE_STRATEGY_H
#define RULE_STRATEGY_H

#include "Board.h"
#include "Move.h"

#include <memory>
#include <string>

namespace boardgame {

class IRuleStrategy {
public:
    virtual ~IRuleStrategy() = default;

    virtual std::string getStrategyName() const = 0;
    virtual void validatePostMove(const Board& boardAfterMove, const Move& move) const = 0;
    virtual std::unique_ptr<IRuleStrategy> clone() const = 0;
};

class StandardRuleStrategy final : public IRuleStrategy {
public:
    std::string getStrategyName() const override;
    void validatePostMove(const Board& boardAfterMove, const Move& move) const override;
    std::unique_ptr<IRuleStrategy> clone() const override;
};

class CasualPracticeRuleStrategy final : public IRuleStrategy {
public:
    std::string getStrategyName() const override;
    void validatePostMove(const Board& boardAfterMove, const Move& move) const override;
    std::unique_ptr<IRuleStrategy> clone() const override;
};

}

#endif 