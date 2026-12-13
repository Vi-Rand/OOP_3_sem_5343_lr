//
// Created by MECHREVO on 14.10.2026.
//

#ifndef OOP_LAB_GAME_H
#define OOP_LAB_GAME_H

#include <memory>
#include <string>
#include <vector>

#include "Ability.h"
#include "AbilityFactory.h"
#include "Command.h"
#include "DifficultySettings.h"
#include "EnemyAI.h"
#include "Event.h"
#include "Faction.h"
#include "GameState.h"
#include "LevelBuilder.h"
#include "Observer.h"
#include "Random.h"
#include "Robot.h"
#include "StatusFactory.h"
#include "World.h"

// Шаблон игры. Отвечает только за игровой цикл
// начало игры, ходы, переход между уровнями, победу и поражение
// Ничего не читает с клавиатуры и ничего не выводит - получает команды и возвращает результат
//
// LevelGenerator - класс, который создает уровни и знает их количество:
template <typename LevelGenerator>
class Game {
public:
    explicit Game(const DifficultySettings& difficulty) : difficulty_(difficulty) {
    }

    // наблюдатель будет подписан на события каждого нового уровня
    void addObserver(Observer* observer) {
        observers_.push_back(observer);
        if (world_ != nullptr) {
            world_->getEvents().subscribe(observer);
        }
    }

    //начало игры

    void startNewGame() {
        level_ = 1;
        turn_ = 0;
        abilityUsedThisTurn_ = false;
        setWorld(generator_.createLevel(level_, LevelBuilder::createPlayer(), difficulty_));
        state_ = GameState::ChoosingStartAbility;
        notify(EventType::LevelStarted, level_);
        world_->updateVisibility();
    }

    // восстановить игру из загруженного сохранения
    void restore(std::unique_ptr<World> world, int level, int turn, bool abilityUsed) {
        setWorld(std::move(world));
        level_ = level;
        turn_ = turn;
        abilityUsedThisTurn_ = abilityUsed;
        state_ = GameState::PlayerTurn;
        world_->updateVisibility();
    }

    // выбор стартовая способность или улучшение при повышении ранга

    bool hasChoice() const {
        if (state_ == GameState::ChoosingStartAbility) {
            return true;
        }
        return state_ == GameState::PlayerTurn && world_->getPlayerRobot().getPendingUpgrades() > 0;
    }

    std::string getChoiceTitle() const {
        if (state_ == GameState::ChoosingStartAbility) {
            return "Choose your starting ability:";
        }
        return "*** Rank up! Choose an improvement: ***";
    }

    std::vector<std::string> getChoiceOptions() const {
        std::vector<std::string> texts;
        std::vector<AbilityType> types;
        std::vector<bool> isUpgrade;
        collectOptions(texts, types, isUpgrade);
        return texts;
    }

    void applyChoice(std::size_t index) {
        std::vector<std::string> texts;
        std::vector<AbilityType> types;
        std::vector<bool> isUpgrade;
        collectOptions(texts, types, isUpgrade);
        if (index >= types.size()) {
            return;
        }
        Robot& player = world_->getPlayerRobot();
        if (state_ == GameState::ChoosingStartAbility) {
            player.addAbility(AbilityFactory::create(types[index]));
            state_ = GameState::PlayerTurn;
            beginTurn();
            return;
        }
        if (isUpgrade[index]) {
            player.findAbility(types[index])->upgrade();
        } else {
            player.addAbility(AbilityFactory::create(types[index]));
        }
        player.spendUpgrade();
        skipEmptyUpgrades();
    }

    // оманды игрока

    bool abilityNeedsTarget(std::size_t index) const {
        const Robot& player = world_->getPlayerRobot();
        return index < player.getAbilityCount() && player.getAbility(index).needsTarget();
    }

    ActionResult executeCommand(const Command& command) {
        if (state_ != GameState::PlayerTurn) {
            return ActionResult::Done;
        }
        ActionResult result = ActionResult::Done;
        switch (command.type) {
            case CommandType::MoveUp: result = movePlayerBy(0, -1); break;
            case CommandType::MoveDown: result = movePlayerBy(0, 1); break;
            case CommandType::MoveLeft: result = movePlayerBy(-1, 0); break;
            case CommandType::MoveRight: result = movePlayerBy(1, 0); break;
            case CommandType::UseAbility: result = useAbility(command.abilityIndex, command.target); break;
            case CommandType::EndTurn:
                endTurn();
                return ActionResult::Done;
            default:
                // сохранение, загрузка, меню и вид - не игровые команды
                return ActionResult::Done;
        }
        world_->updateVisibility();
        skipEmptyUpgrades();
        checkLevelState();
        return result;
    }

    // переход на следующий уровень
    void nextLevel() {
        if (state_ != GameState::LevelCompleted) {
            return;
        }
        // робот игрока переходит на новый уровень с рангом, способностями, опытом и здоровьем
        Robot player = std::move(world_->getPlayerRobot());
        player.setCurrentEnergy(player.getMaxEnergy()); // энергия сбрасывается
        if (!difficulty_.has(Modifier::KeepStatuses)) {
            player.clearStatuses();                     // статусы снимаются
        }
        player.resetMovement();
        ++level_;
        setWorld(generator_.createLevel(level_, std::move(player), difficulty_));
        state_ = GameState::PlayerTurn;
        notify(EventType::LevelStarted, level_);
        beginTurn();
    }

    //информация об игре

    const World& getWorld() const { return *world_; }
    GameState getState() const { return state_; }
    int getLevel() const { return level_; }
    int getLevelCount() const { return LevelGenerator::LevelCount; }
    int getTurn() const { return turn_; }
    bool isAbilityUsedThisTurn() const { return abilityUsedThisTurn_; }
    const DifficultySettings& getDifficulty() const { return difficulty_; }

private:
    void setWorld(std::unique_ptr<World> world) {
        world_ = std::move(world);
        for (Observer* observer : observers_) {
            world_->getEvents().subscribe(observer);
        }
    }

    void notify(EventType type, int value) {
        world_->getEvents().notify(Event(type, Faction::Player, Faction::Player, value));
    }
    
    void collectOptions(std::vector<std::string>& texts, std::vector<AbilityType>& types,
                        std::vector<bool>& isUpgrade) const {
        const Robot& player = world_->getPlayerRobot();
        for (AbilityType type : AbilityFactory::getAllTypes()) {
            if (state_ == GameState::ChoosingStartAbility) {
                texts.push_back(AbilityFactory::create(type)->getDescription());
                types.push_back(type);
                isUpgrade.push_back(false);
            } else if (!player.hasAbility(type)) {
                texts.push_back("Learn: " + AbilityFactory::create(type)->getDescription());
                types.push_back(type);
                isUpgrade.push_back(false);
            } else if (!difficulty_.has(Modifier::NoUpgrades) && player.findAbility(type)->canUpgrade()) {
                texts.push_back("Upgrade: " + player.findAbility(type)->getUpgradeDescription());
                types.push_back(type);
                isUpgrade.push_back(true);
            }
        }
    }

    // если выбирать нечего повышение просто сгорает
    void skipEmptyUpgrades() {
        Robot& player = world_->getPlayerRobot();
        while (player.getPendingUpgrades() > 0 && getChoiceOptions().empty()) {
            player.spendUpgrade();
        }
    }

    ActionResult movePlayerBy(int dx, int dy) {
        Robot& player = world_->getPlayerRobot();
        Position current = world_->getPositionOf(player);
        Position target(current.getX() + dx, current.getY() + dy);
        if (world_->moveRobot(player, target) != World::MoveResult::Blocked) {
            return ActionResult::Done;
        }
        if (player.isMovementBlocked()) {
            return ActionResult::Slowed;
        }
        return ActionResult::Blocked;
    }

    ActionResult useAbility(std::size_t index, const Position& target) {
        Robot& player = world_->getPlayerRobot();
        if (index >= player.getAbilityCount()) {
            return ActionResult::NoSuchAbility;
        }
        if (difficulty_.has(Modifier::OneAbilityPerTurn) && abilityUsedThisTurn_) {
            return ActionResult::AbilityLimit;
        }
        switch (world_->useAbility(player, player.getAbility(index), target)) {
            case World::AbilityResult::Used:
                abilityUsedThisTurn_ = true;
                return ActionResult::Done;
            case World::AbilityResult::NotEnoughEnergy: return ActionResult::NotEnoughEnergy;
            case World::AbilityResult::InvalidTarget: return ActionResult::InvalidTarget;
            case World::AbilityResult::Overloaded: return ActionResult::Overloaded;
        }
        return ActionResult::Done;
    }

    // игрок закончил ход: ходят враги, восстанавливается энергия, тикают статусы
    void endTurn() {
        processEnemyTurn();
        restoreEnergyForAll();
        world_->updateStatuses();
        checkLevelState();
        if (state_ == GameState::PlayerTurn) {
            beginTurn();
        }
    }

    void beginTurn() {
        ++turn_;
        notify(EventType::TurnStarted, turn_);
        Robot& player = world_->getPlayerRobot();
        player.resetMovement();
        abilityUsedThisTurn_ = false;
        if (difficulty_.has(Modifier::RandomStatusEachTurn)) {
            StatusType type = static_cast<StatusType>(Random::range(0, 3));
            world_->addStatusTo(player, StatusFactory::create(type));
        }
        world_->updateVisibility();
    }

    void processEnemyTurn() {
        for (Robot& robot : world_->getRobots()) {
            if (robot.getFaction() != Faction::Enemy || !robot.isAlive()) {
                continue;
            }
            robot.resetMovement();
            ai_.takeTurn(robot, *world_);
        }
    }

    void restoreEnergyForAll() {
        for (Robot& robot : world_->getRobots()) {
            if (robot.isAlive()) {
                robot.restoreEnergy(EnergyRestorePerTurn);
            }
        }
    }

    // проверка: проиграли, прошли уровень или прошли всю игру
    void checkLevelState() {
        if (state_ != GameState::PlayerTurn) {
            return;
        }
        if (!world_->getPlayerRobot().isAlive()) {
            state_ = GameState::Lost;
            notify(EventType::GameLost, level_);
            return;
        }
        if (world_->hasLivingEnemies()) {
            return;
        }
        if (generator_.hasLevel(level_ + 1)) {
            state_ = GameState::LevelCompleted;
            notify(EventType::LevelCompleted, level_);
        } else {
            state_ = GameState::Won;
            notify(EventType::GameWon, level_);
        }
    }

    static constexpr int EnergyRestorePerTurn = 5;

    LevelGenerator generator_;
    DifficultySettings difficulty_;
    std::unique_ptr<World> world_;
    std::vector<Observer*> observers_;
    EnemyAI ai_;
    GameState state_ = GameState::ChoosingStartAbility;
    int level_ = 1;
    int turn_ = 0;
    bool abilityUsedThisTurn_ = false;
};

#endif //OOP_LAB_GAME_H
