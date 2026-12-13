//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_EVENT_H
#define OOP_LAB_EVENT_H
#include <string>
#include <utility>
#include "Faction.h"
//ивент это только обозначение событий, он передаёт инфу че происходит а дальше работает наблюдатель
enum class EventType {
    TurnStarted,
    RobotAttacked,   // source атаковал target, value - сколько здоровья потеряно
    RobotHealed,     // source лечил target, value - сколько здоровья восстановлено
    RobotDied,       // target уничтожен
    AbilityUsed,     // source применил способность name
    AbilityBlocked,  // способность source не сработала из-за перегрузки
    NotEnoughEnergy,
    StatusApplied,   // на target наложен статус name
    StatusExpired,   // статус name на target закончился
    StatusDamage,    // target получил value урона от горения
    RankUp,          // source повысил ранг, value - новый ранг
    LevelStarted,    // начался уровень value
    LevelCompleted,  // пройден уровень value
    GameWon,
    GameLost,
};
struct Event {
    Event(EventType type,
          Faction source = Faction::Player,
          Faction target = Faction::Player,
          int value = 0,
          std::string name = "")
        : type(type), source(source), target(target), value(value), name(std::move(name)) {
    }

    EventType type;
    Faction source;
    Faction target;
    int value;
    std::string name;
};
#endif //OOP_LAB_EVENT_H
