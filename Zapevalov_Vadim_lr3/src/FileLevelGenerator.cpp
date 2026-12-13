//
// Created by MECHREVO on 12.12.2026.
//

#include "FileLevelGenerator.h"
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Cell.h"
#include "GameField.h"
#include "LevelBuilder.h"
#include "Position.h"
#include "StatusType.h"

namespace {
    constexpr int RoughCost = 3;
    const std::string LevelFolder = "levels/level";
    const std::string LevelExtension = ".txt";
}

bool FileLevelGenerator::hasLevel(int level) const {
    return level >= 1 && level <= LevelCount;
}

// Формат файла:
//   ширина высота
//   строки поля: . пол, ~ труднопроходимая, # стена, P игрок, E враг,
//   s/o/b/h - пол со статусом Slow/Overload/Burn/Shield
std::unique_ptr<World> FileLevelGenerator::createLevel(int level, Robot player,
                                                       const DifficultySettings& difficulty) const {
    std::string fileName = LevelFolder + std::to_string(level) + LevelExtension;
    std::ifstream file(fileName);
    if (!file) {
        throw std::runtime_error("level file " + fileName + " not found");
    }
    int width = 0;
    int height = 0;
    if (!(file >> width >> height)) {
        throw std::runtime_error("wrong field size in " + fileName);
    }
    auto world = std::make_unique<World>(width, height); // размер проверит GameField
    std::vector<std::string> rows(height);
    for (int y = 0; y < height; ++y) {
        if (!(file >> rows[y]) || static_cast<int>(rows[y].size()) != width) {
            throw std::runtime_error("wrong row " + std::to_string(y) + " in " + fileName);
        }
    }

    GameField& field = world->getField();
    Position playerStart;
    bool hasPlayer = false;
    std::vector<Position> enemyStarts;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Position position(x, y);
            char symbol = rows[y][x];
            switch (symbol) {
                case '.': break;
                case '#': field.setCell(position, Cell(false, 1)); break;
                case '~': field.setCell(position, Cell(true, RoughCost)); break;
                case 's': field.getCell(position).addStatus(StatusType::Slow); break;
                case 'o': field.getCell(position).addStatus(StatusType::Overload); break;
                case 'b': field.getCell(position).addStatus(StatusType::Burn); break;
                case 'h': field.getCell(position).addStatus(StatusType::Shield); break;
                case 'P':
                    if (hasPlayer) {
                        throw std::runtime_error("two players in " + fileName);
                    }
                    hasPlayer = true;
                    playerStart = position;
                    break;
                case 'E': enemyStarts.push_back(position); break;
                default:
                    throw std::runtime_error(std::string("unknown symbol '") + symbol + "' in " + fileName);
            }
        }
    }
    if (!hasPlayer) {
        throw std::runtime_error("no player in " + fileName);
    }
    if (enemyStarts.empty()) {
        throw std::runtime_error("no enemies in " + fileName);
    }
    // игрок первым
    world->addRobot(std::move(player), playerStart);
    for (const Position& start : enemyStarts) {
        world->addRobot(LevelBuilder::createEnemy(level, difficulty), start);
    }
    return world;
}
