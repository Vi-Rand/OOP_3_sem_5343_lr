//
// Created by MECHREVO on 07.11.2026.
//

#include "AreaStrikeAbility.h"
#include <memory>
#include "OverloadStatus.h"
#include "Robot.h"
#include "World.h"

namespace {
    constexpr int BaseRadius = 1;
    constexpr int MaxRadius = 3;
    constexpr int BaseDamage = 15;
    constexpr int EnergyCost = 10;
    constexpr int RadiusGrowth = 1;
}

AreaStrikeAbility::AreaStrikeAbility() : radius_(BaseRadius), damage_(BaseDamage) {
}
AbilityType AreaStrikeAbility::getType() const {
    return AbilityType::AreaStrike;
}
std::string AreaStrikeAbility::getName() const {
    return "Area Strike";
}
std::string AreaStrikeAbility::getDescription() const {
    return "Area Strike [cost " + std::to_string(EnergyCost) + "]: " + std::to_string(damage_)
           + " dmg to all robots in radius " + std::to_string(radius_) + ", applies Overload";
}
int AreaStrikeAbility::getEnergyCost() const {
    return EnergyCost;
}
bool AreaStrikeAbility::needsTarget() const {
    return false;
}
bool AreaStrikeAbility::canUse(const Robot& user, const World& world, const Position& target) const {
    (void)user; (void)world; (void)target;
    return true;
}
void AreaStrikeAbility::use(Robot& user, World& world, const Position& target) {
    (void)target;
    Position center = world.getPositionOf(user);
    for (Robot& other : world.getRobots()) {
        if (&other == &user || !other.isAlive()) {
            continue;
        }
        if (world.getPositionOf(other).chebyshevDistance(center) > radius_) {
            continue;
        }
        world.damageRobot(user, other, damage_);
        if (other.isAlive()) {
            world.addStatusTo(other, std::make_unique<OverloadStatus>());
        }
    }
}
bool AreaStrikeAbility::canUpgrade() const {
    return radius_ < MaxRadius;
}
void AreaStrikeAbility::upgrade() {
    if (canUpgrade()) {
        radius_ += RadiusGrowth;
        ++upgradeCount_;
    }
}
std::string AreaStrikeAbility::getUpgradeDescription() const {
    return "Area Strike: radius " + std::to_string(radius_) + " -> "
           + std::to_string(radius_ + RadiusGrowth);
}
int AreaStrikeAbility::getUpgradeCount() const {
    return upgradeCount_;
}
