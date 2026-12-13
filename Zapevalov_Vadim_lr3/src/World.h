//
// Created by MECHREVO on 13.10.2026.
//

#ifndef OOP_LAB_WORLD_H
#define OOP_LAB_WORLD_H
#include <memory>
#include <vector>
#include "EventDispatcher.h"
#include "GameField.h"
#include "Position.h"
#include "Robot.h"

class Ability;
class Status;

class World {
    public:
    enum class MoveResult {
        Moved,
        AttackedEnemy,
        HealedAlly,
        Blocked
    };
    enum class AbilityResult {
        Used,
        NotEnoughEnergy,
        InvalidTarget,
        Overloaded
    };
    World(int width, int height);
    void addRobot(Robot robot, const Position& position);

    Robot* getRobotAt(const Position& position);
    const Robot* getRobotAt(const Position& position) const;

    bool isCellFree(const Position& position) const;

    bool canMoveTo(const Robot& robot, const Position& target) const;

    MoveResult moveRobot(Robot& robot, const Position& target);

    GameField& getField();
    const GameField& getField() const;

    std::vector<Robot>& getRobots();
    const std::vector<Robot>& getRobots() const;

    Robot& getPlayerRobot();
    const Robot& getPlayerRobot() const;

    void removeDeadRobots();
    void updateVisibility();
    bool hasLivingEnemies() const;

    // события
    EventDispatcher& getEvents();

    // способности и статусы
    //  проверяет энергию, цель, Перегрузку, списывает энергию
    AbilityResult useAbility(Robot& user, Ability& ability, const Position& target);
    bool teleportRobot(Robot& robot, const Position& target);
    int damageRobot(Robot& source, Robot& target, int amount);
    int healRobot(Robot& source, Robot& target, int amount);
    void addStatusTo(Robot& target, std::unique_ptr<Status> status);
    // конец хода дот снятие статусов и тд
    void updateStatuses();
    //дебагг
    Position getPositionOf(const Robot& robot) const;
    private:
    int findRobotIndex(const Robot& robot) const;
    void stepOnCell(Robot& robot, const Position& position);
    void notifyRankUp(const Robot& robot, int oldRank);
    GameField field_;
    EventDispatcher events_;
    std::vector<Robot> robots_;
    std::vector<Position> positions_;
    int playerRobotId_;


};


#endif //OOP_LAB_WORLD_H
