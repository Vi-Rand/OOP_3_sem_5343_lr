//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_HEALABILITY_H
#define OOP_LAB_HEALABILITY_H

#include "Ability.h"
// Лечение: восстанавливает здоровье использующему
// Если лечение вышло за максимум
// избыток превращается в статус Щит
class HealAbility : public Ability{
public:
    HealAbility();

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
    int healAmount_;
    int upgradeCount_ = 0;
};


#endif //OOP_LAB_HEALABILITY_H
