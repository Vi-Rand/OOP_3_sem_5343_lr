//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_STATUSFACTORY_H
#define OOP_LAB_STATUSFACTORY_H
#include <memory>
#include "Status.h"
#include "StatusType.h"

// Создает статус по его типу
// для клетки которая хранит только тип статуса
class StatusFactory {
public:
    static std::unique_ptr<Status> create(StatusType type);
    // статус с заданным остатком для сохранения
    static std::unique_ptr<Status> create(StatusType type, int amount);
};
 

#endif //OOP_LAB_STATUSFACTORY_H
