//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_BURNSTATUS_H
#define OOP_LAB_BURNSTATUS_H
#include "Status.h"
// Горение: в конце каждого хода наносит урон
// Повторное горение продлевает длительность
class BurnStatus : public Status{
public:
    BurnStatus(int turns, int damagePerTurn);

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
    int turns_;
    int damagePerTurn_;
};


#endif //OOP_LAB_BURNSTATUS_H
