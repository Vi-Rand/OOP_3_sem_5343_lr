//
// Created by MECHREVO on 08.11.2026.
//

#include "HealAbility.h"
#include <memory>
#include "Robot.h"
#include "ShieldStatus.h"
#include "World.h"
namespace {
    constexpr int BaseHealAmount = 25;
    constexpr int EnergyCost = 10;
    constexpr int HealGrowth = 10;
}

HealAbility::HealAbility() : healAmount_(BaseHealAmount) {
}
AbilityType HealAbility::getType() const {
    return AbilityType::Heal;
}
std::string HealAbility::getName() const {
    return "Heal";
}
std::string HealAbility::getDescription() const {
    return "Heal [cost " + std::to_string(EnergyCost) + "]: restores " + std::to_string(healAmount_)
           + " HP, overheal becomes Shield";
}
int HealAbility::getEnergyCost() const {
    return EnergyCost;
}
bool HealAbility::needsTarget() const {
    return false;
}
bool HealAbility::canUse(const Robot& user, const World& world, const Position& target) const {
    (void)user; (void)world; (void)target;
    return true;
}
void HealAbility::use(Robot& user, World& world, const Position& target) {
    (void)target;
    int healed = world.healRobot(user, user, healAmount_);
    // сколько лечения не влезло - столько в щит
    int overflow = healAmount_ - healed;
    if (overflow > 0) {
        world.addStatusTo(user, std::make_unique<ShieldStatus>(overflow));
    }
}
bool HealAbility::canUpgrade() const {
    return true;
}
void HealAbility::upgrade() {
    healAmount_ += HealGrowth;
    ++upgradeCount_;
}
std::string HealAbility::getUpgradeDescription() const {
    return "Heal: restores " + std::to_string(healAmount_) + " -> "
           + std::to_string(healAmount_ + HealGrowth) + " HP";
}

int HealAbility::getUpgradeCount() const {
    return upgradeCount_;
}