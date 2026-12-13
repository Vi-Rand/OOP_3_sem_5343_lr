//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_AREASTRIKEABILITY_H
#define OOP_LAB_AREASTRIKEABILITY_H
#include "Ability.h"
//Удар вокруг нанесение урона в радиусе раудиус и наложение перегрузки
class AreaStrikeAbility : public Ability {
public:
    AreaStrikeAbility();
    //это чтото вроде ещё одного классического паттерна, наслледование с переписыванием функция
    //своеобразная защита от дурака чтобы все было общим и при этом ничего не пропустить в реализации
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
    int radius_;
    int damage_;
};
#endif //OOP_LAB_AREASTRIKEABILITY_H
