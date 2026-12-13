//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_COMMAND_H
#define OOP_LAB_COMMAND_H
#include <cstddef>
#include "Position.h"

// Игровая команда? то, во что система ввода превращает вврд
// Сама команда ниче не делает, её просто передают дальше
enum class CommandType {
    MoveUp,
    MoveDown,
    MoveLeft,
    MoveRight,
    UseAbility,
    EndTurn,
    SwitchView,
    Save,
    Load,
    Menu,
    Unknown,
};

struct Command {
    CommandType type = CommandType::Unknown;
    std::size_t abilityIndex = 0; // для юза абилок
    Position target;              // цель способности если нужна
};

#endif //OOP_LAB_COMMAND_H

