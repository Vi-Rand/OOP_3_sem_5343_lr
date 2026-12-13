//
// Created by MECHREVO on 08.11.2026.
//

#include "ShieldStatus.h"
#include <stdexcept>
ShieldStatus::ShieldStatus(int amount) : amount_(amount) {
    if (amount_ <= 0) {
        throw std::invalid_argument("shield amount must be positive");
    }
}
StatusType ShieldStatus::getType() const {
    return StatusType::Shield;
}
std::string ShieldStatus::getName() const {
    return "Shield";
}
std::string ShieldStatus::getDescription() const {
    return "Shield (" + std::to_string(amount_) + ")";
}
void ShieldStatus::merge(const Status& other) {
    // несколько щитов - больше блокируемого урона
    amount_ += static_cast<const ShieldStatus&>(other).amount_;
}
bool ShieldStatus::blocksMovement() const {
    return false;
}
bool ShieldStatus::onAbilityAttempt() {
    return false;
}
int ShieldStatus::absorbDamage(int damage) {
    if (damage >= amount_) {
        int rest = damage - amount_;
        amount_ = 0;
        return rest;
    }
    amount_ -= damage;
    return 0;
}
int ShieldStatus::onTurnEnd() {
    return 0;
}
bool ShieldStatus::isExpired() const {
    return amount_ <= 0;
}
int ShieldStatus::getAmount() const {
    return amount_;
}
