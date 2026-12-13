//
// Created by MECHREVO on 12.12.2026.
//
#include "SaveManager.h"
#include <fstream>
#include <stdexcept>

#include "Ability.h"
#include "AbilityFactory.h"
#include "Cell.h"
#include "FileLevelGenerator.h"
#include "GameField.h"
#include "Robot.h"
#include "Status.h"
#include "StatusFactory.h"

namespace {
    const std::string SaveHeader = "ROBOT_GAME_SAVE";
    constexpr int MaxEndlessLevel = 1000000;
    constexpr int MaxTurn = 1000000;
    constexpr int MaxMovementCost = 10;
    constexpr int MaxCellStatuses = 2;
    constexpr int MaxRobots = 100;
    constexpr int MaxUpgrades = 50;
    constexpr int MaxStatusesOnRobot = 4;
    constexpr int LastStatusType = 3;
    constexpr int LastAbilityType = 3;

    // любая ошибка -> исключение с причиной

    int readInt(std::istream& in, const std::string& what) {
        int value = 0;
        if (!(in >> value)) {
            throw std::runtime_error("cannot read " + what);
        }
        return value;
    }

    int readIntInRange(std::istream& in, const std::string& what, int minValue, int maxValue) {
        int value = readInt(in, what);
        if (value < minValue || value > maxValue) {
            throw std::runtime_error(what + " is out of range");
        }
        return value;
    }

    void expectWord(std::istream& in, const std::string& word) {
        std::string actual;
        if (!(in >> actual) || actual != word) {
            throw std::runtime_error("expected '" + word + "'");
        }
    }

    int maxLevelFor(GameMode mode) {
        switch (mode) {
            case GameMode::Fixed: return FileLevelGenerator::LevelCount;
            case GameMode::Random: return RandomLevelCount;
            case GameMode::Endless: return MaxEndlessLevel;
        }
        return 1;
    }

    // запись

    void writeField(std::ostream& out, const GameField& field) {
        out << "field " << field.getWidth() << " " << field.getHeight() << "\n";
        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                const Cell& cell = field.getCell(Position(x, y));
                out << cell.isPassable() << " " << cell.getMovementCost() << " "
                    << cell.isExplored() << " " << cell.getStatuses().size();
                for (StatusType type : cell.getStatuses()) {
                    out << " " << static_cast<int>(type);
                }
                out << "  ";
            }
            out << "\n";
        }
    }

    void writeRobot(std::ostream& out, const Robot& robot, const Position& position) {
        out << "robot " << static_cast<int>(robot.getFaction()) << " "
            << position.getX() << " " << position.getY() << " "
            << robot.getMaxHealth() << " " << robot.getCurrentHealth() << " "
            << robot.getAttackPower() << " "
            << robot.getMaxEnergy() << " " << robot.getCurrentEnergy() << " "
            << robot.getSpeed() << " " << robot.getRemainingMovment() << " "
            << robot.getVisibilityRange() << " "
            << robot.getRank() << " " << robot.getCurExp() << " " << robot.getExpToNextRank() << " "
            << robot.getPendingUpgrades() << "\n";

        out << "abilities " << robot.getAbilityCount();
        for (std::size_t i = 0; i < robot.getAbilityCount(); ++i) {
            const Ability& ability = robot.getAbility(i);
            out << " " << static_cast<int>(ability.getType()) << " " << ability.getUpgradeCount();
        }
        out << "\n";

        out << "statuses " << robot.getStatuses().size();
        for (const auto& status : robot.getStatuses()) {
            out << " " << static_cast<int>(status->getType()) << " " << status->getAmount();
        }
        out << "\n";
    }

    //  чтение

    std::unique_ptr<World> readField(std::istream& in) {
        expectWord(in, "field");
        int width = readInt(in, "field width");
        int height = readInt(in, "field height");
        auto world = std::make_unique<World>(width, height);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                bool passable = readIntInRange(in, "cell passable", 0, 1) == 1;
                int cost = readIntInRange(in, "cell cost", 1, MaxMovementCost);
                bool explored = readIntInRange(in, "cell explored", 0, 1) == 1;
                int count = readIntInRange(in, "cell status count", 0, MaxCellStatuses);
                Cell cell(passable, cost);
                if (explored) {
                    cell.setExplored();
                }
                for (int i = 0; i < count; ++i) {
                    cell.addStatus(static_cast<StatusType>(readIntInRange(in, "cell status", 0, LastStatusType)));
                }
                world->getField().setCell(Position(x, y), cell);
            }
        }
        return world;
    }

    Robot readRobot(std::istream& in, Position& position) {
        expectWord(in, "robot");
        Faction faction = static_cast<Faction>(readIntInRange(in, "faction", 0, 1));
        int x = readInt(in, "x");
        int y = readInt(in, "y");
        position = Position(x, y);
        int maxHealth = readInt(in, "max health");
        int health = readInt(in, "health");
        int attack = readInt(in, "attack");
        int maxEnergy = readInt(in, "max energy");
        int energy = readInt(in, "energy");
        int speed = readInt(in, "speed");
        int movement = readInt(in, "movement");
        int visibility = readInt(in, "visibility");
        int rank = readInt(in, "rank");
        int exp = readInt(in, "experience");
        int expToNext = readInt(in, "experience to next rank");
        int pending = readInt(in, "pending upgrades");

        // конструктор и сеттеры Robot сами проверяют
        Robot robot(faction, maxHealth, attack, maxEnergy, speed, visibility, expToNext);
        if (health <= 0) {
            throw std::runtime_error("saved robot is dead");
        }
        robot.setCurrentHealth(health);
        robot.setCurrentEnergy(energy);
        robot.setRemainingMovement(movement);
        robot.setRank(rank);
        robot.setCurrentExp(exp);
        robot.setPendingUpgrades(pending);

        expectWord(in, "abilities");
        int abilityCount = readIntInRange(in, "ability count", 0, LastAbilityType + 1);
        for (int i = 0; i < abilityCount; ++i) {
            AbilityType type = static_cast<AbilityType>(readIntInRange(in, "ability type", 0, LastAbilityType));
            int upgrades = readIntInRange(in, "ability upgrades", 0, MaxUpgrades);
            std::unique_ptr<Ability> ability = AbilityFactory::create(type);
            // улучшения восстанавливаем, просто применяя их заново
            for (int u = 0; u < upgrades; ++u) {
                if (!ability->canUpgrade()) {
                    throw std::runtime_error("too many upgrades for " + ability->getName());
                }
                ability->upgrade();
            }
            robot.addAbility(std::move(ability)); // повтор способности -> исключение
        }

        expectWord(in, "statuses");
        int statusCount = readIntInRange(in, "status count", 0, MaxStatusesOnRobot);
        for (int i = 0; i < statusCount; ++i) {
            StatusType type = static_cast<StatusType>(readIntInRange(in, "status type", 0, LastStatusType));
            int amount = readInt(in, "status amount");
            robot.addStatus(StatusFactory::create(type, amount));
        }
        return robot;
    }

    void readRobots(std::istream& in, World& world) {
        expectWord(in, "robots");
        // минимум игрок и один враг
        int count = readIntInRange(in, "robot count", 2, MaxRobots);
        for (int i = 0; i < count; ++i) {
            Position position;
            Robot robot = readRobot(in, position);
            Faction expected = i == 0 ? Faction::Player : Faction::Enemy;
            if (robot.getFaction() != expected) {
                throw std::runtime_error("first robot must be the player, others - enemies");
            }
            world.addRobot(std::move(robot), position); // проверит клетку
        }
    }
}

bool SaveManager::save(const std::string& fileName, const GameInfo& info, const World& world,
                       std::string& error) const {
    std::ofstream file(fileName);
    if (!file) {
        error = "cannot open file " + fileName;
        return false;
    }
    file << SaveHeader << "\n";
    file << "mode " << static_cast<int>(info.mode) << "\n";
    file << "difficulty " << static_cast<int>(info.difficulty.getDifficulty());
    for (int i = 0; i < DifficultySettings::ModifierCount; ++i) {
        file << " " << info.difficulty.has(static_cast<Modifier>(i));
    }
    file << "\n";
    file << "level " << info.level << "\n";
    file << "turn " << info.turn << "\n";
    file << "ability_used " << info.abilityUsed << "\n";
    writeField(file, world.getField());

    // сохраняем только живых роботов, игрок всегда первый
    int alive = 0;
    for (const Robot& robot : world.getRobots()) {
        if (robot.isAlive()) {
            ++alive;
        }
    }
    file << "robots " << alive << "\n";
    for (const Robot& robot : world.getRobots()) {
        if (robot.isAlive()) {
            writeRobot(file, robot, world.getPositionOf(robot));
        }
    }
    if (!file) {
        error = "error while writing " + fileName;
        return false;
    }
    return true;
}

bool SaveManager::load(const std::string& fileName, GameInfo& info, std::unique_ptr<World>& world,
                       std::string& error) const {
    std::ifstream file(fileName);
    if (!file) {
        error = "file " + fileName + " not found";
        return false;
    }
    try {
        std::string header;
        if (!(file >> header) || header != SaveHeader) {
            throw std::runtime_error("this is not a save file");
        }
        // всё читаем во временные переменные
        GameInfo loaded;
        expectWord(file, "mode");
        loaded.mode = static_cast<GameMode>(readIntInRange(file, "mode", 0, 2));
        expectWord(file, "difficulty");
        DifficultySettings difficulty(static_cast<Difficulty>(readIntInRange(file, "difficulty", 0, 2)));
        for (int i = 0; i < DifficultySettings::ModifierCount; ++i) {
            difficulty.setModifier(static_cast<Modifier>(i), readIntInRange(file, "modifier", 0, 1) == 1);
        }
        loaded.difficulty = difficulty;
        expectWord(file, "level");
        loaded.level = readIntInRange(file, "level", 1, maxLevelFor(loaded.mode));
        expectWord(file, "turn");
        loaded.turn = readIntInRange(file, "turn", 0, MaxTurn);
        expectWord(file, "ability_used");
        loaded.abilityUsed = readIntInRange(file, "ability_used", 0, 1) == 1;

        std::unique_ptr<World> loadedWorld = readField(file);
        readRobots(file, *loadedWorld);

        // только если всё прочиталось без ошибок
        info = loaded;
        world = std::move(loadedWorld);
        return true;
    } catch (const std::exception& exception) {
        error = std::string("save file is incorrect: ") + exception.what();
        return false;
    }
}
