//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_FILELEVELGENERATOR_H
#define OOP_LAB_FILELEVELGENERATOR_H
#include <memory>
#include "DifficultySettings.h"
#include "Robot.h"
#include "World.h"

// Фиксированные уровни читаются из файлов

class FileLevelGenerator {
public:
    static constexpr int LevelCount = 3;

    bool hasLevel(int level) const;
    // бросает исключение, если файла нет или он некорректный
    std::unique_ptr<World> createLevel(int level, Robot player,
                                       const DifficultySettings& difficulty) const;
};

#endif //OOP_LAB_FILELEVELGENERATOR_H
