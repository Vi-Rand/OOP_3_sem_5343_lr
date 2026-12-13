//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_OVERLOADSTATUS_H
#define OOP_LAB_OVERLOADSTATUS_H

#include "Status.h"
class OverloadStatus : public Status{
public:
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
    bool used_ = false;
};

#endif //OOP_LAB_OVERLOADSTATUS_H
