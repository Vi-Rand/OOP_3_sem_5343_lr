//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_INPUTHANDLER_H
#define OOP_LAB_INPUTHANDLER_H
#include <iosfwd>
#include <string>
#include "Command.h"
#include "KeyBindings.h"
#include "Position.h"

// читает, что нажал пользователь, и превращает это в команду

class InputHandler {
public:
    InputHandler(std::istream& input, const KeyBindings& bindings);

    // клавиша превращается в команду
    Command readCommand();
    bool readNumber(int& number);
    bool readTarget(Position& target);
    std::string readText();
    // ввод закончился
    bool isClosed() const;
private:
    bool readLine(std::string& line);

    std::istream& input_;
    const KeyBindings& bindings_;
    bool closed_ = false;
};
#endif //OOP_LAB_INPUTHANDLER_H
