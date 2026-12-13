//
// Created by MECHREVO on 08.11.2026.
//

#include "BurnStatus.h"
#include <algorithm>
#include <stdexcept>
BurnStatus::BurnStatus(int turns, int damagePerTurn)
    : turns_(turns), damagePerTurn_(damagePerTurn) {
    if (turns_ <= 0) {
        throw std::invalid_argument("burn turns must be positive");
    }
    if (damagePerTurn_ < 0) {
        throw std::invalid_argument("burn damage must be non-negative");
    }
}
StatusType BurnStatus::getType() const {
    return StatusType::Burn;
}
std::string BurnStatus::getName() const {
    return "Burn";
}
std::string BurnStatus::getDescription() const {
    return "Burn (" + std::to_string(turns_) + " turn(s), "
           + std::to_string(damagePerTurn_) + " dmg)";
}
void BurnStatus::merge(const Status& other) {
    const BurnStatus& burn = static_cast<const BurnStatus&>(other);
    turns_ += burn.turns_;
    damagePerTurn_ = std::max(damagePerTurn_, burn.damagePerTurn_);
}
bool BurnStatus::blocksMovement() const {
    return false;
}
bool BurnStatus::onAbilityAttempt() {
    return false;
}
int BurnStatus::absorbDamage(int damage) {
    return damage;
}
int BurnStatus::onTurnEnd() {
    if (turns_ <= 0) {
        return 0;
    }
    --turns_;
    return damagePerTurn_;
}
bool BurnStatus::isExpired() const {
    return turns_ <= 0;
}
int BurnStatus::getAmount() const {
    return turns_;
}