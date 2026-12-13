//
// Created by MECHREVO on 08.11.2026.
//

#include "LevelBuilder.h"
#include <algorithm>
#include <stdexcept>
#include <vector>

#include "AbilityFactory.h"
#include "Cell.h"
#include "Faction.h"
#include "GameField.h"
#include "Random.h"
#include "StatusType.h"
#include "World.h"

namespace {
    //Игрок
    constexpr int PlayerMaxHealth = 100;
    constexpr int PlayerAttackPower = 20;
    constexpr int PlayerMaxEnergy = 50;
    constexpr int PlayerSpeed = 3;
    constexpr int PlayerVisibilityRange = 4;
    constexpr int PlayerExpToNextRank = 30;

    //Враг
    constexpr int EnemyMaxHealth = 60;
    constexpr int EnemyAttackPower = 10;
    constexpr int EnemyMaxEnergy = 40;
    constexpr int EnemySpeed = 2;
    constexpr int EnemyVisibilityRange = 3;
    constexpr int EnemyExpToNextRank = 25;

    // выше ранг не поднимаем иначе числа опыта станут неприятными
    constexpr int MaxEnemyRank = 20;
    // Шансы в процентах, что у клетки будет 0, 1 или 2 статуса: чем больше статусов, тем реже
    constexpr int ChanceNoStatuses = 70;
    constexpr int ChanceOneStatus = 22;
    constexpr int ChanceNoStatusesStep = 5;
    constexpr int MinChanceNoStatuses = 30;
    // остаток 8% - два статуса

    // Случайное поле
    constexpr int BaseFieldSize = 10;
    constexpr int MaxFieldGrowth = 5;
    constexpr int BaseEnemyCount = 2;
    constexpr int MaxEnemyCount = 8;
    constexpr int PillarChance = 35; // стена в клетке с нечетными x и y
    constexpr int RoughChance = 8;
    constexpr int RoughCost = 3;
    constexpr int MinEnemyDistance = 4;
    constexpr int MaxPlaceAttempts = 1000;
    constexpr int PercentBase = 100;
}

Robot LevelBuilder::createPlayer(){
    // начальную способность игрок выберет
    return Robot(Faction::Player,
                 PlayerMaxHealth,
                 PlayerAttackPower,
                 PlayerMaxEnergy,
                 PlayerSpeed,
                 PlayerVisibilityRange,
                 PlayerExpToNextRank);
}

Robot LevelBuilder::createEnemy(int level, const DifficultySettings& difficulty) {
    Robot enemy(Faction::Enemy,
                EnemyMaxHealth,
                EnemyAttackPower,
                EnemyMaxEnergy,
                EnemySpeed,
                EnemyVisibilityRange,
                EnemyExpToNextRank);
    // на уровне N враги сразу имеют ранг N
    int rank = std::min(level, MaxEnemyRank);
    for (int i = 1; i < rank; ++i) {
        enemy.gainExp(enemy.getExpToNextRank());
    }
    // сложность меняет здоровье и атаку
    int percent = difficulty.getEnemyStrengthPercent();
    enemy.setMaxHealth(enemy.getMaxHealth() * percent / PercentBase);
    enemy.setCurrentHealth(enemy.getMaxHealth());
    enemy.setAttackPower(enemy.getAttackPower() * percent / PercentBase);

    // враг случайно получает Лечение или Телепортацию
    AbilityType type = Random::range(0, 1) == 0 ? AbilityType::Heal : AbilityType::Teleport;
    enemy.addAbility(AbilityFactory::create(type));
    return enemy;
}

std::unique_ptr<World> LevelBuilder::buildRandomLevel(int level, Robot player,
                                                      const DifficultySettings& difficulty) {
    int size = BaseFieldSize + std::min(level - 1, MaxFieldGrowth);
    auto world = std::make_unique<World>(size, size);
    placeRandomTerrain(world->getField());

    // игрок обязан быть добавлен первым: World считает роботом игрока robots_[0]
    const Position playerStart(0, 0);
    world->addRobot(std::move(player), playerStart);

    int enemyCount = std::min(BaseEnemyCount + level, MaxEnemyCount);
    for (int i = 0; i < enemyCount; ++i) {
        world->addRobot(createEnemy(level, difficulty), findEnemyPlace(*world, playerStart));
    }
    generateCellStatuses(*world, level);
    return world;
}

// Стены ставим только в клетки, где x и y нечетные
// ибоя хз как сдлеать рандомный но гарантированнно проходимый левел

void LevelBuilder::placeRandomTerrain(GameField& field) {
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            Position position(x, y);
            if (x % 2 == 1 && y % 2 == 1) {
                if (Random::range(1, PercentBase) <= PillarChance) {
                    field.setCell(position, Cell(false, 1));
                }
            } else if (Random::range(1, PercentBase) <= RoughChance) {
                field.setCell(position, Cell(true, RoughCost));
            }
        }
    }
}

Position LevelBuilder::findEnemyPlace(const World& world, const Position& playerStart) {
    const GameField& field = world.getField();
    // сначала пробуем случайную клетку подальше от игрока
    for (int attempt = 0; attempt < MaxPlaceAttempts; ++attempt) {
        Position position(Random::range(0, field.getWidth() - 1),
                          Random::range(0, field.getHeight() - 1));
        if (field.isPassable(position) && world.isCellFree(position)
            && position.chebyshevDistance(playerStart) >= MinEnemyDistance) {
            return position;
        }
    }
    // не повезло - берем первую свободную
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            Position position(x, y);
            if (field.isPassable(position) && world.isCellFree(position)) {
                return position;
            }
        }
    }
    throw std::runtime_error("no free cell for enemy");
}

// Каждая проходимая клетка без робота получает от 0 до 2 разных статусов
void LevelBuilder::generateCellStatuses(World& world, int level) {
    GameField& field = world.getField();
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            Position position(x, y);
            if (!field.isPassable(position) || !world.isCellFree(position)) {
                continue;
            }
            std::vector<StatusType> pool = {StatusType::Slow, StatusType::Overload,
                                            StatusType::Burn, StatusType::Shield};
            int count = rollStatusCount(level);
            for (int i = 0; i < count; ++i) {
                int index = Random::range(0, static_cast<int>(pool.size()) - 1);
                field.getCell(position).addStatus(pool[index]);
                pool.erase(pool.begin() + index);
            }
        }
    }
}

int LevelBuilder::rollStatusCount(int level) {
    int chanceNone = std::max(MinChanceNoStatuses, ChanceNoStatuses - ChanceNoStatusesStep * (level - 1));
    int roll = Random::range(1, PercentBase);
    if (roll <= chanceNone) {
        return 0;
    }
    if (roll <= chanceNone + ChanceOneStatus) {
        return 1;
    }
    return 2;
}
