//
// Created by MECHREVO on 08.11.2026.
//

#include "OverloadStatus.h"

StatusType OverloadStatus::getType() const {
    return StatusType::Overload;
}
std::string OverloadStatus::getName() const {
    return "Overload";
}
std::string OverloadStatus::getDescription() const {
    return "Overload (next ability fails)";
}
void OverloadStatus::merge(const Status& other) {
    // повторная перегрузка ничего не меняет: все равно сработает один раз
    (void)other;
}
bool OverloadStatus::blocksMovement() const {
    return false;
}
bool OverloadStatus::onAbilityAttempt() {
    used_ = true;
    return true;
}
int OverloadStatus::absorbDamage(int damage) {
    return damage;
}
int OverloadStatus::onTurnEnd() {
    return 0;
}
bool OverloadStatus::isExpired() const {
    return used_;
}
int OverloadStatus::getAmount() const {
    return used_ ? 0 : 1;
}