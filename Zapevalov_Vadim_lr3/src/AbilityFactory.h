//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_ABILITYFACTORY_H
#define OOP_LAB_ABILITYFACTORY_H
#include <memory>
#include <vector>
#include "Ability.h"
#include "AbilityType.h"
//Создание способности по типу чтобы не было бублирования и прочего шлака
class AbilityFactory {
public:
    static std::unique_ptr<Ability> create(AbilityType type);
    static const std::vector<AbilityType>& getAllTypes();
};


#endif //OOP_LAB_ABILITYFACTORY_H
