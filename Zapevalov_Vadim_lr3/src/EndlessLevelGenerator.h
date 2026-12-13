//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_ENDLESSLEVELGENERATOR_H
#define OOP_LAB_ENDLESSLEVELGENERATOR_H
#include <memory>
#include "DifficultySettings.h"
#include "LevelBuilder.h"
#include "Robot.h"
#include "World.h"

// Бесконечный режим: уровни случайные и никогда не заканчиваются
// игра идет до поражения игрока
class EndlessLevelGenerator {
public:
    static constexpr int LevelCount = 0; //без ограничения

    bool hasLevel(int level) const {
        return level >= 1;
    }

    std::unique_ptr<World> createLevel(int level, Robot player,
                                       const DifficultySettings& difficulty) const {
        return LevelBuilder::buildRandomLevel(level, std::move(player), difficulty);
    }
};
#endif //OOP_LAB_ENDLESSLEVELGENERATOR_H
