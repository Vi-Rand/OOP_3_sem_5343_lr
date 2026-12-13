//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_SHIELDSTATUS_H
#define OOP_LAB_SHIELDSTATUS_H
#include "Status.h"

class ShieldStatus : public Status{
public:
    explicit ShieldStatus(int amount);

    StatusType getType() const override;
    std::string getName() const override;
    std::string getDescription() const override;
    void merge(const Status& other) override;
    bool blocksMovement() const override;
    bool onAbilityAttempt() override;
    int absorbDamage(int damage) override;
    int onTurnEnd() override;
    bool isExpired() const override;
    int getAmount() const override;
private:
    int amount_;
};


#endif //OOP_LAB_SHIELDSTATUS_H
