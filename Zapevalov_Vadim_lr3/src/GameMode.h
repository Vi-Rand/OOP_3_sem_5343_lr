//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_GAMEMODE_H
#define OOP_LAB_GAMEMODE_H
// Вариант запуска игры
enum class GameMode {
    Fixed,   // уровни из файлов
    Random,  // случайные уровни, количество фиксировано
    Endless, // бесконечный режим
};

// сколько уровней в режиме случайных уровней
constexpr int RandomLevelCount = 3;
#endif //OOP_LAB_GAMEMODE_H
