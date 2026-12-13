//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_STATUS_H
#define OOP_LAB_STATUS_H
#include <string>
#include "StatusType.h"
//виртуальные методы общий типочекк для разных статусов
class Status {
public:
    virtual ~Status() = default;

    virtual StatusType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;

    //получили такой же статус
    virtual void merge(const Status& other) = 0;

    // Запрещает ли статус перемещение.
    virtual bool blocksMovement() const = 0;
    // применить способность true - статус запретил
    virtual bool onAbilityAttempt() = 0;
    // Входящий урон проходит через статус возвращает сколько урона дошл
    virtual int absorbDamage(int damage) = 0;
    // Конец хода возвращает урон иои 0
    virtual int onTurnEnd() = 0;

    // Статус закончился и убирается
    virtual bool isExpired() const = 0;
    // ходы для Замедления и Горения, прочность для Щита для сохранения
    virtual int getAmount() const = 0;
};


#endif //OOP_LAB_STATUS_H
