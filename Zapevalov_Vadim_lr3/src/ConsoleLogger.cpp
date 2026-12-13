//
// Created by MECHREVO on 08.11.2026.
//

#include "ConsoleLogger.h"
#include <ostream>

ConsoleLogger::ConsoleLogger(std::ostream& output) : output_(output) {
}

void ConsoleLogger::onEvent(const Event& event) {
    switch (event.type) {
        case EventType::TurnStarted:
            output_ << "\nTurn number: " << event.value << "\n";
            break;
        case EventType::RobotAttacked:
            output_ << ">>> " << factionName(event.source) << " hits "
                    << factionName(event.target) << " for " << event.value << " damage.\n";
            break;
        case EventType::RobotHealed:
            output_ << ">>> " << factionName(event.source) << " heals "
                    << factionName(event.target) << " for " << event.value << " HP.\n";
            break;
        case EventType::RobotDied:
            output_ << ">>> " << factionName(event.target) << " is destroyed!\n";
            break;
        case EventType::AbilityUsed:
            output_ << ">>> " << factionName(event.source) << " uses " << event.name << ".\n";
            break;
        case EventType::AbilityBlocked:
            output_ << ">>> " << factionName(event.source)
                    << "'s ability fails: Overload is gone now.\n";
            break;
        case EventType::NotEnoughEnergy:
            output_ << ">>> " << factionName(event.source) << " has not enough energy.\n";
            break;
        case EventType::StatusApplied:
            output_ << ">>> " << factionName(event.target) << " gets status " << event.name << ".\n";
            break;
        case EventType::StatusExpired:
            output_ << ">>> Status " << event.name << " on "
                    << factionName(event.target) << " has ended.\n";
            break;
        case EventType::StatusDamage:
            output_ << ">>> " << factionName(event.target) << " burns for "
                    << event.value << " damage.\n";
            break;
        case EventType::RankUp:
            output_ << ">>> " << factionName(event.source) << " reached rank "
                    << event.value << "!\n";
            break;
        case EventType::LevelStarted:
            output_ << "\n=== Level " << event.value << " ===\n";
            break;
        case EventType::LevelCompleted:
            output_ << "\n=== Level " << event.value << " completed! ===\n";
            break;
        case EventType::GameWon:
            output_ << "\n ===You win! ===" << std::endl;
            break;
        case EventType::GameLost:
            output_ << "\n ===You lose! ===" << std::endl;
            break;
    }
}

std::string ConsoleLogger::factionName(Faction faction) const {
    return faction == Faction::Player ? "Player" : "Enemy";
}
