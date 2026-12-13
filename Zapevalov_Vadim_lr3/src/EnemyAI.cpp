//
// Created by MECHREVO on 14.10.2026.
//

#include "EnemyAI.h"
#include "World.h"
#include <cstdlib>
#include "Robot.h"
namespace {
    // враг лечится, когда здоровья меньше половинры
    constexpr int HealThresholdDivider = 2;
    // тп, ес пехом до игрока не дойти за ход
    constexpr int WalkReserve = 1;
    // не телепортируемся вплотную к игроку
    constexpr int MinTeleportDistance = 2;
    constexpr int TeleportSearchRadius = 5;

    int walkDistance(const Position& a, const Position& b) {
        return std::abs(a.getX() - b.getX()) + std::abs(a.getY() - b.getY());
    }
}

std::optional<Position> EnemyAI::findPlayerPosition(const World &world) const {
    for (const Robot& robot : world.getRobots()) {
        if (robot.getFaction() == Faction::Player && robot.isAlive()) {
            return world.getPositionOf(robot);
        }
    }
    return std::nullopt;
}
void EnemyAI::takeTurn(Robot& enemy, World& world) const {
    if (!enemy.isAlive()) return;
    useAbilities(enemy, world);

    auto playerPos = findPlayerPosition(world);
    if (!playerPos.has_value()) return;

    while (enemy.getRemainingMovment() > 0) {
        Position before = world.getPositionOf(enemy);

        if (!stepTowards(enemy, *playerPos, world)) {
            break;
        }

        if (world.getPositionOf(enemy) == before) {
            break;
        }

        playerPos = findPlayerPosition(world);
        if (!playerPos.has_value()) break;
    }
}
bool EnemyAI::stepTowards(Robot& enemy, const Position& target, World& world) const {
    Position enemyPos = world.getPositionOf(enemy);
    int dx = target.getX() - enemyPos.getX();
    int dy = target.getY() - enemyPos.getY();

    Position stepX(enemyPos.getX() + sign(dx), enemyPos.getY());
    Position stepY(enemyPos.getX(), enemyPos.getY() + sign(dy));

    if (std::abs(dx) > std::abs(dy)) {
        if (tryStep(enemy, stepX, world)) {
            return true;
        }
        if (tryStep(enemy, stepY, world)) {
            return true;
        }
    }
    else {
        if (tryStep(enemy, stepY, world)) {
            return true;
        }
        if (tryStep(enemy, stepX, world)) {
            return true;
        }
    }
    return false;
}

bool EnemyAI::tryStep(Robot &enemy, const Position &destination, World &world) const {
    Position enemyPos = world.getPositionOf(enemy);

    if (destination == enemyPos) {
        return false;
    }
    if (!world.canMoveTo(enemy, destination)) {
        return false;
    }
    world.moveRobot(enemy, destination);
    return true;
}
int EnemyAI::sign(int value) const {
    if (value < 0) {
        return -1;
    }
    if (value >0) {
        return 1;
    }
    else {
        return 0;
    }
}
void EnemyAI::useAbilities(Robot& enemy, World& world) const {
    for (std::size_t i = 0; i < enemy.getAbilityCount(); ++i) {
        Ability& ability = enemy.getAbility(i);
        if (ability.getType() == AbilityType::Heal) {
            useHeal(enemy, ability, world);
        } else if (ability.getType() == AbilityType::Teleport) {
            useTeleport(enemy, ability, world);
        }
    }
}

void EnemyAI::useHeal(Robot& enemy, Ability& ability, World& world) const {
    Position self = world.getPositionOf(enemy);
    while (enemy.isAlive()
           && enemy.getCurrentHealth() * HealThresholdDivider <= enemy.getMaxHealth()) {
        if (world.useAbility(enemy, ability, self) != World::AbilityResult::Used) {
            break;
        }
    }
}

void EnemyAI::useTeleport(Robot& enemy, Ability& ability, World& world) const {
    auto playerPos = findPlayerPosition(world);
    if (!playerPos.has_value()) {
        return;
    }
    while (enemy.getCurrentEnergy() >= ability.getEnergyCost()) {
        Position current = world.getPositionOf(enemy);
        int currentDistance = walkDistance(current, *playerPos);
        if (currentDistance <= enemy.getSpeed() + WalkReserve) {
            break;
        }

        Position best = current;
        int bestDistance = currentDistance;
        for (int dy = -TeleportSearchRadius; dy <= TeleportSearchRadius; ++dy) {
            for (int dx = -TeleportSearchRadius; dx <= TeleportSearchRadius; ++dx) {
                Position candidate(current.getX() + dx, current.getY() + dy);
                if (!ability.canUse(enemy, world, candidate)) {
                    continue;
                }
                int distance = walkDistance(candidate, *playerPos);
                if (distance >= MinTeleportDistance && distance < bestDistance) {
                    best = candidate;
                    bestDistance = distance;
                }
            }
        }
        if (best == current) {
            break;
        }
        if (world.useAbility(enemy, ability, best) != World::AbilityResult::Used) {
            break;
        }
    }
}
