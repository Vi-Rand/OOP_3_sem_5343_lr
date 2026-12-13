//
// Created by MECHREVO on 07.11.2026.
//

#include "AbilityFactory.h"
//опопоп тут я начал делать эту штуку до того как сделал все способности хдд и понял что я дебил
#include <stdexcept>
#include "AreaStrikeAbility.h"
#include "HealAbility.h"
#include "RangedStrikeAbility.h"
#include "TeleportAbility.h"

std::unique_ptr<Ability> AbilityFactory::create(AbilityType type) {
    switch (type) {
        case AbilityType::AreaStrike:
            return std::make_unique<AreaStrikeAbility>();
        case AbilityType::RangedStrike:
            return std::make_unique<RangedStrikeAbility>();
        case AbilityType::Heal:
            return std::make_unique<HealAbility>();
        case AbilityType::Teleport:
            return std::make_unique<TeleportAbility>();
    }
    throw std::invalid_argument("unknown ability type");
}

const std::vector<AbilityType>& AbilityFactory::getAllTypes() {
    static const std::vector<AbilityType> types = {
        AbilityType::AreaStrike,
        AbilityType::RangedStrike,
        AbilityType::Heal,
        AbilityType::Teleport,
    };
    return types;
}
