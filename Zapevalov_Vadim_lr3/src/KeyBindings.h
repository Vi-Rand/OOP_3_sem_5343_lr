//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_KEYBINDINGS_H
#define OOP_LAB_KEYBINDINGS_H
#include <map>
#include <string>
#include "Command.h"

// какая клавиша за какую команду отвечает
// Читается из файла, если не получатеся прочитать ставится управление по умолчанию
class KeyBindings {
public:
    KeyBindings(); // управление по умолчанию

    // true - файл корректный и загружен
    // false - стоит управление по умолчанию, а getError() объясняет почему
    bool loadFromFile(const std::string& fileName);

    Command getCommand(char key) const;
    const std::string& getError() const;
    // строка-подсказка с управлением
    std::string getHelp() const;
private:
    void setDefaults();
    bool fail(const std::string& reason);
    static bool isKnownCommand(const std::string& name);
    static Command commandFromName(const std::string& name);
    static std::string keyToText(char key);

    std::map<std::string, char> commandToKey_;
    std::string error_;
};

#endif //OOP_LAB_KEYBINDINGS_H
