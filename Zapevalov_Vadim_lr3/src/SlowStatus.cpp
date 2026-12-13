//
// Created by MECHREVO on 08.11.2026.
//

#include "SlowStatus.h"
#include <stdexcept>

SlowStatus::SlowStatus(int turns) : turns_(turns) {
    if (turns_ <= 0) {
        throw std::invalid_argument("slow turns must be positive");
    }
}
StatusType SlowStatus::getType() const {
    return StatusType::Slow;
}
std::string SlowStatus::getName() const {
    return "Slow";
}
std::string SlowStatus::getDescription() const {
    return "Slow (" + std::to_string(turns_) + " turn(s))";
}
void SlowStatus::merge(const Status& other) {
    // несколько замедлений - несколько ходов
    turns_ += static_cast<const SlowStatus&>(other).turns_;
}
bool SlowStatus::blocksMovement() const {
    return true;
}
bool SlowStatus::onAbilityAttempt() {
    return false;
}
int SlowStatus::absorbDamage(int damage) {
    return damage;
}
int SlowStatus::onTurnEnd() {
    --turns_;
    return 0;
}
bool SlowStatus::isExpired() const {
    return turns_ <= 0;
}
int SlowStatus::getAmount() const {
    return turns_;
}