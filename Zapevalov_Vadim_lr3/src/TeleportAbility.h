//
// Created by MECHREVO on 11.11.2026.
//

#ifndef OOP_LAB_TELEPORTABILITY_H
#define OOP_LAB_TELEPORTABILITY_H

#include "Ability.h"

class TeleportAbility : public Ability{
public:
    TeleportAbility();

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
    int energyCost_;
};


#endif //OOP_LAB_TELEPORTABILITY_H
