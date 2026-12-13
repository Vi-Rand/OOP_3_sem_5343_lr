//
// Created by MECHREVO on 08.11.2026.
//

#ifndef OOP_LAB_LEVELBUILDER_H
#define OOP_LAB_LEVELBUILDER_H
#include <memory>
#include "DifficultySettings.h"
#include "Position.h"
#include "Robot.h"

class GameField;
class World;

// создание игрока, врагов, случайного рельефа и статусов клеток
class LevelBuilder {
public:
    static Robot createPlayer();
    // враг тем сильнее, чем дальше уровень и выше сложность
    static Robot createEnemy(int level, const DifficultySettings& difficulty);
    // чем дальше уровень, тем больше клеток со статусами
    static void generateCellStatuses(World& world, int level);
    // полностью случайный уровень
    static std::unique_ptr<World> buildRandomLevel(int level, Robot player,
                                                   const DifficultySettings& difficulty);
private:
    static void placeRandomTerrain(GameField& field);
    static Position findEnemyPlace(const World& world, const Position& playerStart);
    static int rollStatusCount(int level);
};


#endif //OOP_LAB_LEVELBUILDER_H
