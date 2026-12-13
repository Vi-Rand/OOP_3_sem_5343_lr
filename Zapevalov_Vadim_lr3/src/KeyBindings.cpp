//
// Created by MECHREVO on 12.12.2026.
//

#include "KeyBindings.h"
#include <fstream>
#include <sstream>
#include <vector>

namespace {
    // все команды
    const std::vector<std::string> CommandNames = {
        "move_up", "move_down", "move_left", "move_right",
        "ability_1", "ability_2", "ability_3", "ability_4",
        "end_turn", "view_mode", "save", "load", "menu",
    };
    // клавиши по умолчанию в том же порядке
    const std::vector<char> DefaultKeys = {
        'w', 's', 'a', 'd',
        '1', '2', '3', '4',
        '\n', 'v', 'k', 'l', 'm',
    };
    const std::string AbilityPrefix = "ability_";
    const std::string EnterName = "enter";
}

KeyBindings::KeyBindings() {
    setDefaults();
}

void KeyBindings::setDefaults() {
    commandToKey_.clear();
    for (std::size_t i = 0; i < CommandNames.size(); ++i) {
        commandToKey_[CommandNames[i]] = DefaultKeys[i];
    }
}

bool KeyBindings::fail(const std::string& reason) {
    setDefaults();
    error_ = reason;
    return false;
}

bool KeyBindings::loadFromFile(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file) {
        return fail("controls file '" + fileName + "' not found");
    }
    // сначала читаем во временную таблицу, чтобы при ошибке ничего не испортить
    std::map<std::string, char> loaded;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream stream(line);
        std::string name;
        std::string keyText;
        if (!(stream >> name) || name[0] == '#') {
            continue; // пустая строка или комментарий
        }
        if (!(stream >> keyText)) {
            return fail("no key for command " + name);
        }
        if (!isKnownCommand(name)) {
            return fail("unknown command " + name);
        }
        char key = 0;
        if (keyText == EnterName) {
            key = '\n';
        } else if (keyText.size() == 1) {
            key = keyText[0];
        } else {
            return fail("wrong key '" + keyText + "'");
        }
        // на одну команду разные клавиши
        if (loaded.count(name) > 0) {
            return fail("command " + name + " has several keys");
        }
        // одна клавиша на несколько команд
        for (const auto& pair : loaded) {
            if (pair.second == key) {
                return fail("key '" + keyToText(key) + "' is used for several commands");
            }
        }
        loaded[name] = key;
    }
    // не на все команды назначена клавиша
    for (const std::string& name : CommandNames) {
        if (loaded.count(name) == 0) {
            return fail("no key for command " + name);
        }
    }
    commandToKey_ = loaded;
    error_.clear();
    return true;
}

Command KeyBindings::getCommand(char key) const {
    for (const auto& pair : commandToKey_) {
        if (pair.second == key) {
            return commandFromName(pair.first);
        }
    }
    return Command();
}

const std::string& KeyBindings::getError() const {
    return error_;
}

std::string KeyBindings::getHelp() const {
    std::string help;
    for (const std::string& name : CommandNames) {
        if (!help.empty()) {
            help += ", ";
        }
        help += keyToText(commandToKey_.at(name)) + " - " + name;
    }
    return help;
}

bool KeyBindings::isKnownCommand(const std::string& name) {
    for (const std::string& known : CommandNames) {
        if (known == name) {
            return true;
        }
    }
    return false;
}

Command KeyBindings::commandFromName(const std::string& name) {
    Command command;
    if (name == "move_up") command.type = CommandType::MoveUp;
    else if (name == "move_down") command.type = CommandType::MoveDown;
    else if (name == "move_left") command.type = CommandType::MoveLeft;
    else if (name == "move_right") command.type = CommandType::MoveRight;
    else if (name == "end_turn") command.type = CommandType::EndTurn;
    else if (name == "view_mode") command.type = CommandType::SwitchView;
    else if (name == "save") command.type = CommandType::Save;
    else if (name == "load") command.type = CommandType::Load;
    else if (name == "menu") command.type = CommandType::Menu;
    else if (name.rfind(AbilityPrefix, 0) == 0) {
        command.type = CommandType::UseAbility;
        command.abilityIndex = static_cast<std::size_t>(name[AbilityPrefix.size()] - '1');
    }
    return command;
}

std::string KeyBindings::keyToText(char key) {
    if (key == '\n') {
        return "Enter";
    }
    return std::string(1, key);
}
