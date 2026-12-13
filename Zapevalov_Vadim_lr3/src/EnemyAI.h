//
// Created by MECHREVO on 14.10.2026.
//

#ifndef OOP_LAB_ENEMYAI_H
#define OOP_LAB_ENEMYAI_H
#include <optional>

#include "Position.h"
class Ability;
class Robot;
class World;
class EnemyAI {
    public:
    void takeTurn(Robot& enemy, World& world) const;
    private:
    std::optional<Position> findPlayerPosition(const World& world) const;
    bool stepTowards(Robot& enemy, const Position& target, World& world) const;
    bool tryStep(Robot& enemy, const Position& destination, World& world) const;
    int sign(int value) const;
    void useAbilities(Robot& enemy, World& world) const;
    void useHeal(Robot& enemy, Ability& ability, World& world) const;
    void useTeleport(Robot& enemy, Ability& ability, World& world) const;
};


#endif //OOP_LAB_ENEMYAI_H
