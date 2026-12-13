//
// Created by MECHREVO on 11.11.2026.
//

#include "TeleportAbility.h"
#include <algorithm>
#include "Robot.h"
#include "World.h"
namespace {
    constexpr int BaseRange = 5;
    constexpr int BaseEnergyCost = 15;
    constexpr int MinEnergyCost = 3;
    constexpr int EnergyCostReduction = 3;
}

TeleportAbility::TeleportAbility() : range_(BaseRange), energyCost_(BaseEnergyCost) {
}
AbilityType TeleportAbility::getType() const {
    return AbilityType::Teleport;
}
std::string TeleportAbility::getName() const {
    return "Teleport";
}
std::string TeleportAbility::getDescription() const {
    return "Teleport [cost " + std::to_string(energyCost_) + "]: jump to a free passable cell in radius "
           + std::to_string(range_);
}
int TeleportAbility::getEnergyCost() const {
    return energyCost_;
}
bool TeleportAbility::needsTarget() const {
    return true;
}
bool TeleportAbility::canUse(const Robot& user, const World& world, const Position& target) const {
    const GameField& field = world.getField();
    if (!field.isInside(target)) {
        return false;
    }
    int distance = world.getPositionOf(user).chebyshevDistance(target);
    if (distance == 0 || distance > range_) {
        return false;
    }
    return field.isPassable(target) && world.isCellFree(target);
}
void TeleportAbility::use(Robot& user, World& world, const Position& target) {
    world.teleportRobot(user, target);
}
bool TeleportAbility::canUpgrade() const {
    return energyCost_ > MinEnergyCost;
}
void TeleportAbility::upgrade() {
    if (!canUpgrade()) {
        return;
    }
    energyCost_ = std::max(MinEnergyCost, energyCost_ - EnergyCostReduction);
    ++upgradeCount_;
}
std::string TeleportAbility::getUpgradeDescription() const {
    int next = std::max(MinEnergyCost, energyCost_ - EnergyCostReduction);
    return "Teleport: energy cost " + std::to_string(energyCost_) + " -> " + std::to_string(next);
}

int TeleportAbility::getUpgradeCount() const {
    return upgradeCount_;
}