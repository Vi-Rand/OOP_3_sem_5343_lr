//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_ABILITY_H
#define OOP_LAB_ABILITY_H
#include <string>
#include "AbilityType.h"
#include "Position.h"
class Robot;
class World;

class Ability {
public:
    virtual ~Ability() = default;

    virtual AbilityType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual int getEnergyCost() const = 0;

    // Нужно ли выбирать клетку-цель
    virtual bool needsTarget() const = 0;
    // Можно ли применить способность на цель
    virtual bool canUse(const Robot& user, const World& world, const Position& target) const = 0;
    // Применить способност
    virtual void use(Robot& user, World& world, const Position& target) = 0;

    // Улучшения
    virtual bool canUpgrade() const = 0;
    virtual void upgrade() = 0;
    virtual std::string getUpgradeDescription() const = 0;
    // сколько раз способность улучшали (для сохранения)
    virtual int getUpgradeCount() const = 0;
};
#endif //OOP_LAB_ABILITY_H
