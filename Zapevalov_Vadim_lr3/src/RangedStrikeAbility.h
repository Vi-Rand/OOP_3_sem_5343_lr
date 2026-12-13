//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_RANGEDSTRIKEABILITY_H
#define OOP_LAB_RANGEDSTRIKEABILITY_H
#include "Ability.h"
// Дальний удар: урон одному выбранному роботу в радиусе range_ + статус Горение
class RangedStrikeAbility : public Ability{
public:
    RangedStrikeAbility();

    AbilityType getType() const override;
    std::string getName() const override;
    std::string getDescription() const override;
    int getEnergyCost() const override;
    bool needsTarget() const override;
    bool canUse(const Robot& user, const World& world, const Position& target) const override;
    void use(Robot& user, World& world, const Position& target) override;
    bool canUpgrade() const override;
    void upgrade() override;
    std::string getUpgradeDescription() const override;
    int getUpgradeCount() const override;
private:
    int upgradeCount_ = 0;
    int range_;
    int damage_;
};


#endif //OOP_LAB_RANGEDSTRIKEABILITY_H
