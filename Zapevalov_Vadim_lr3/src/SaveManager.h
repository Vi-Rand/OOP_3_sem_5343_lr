//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_SAVEMANAGER_H
#define OOP_LAB_SAVEMANAGER_H
#include <memory>
#include <string>
#include "DifficultySettings.h"
#include "GameMode.h"
#include "World.h"

// Общая информация об игре, которую нужно сохранить кроме самого мира
struct GameInfo {
    GameMode mode = GameMode::Random;
    DifficultySettings difficulty;
    int level = 1;
    int turn = 0;
    bool abilityUsed = false;
};

// Система сохранения/загрузки
// просто записывает состояние в текстовый файл и читает его обратно
class SaveManager {
public:
    bool save(const std::string& fileName, const GameInfo& info, const World& world,
              std::string& error) const;
    // при ошибке info и world не меняются, а error объясняет причину
    bool load(const std::string& fileName, GameInfo& info, std::unique_ptr<World>& world,
              std::string& error) const;
};

#endif //OOP_LAB_SAVEMANAGER_H
