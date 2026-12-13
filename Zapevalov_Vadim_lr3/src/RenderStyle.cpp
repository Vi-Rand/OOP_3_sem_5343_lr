//
// Created by MECHREVO on 12.12.2026.
//

#include "RenderStyle.h"
#include <fstream>
#include <sstream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {
    // имена в файле настроек, в том же порядке, что и enum
    const std::string ModeNames[ViewModeCount] = {"standard", "enemies", "impassable", "status_cells"};
    const std::string EntityNames[EntityCount] = {"player", "enemy", "wall", "floor", "rough", "unknown", "status"};

    // цвета, которые можно писать в файле
    struct ColorName {
        const char* name;
        const char* code;
    };
    const ColorName Colors[] = {
        {"none", ""},
        {"red", "\033[1;91m"},
        {"green", "\033[1;92m"},
        {"yellow", "\033[1;93m"},
        {"blue", "\033[1;94m"},
        {"magenta", "\033[1;95m"},
        {"cyan", "\033[1;96m"},
        {"white", "\033[1;97m"},
        {"red_bg", "\033[41;97m"},
        {"green_bg", "\033[42;97m"},
        {"yellow_bg", "\033[43;97m"},
        {"blue_bg", "\033[44;97m"},
        {"magenta_bg", "\033[45;97m"},
        {"cyan_bg", "\033[46;97m"},
    };

    bool findColor(const std::string& name, std::string& code) {
        for (const ColorName& color : Colors) {
            if (name == color.name) {
                code = color.code;
                return true;
            }
        }
        return false;
    }

    bool findMode(const std::string& name, ViewMode& mode) {
        for (int i = 0; i < ViewModeCount; ++i) {
            if (ModeNames[i] == name) {
                mode = static_cast<ViewMode>(i);
                return true;
            }
        }
        return false;
    }

    bool findEntity(const std::string& name, Entity& entity) {
        for (int i = 0; i < EntityCount; ++i) {
            if (EntityNames[i] == name) {
                entity = static_cast<Entity>(i);
                return true;
            }
        }
        return false;
    }
}

void enableAnsiColors() {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (handle != INVALID_HANDLE_VALUE && GetConsoleMode(handle, &mode)) {
        SetConsoleMode(handle, mode | 0x0004); // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
#endif
}

RenderStyle::RenderStyle() {
    setDefaults();
}

void RenderStyle::setDefaults() {
    const char defaultSymbols[EntityCount] = {'P', 'E', '#', '.', '~', '?', '.'};
    for (int mode = 0; mode < ViewModeCount; ++mode) {
        for (int entity = 0; entity < EntityCount; ++entity) {
            symbols_[mode][entity] = defaultSymbols[entity];
            colors_[mode][entity] = "";
        }
    }
    // те же подсветки, что были ранее
    std::string code;
    findColor("red", code);
    set(ViewMode::Enemies, Entity::Enemy, 'E', code);
    findColor("red_bg", code);
    set(ViewMode::Impassable, Entity::Wall, '#', code);
    findColor("magenta_bg", code);
    set(ViewMode::StatusCells, Entity::StatusCell, '.', code);
}

void RenderStyle::set(ViewMode mode, Entity entity, char symbol, const std::string& color) {
    symbols_[static_cast<int>(mode)][static_cast<int>(entity)] = symbol;
    colors_[static_cast<int>(mode)][static_cast<int>(entity)] = color;
}

char RenderStyle::getSymbol(ViewMode mode, Entity entity) const {
    return symbols_[static_cast<int>(mode)][static_cast<int>(entity)];
}

const std::string& RenderStyle::getColor(ViewMode mode, Entity entity) const {
    return colors_[static_cast<int>(mode)][static_cast<int>(entity)];
}

const std::string& RenderStyle::getError() const {
    return error_;
}


FileStyle::FileStyle(const std::string& fileName) {
    loadFromFile(fileName);
}

bool FileStyle::fail(const std::string& reason) {
    setDefaults();
    error_ = reason;
    return false;
}

// То, чего нет в файле, остается стандартным
// Если в файле ошибка - весь стиль стандартный, а в error_ причина
bool FileStyle::loadFromFile(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file) {
        return fail("render file '" + fileName + "' not found");
    }
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::istringstream stream(line);
        std::string modeName;
        if (!(stream >> modeName) || modeName[0] == '#') {
            continue;
        }
        std::string where = "render file line " + std::to_string(lineNumber) + ": ";
        std::string entityName;
        std::string symbolText;
        std::string colorName;
        if (!(stream >> entityName >> symbolText >> colorName)) {
            return fail(where + "expected 'mode entity symbol color'");
        }
        ViewMode mode;
        Entity entity;
        std::string color;
        if (!findMode(modeName, mode)) {
            return fail(where + "unknown view mode " + modeName);
        }
        if (!findEntity(entityName, entity)) {
            return fail(where + "unknown entity " + entityName);
        }
        if (symbolText.size() != 1) {
            return fail(where + "symbol must be one character");
        }
        if (!findColor(colorName, color)) {
            return fail(where + "unknown color " + colorName);
        }
        set(mode, entity, symbolText[0], color);
    }
    return true;
}
