//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_MENU_H
#define OOP_LAB_MENU_H
#include <string>
#include <vector>
#include "InputHandler.h"
#include "Render.h"

// Показать пронумерованный список и спросить номер

template <typename Style>
std::size_t askChoice(const Renderer<Style>& renderer, InputHandler& input,
                      const std::string& title, const std::vector<std::string>& options) {
    renderer.renderMenu(title, options);
    while (true) {
        renderer.renderPrompt("Your choice: ");
        int number = 0;
        if (input.readNumber(number) && number >= 1 && number <= static_cast<int>(options.size())) {
            return static_cast<std::size_t>(number - 1);
        }
        if (input.isClosed()) {
            return 0; // ввод закончился - берем первый пункт
        }
        renderer.renderMessage("Enter a number from 1 to " + std::to_string(options.size()) + ".");
    }
}
#endif //OOP_LAB_MENU_H
