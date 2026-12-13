//
// Created by MECHREVO on 12.12.2026.
//

#include "InputHandler.h"
#include <istream>
#include <sstream>

InputHandler::InputHandler(std::istream& input, const KeyBindings& bindings)
    : input_(input), bindings_(bindings) {
}

Command InputHandler::readCommand() {
    std::string line;
    if (!readLine(line)) {
        // ввода больше нет - выходим в меню
        Command command;
        command.type = CommandType::Menu;
        return command;
    }
    char key = line.empty() ? '\n' : line[0];
    return bindings_.getCommand(key);
}

bool InputHandler::readNumber(int& number) {
    std::string line;
    if (!readLine(line)) {
        return false;
    }
    std::istringstream stream(line);
    return static_cast<bool>(stream >> number);
}

bool InputHandler::readTarget(Position& target) {
    std::string line;
    if (!readLine(line)) {
        return false;
    }
    std::istringstream stream(line);
    int x = 0;
    int y = 0;
    if (!(stream >> x >> y)) {
        return false;
    }
    target = Position(x, y);
    return true;
}

std::string InputHandler::readText() {
    std::string line;
    readLine(line);
    std::size_t begin = line.find_first_not_of(' ');
    if (begin == std::string::npos) {
        return "";
    }
    std::size_t end = line.find_last_not_of(' ');
    return line.substr(begin, end - begin + 1);
}

bool InputHandler::isClosed() const {
    return closed_;
}

bool InputHandler::readLine(std::string& line) {
    if (!std::getline(input_, line)) {
        closed_ = true;
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}
