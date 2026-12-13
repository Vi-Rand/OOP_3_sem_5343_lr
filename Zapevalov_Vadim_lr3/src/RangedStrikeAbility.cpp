//
// Created by MECHREVO on 08.11.2026.
//

#include "RangedStrikeAbility.h"
#include <memory>
#include "BurnStatus.h"
#include "Robot.h"
#include "World.h"

namespace {
    constexpr int BaseRange = 3;
    constexpr int BaseDamage = 20;
    constexpr int EnergyCost = 8;
    constexpr int DamageGrowth = 10;

    constexpr int BurnTurns = 3;
    constexpr int BurnDamage = 5;
}

RangedStrikeAbility::RangedStrikeAbility() : range_(BaseRange), damage_(BaseDamage) {
}
AbilityType RangedStrikeAbility::getType() const {
    return AbilityType::RangedStrike;
}
std::string RangedStrikeAbility::getName() const {
    return "Ranged Strike";
}
std::string RangedStrikeAbility::getDescription() const {
    return "Ranged Strike [cost " + std::to_string(EnergyCost) + "]: " + std::to_string(damage_)
           + " dmg to one robot in radius " + std::to_string(range_) + ", sets it on fire";
}
int RangedStrikeAbility::getEnergyCost() const {
    return EnergyCost;
}
bool RangedStrikeAbility::needsTarget() const {
    return true;
}
bool RangedStrikeAbility::canUse(const Robot& user, const World& world, const Position& target) const {
    if (!world.getField().isInside(target)) {
        return false;
    }
    int distance = world.getPositionOf(user).chebyshevDistance(target);
    if (distance == 0 || distance > range_) {
        return false;
    }
    const Robot* victim = world.getRobotAt(target);
    return victim != nullptr && victim != &user;
}
void RangedStrikeAbility::use(Robot& user, World& world, const Position& target) {
    Robot* victim = world.getRobotAt(target);
    world.damageRobot(user, *victim, damage_);
    if (victim->isAlive()) {
        world.addStatusTo(*victim, std::make_unique<BurnStatus>(BurnTurns, BurnDamage));
    }
}
bool RangedStrikeAbility::canUpgrade() const {
    return true;
}
void RangedStrikeAbility::upgrade() {
    damage_ += DamageGrowth;
    ++upgradeCount_;
}
std::string RangedStrikeAbility::getUpgradeDescription() const {
    return "Ranged Strike: damage " + std::to_string(damage_) + " -> "
           + std::to_string(damage_ + DamageGrowth);
}

int RangedStrikeAbility::getUpgradeCount() const {
    return upgradeCount_;
}