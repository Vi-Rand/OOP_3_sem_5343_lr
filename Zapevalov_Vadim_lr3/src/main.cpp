#include <iostream>
#include <string>

#include "Application.h"
#include "RenderStyle.h"

int main() {
    // Выбор визуализации = выбор параметра шаблона Application<Style>
    std::cout << "Visualization: 1) standard  2) from file render.txt\nYour choice: ";
    std::string answer;
    std::getline(std::cin, answer);
    if (!answer.empty() && answer[0] == '2') {
        Application<FileStyle> application;
        application.run();
    } else {
        Application<DefaultStyle> application;
        application.run();
    }
    return 0;
}
