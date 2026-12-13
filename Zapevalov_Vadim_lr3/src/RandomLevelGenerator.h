//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_RANDOMLEVELGENERATOR_H
#define OOP_LAB_RANDOMLEVELGENERATOR_H
#include <memory>
#include "DifficultySettings.h"
#include "LevelBuilder.h"
#include "Robot.h"
#include "World.h"

// Рандомные левела количество задается
template <int Count>
class RandomLevelGenerator {
public:
    static constexpr int LevelCount = Count;

    bool hasLevel(int level) const {
        return level >= 1 && level <= Count;
    }

    std::unique_ptr<World> createLevel(int level, Robot player,
                                       const DifficultySettings& difficulty) const {
        return LevelBuilder::buildRandomLevel(level, std::move(player), difficulty);
    }
};

#endif //OOP_LAB_RANDOMLEVELGENERATOR_H
