//
// Created by MECHREVO on 08.11.2026.
//

#include "StatusFactory.h"
#include <stdexcept>
#include "BurnStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
namespace {
    constexpr int CellSlowTurns = 1;
    constexpr int CellBurnTurns = 3;
    constexpr int CellBurnDamage = 5;
    constexpr int CellShieldAmount = 15;
}

std::unique_ptr<Status> StatusFactory::create(StatusType type) {
    switch (type) {
        case StatusType::Slow:
            return std::make_unique<SlowStatus>(CellSlowTurns);
        case StatusType::Overload:
            return std::make_unique<OverloadStatus>();
        case StatusType::Burn:
            return std::make_unique<BurnStatus>(CellBurnTurns, CellBurnDamage);
        case StatusType::Shield:
            return std::make_unique<ShieldStatus>(CellShieldAmount);
    }
    throw std::invalid_argument("unknown status type");
}

std::unique_ptr<Status> StatusFactory::create(StatusType type, int amount) {
    switch (type) {
        case StatusType::Slow:
            return std::make_unique<SlowStatus>(amount);
        case StatusType::Overload:
            return std::make_unique<OverloadStatus>();
        case StatusType::Burn:
            return std::make_unique<BurnStatus>(amount, CellBurnDamage);
        case StatusType::Shield:
            return std::make_unique<ShieldStatus>(amount);
    }
    throw std::invalid_argument("unknown status type");
}