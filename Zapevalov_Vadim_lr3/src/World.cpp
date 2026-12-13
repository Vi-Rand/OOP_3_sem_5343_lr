//
// Created by MECHREVO on 13.10.2026.
//

#include "World.h"
#include <algorithm>
#include <stdexcept>
#include "Ability.h"
#include "Status.h"
#include "StatusFactory.h"
namespace {
    constexpr int kAttackMovementCost = 1;
}
World::World(int width, int height)
    : field_(width, height),
      playerRobotId_(0) {
}
void World::addRobot(Robot robot, const Position& position) {
    if (!field_.isInside(position)) {
        throw std::invalid_argument("Robot is not inside the field");
    }
    if (!field_.getCell(position).isPassable()) {
        throw std::invalid_argument("Robot position is not passable");
    }
    if (!isCellFree(position)) {
        throw std::invalid_argument("Robot position is not free");
    }
    robots_.push_back(std::move(robot));
    positions_.push_back(position);
}
Robot* World::getRobotAt(const Position& position){
    for (std::size_t i = 0; i < positions_.size(); ++i) {
        if (positions_[i] == position && robots_[i].isAlive()) {
            return &robots_[i];
        }

    }
    return nullptr;
}
const Robot* World::getRobotAt(const Position& position) const {
    for (std::size_t i = 0; i < positions_.size(); ++i) {
        if (positions_[i] == position && robots_[i].isAlive()) {
            return &robots_[i];
        }
    }
    return nullptr;
}
bool World::isCellFree(const Position& position) const {
    return getRobotAt(position) == nullptr;
}
bool World::canMoveTo(const Robot& robot, const Position& position) const {
    if (!field_.isInside(position)) {
        return false;
    }
    const Cell& cell = field_.getCell(position);
    if (!cell.isPassable()) {
        return false;
    }
    if (cell.getMovementCost() > robot.getRemainingMovment()) {
        return false;
    }
    // Замедление запрещает передвижение, но не взаимодействие с соседом
    if (robot.isMovementBlocked() && isCellFree(position)) {
        return false;
    }
    return true;
}
World::MoveResult World::moveRobot(Robot& robot, const Position& target) {
    if (!canMoveTo(robot, target)) {
        return MoveResult::Blocked;
    }

    Robot* other = getRobotAt(target);
    if (other != nullptr) {
        if (!field_.isInside(target)) {
            return MoveResult::Blocked;
        }
        if (!robot.canMove(kAttackMovementCost)) {
            return MoveResult::Blocked;
        }
        robot.spendMovement(kAttackMovementCost);

        bool isEnemy = other->getFaction() != robot.getFaction();
        int energyBefore = robot.getCurrentEnergy();
        int robotHealthBefore = robot.getCurrentHealth();
        int otherHealthBefore = other->getCurrentHealth();
        int rankBefore = robot.getRank();
        robot.interactWith(*other);

        // World сам ничего не печатает, он только сообщает, что произошло
        if (robot.getCurrentEnergy() == energyBefore) {
            events_.notify(Event(EventType::NotEnoughEnergy, robot.getFaction()));
        } else if (isEnemy) {
            events_.notify(Event(EventType::RobotAttacked, robot.getFaction(), other->getFaction(),
                                 otherHealthBefore - other->getCurrentHealth()));
            if (!other->isAlive()) {
                events_.notify(Event(EventType::RobotDied, robot.getFaction(), other->getFaction()));
                notifyRankUp(robot, rankBefore);
            }
        } else {
            int healed = (robot.getCurrentHealth() - robotHealthBefore)
                       + (other->getCurrentHealth() - otherHealthBefore);
            events_.notify(Event(EventType::RobotHealed, robot.getFaction(), other->getFaction(), healed));
        }

        if (isEnemy) {
            return MoveResult::AttackedEnemy;
        }
        return MoveResult::HealedAlly;
    }

    // Клетка свободна — обычное движение
    if (!canMoveTo(robot, target)) {
        return MoveResult::Blocked;
    }

    int index = findRobotIndex(robot);
    if (index < 0) {
        throw std::invalid_argument("robot does not exist");
    }
    robot.spendMovement(field_.getCell(target).getMovementCost());
    positions_[index] = target;
    stepOnCell(robot, target);
    return MoveResult::Moved;
}
GameField& World::getField(){
    return field_;
}
const GameField& World::getField() const {
    return field_;
}
std::vector<Robot>& World::getRobots() {
    return robots_;
}
const std::vector<Robot>& World::getRobots() const {
    return robots_;
}
Robot& World::getPlayerRobot() {
    return robots_.at(playerRobotId_);
}
const Robot& World::getPlayerRobot() const {
    return robots_.at(playerRobotId_);
}

void World::removeDeadRobots() {
//индексы плывут я не знаю мб просто оставлять с флагом черех жизнб но эээ
}
int World::findRobotIndex(const Robot& robot) const {
    for (std::size_t i = 0; i < robots_.size(); ++i) {
        if (&robots_[i] == &robot) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
//debag
Position World::getPositionOf(const Robot& robot) const {
    int index = findRobotIndex(robot);
    if (index < 0) {
        throw std::invalid_argument("robot does not exist");
    }
    return positions_[index];
}
void World::updateVisibility() {
    for (int y = 0; y < field_.getHeight(); ++y) {
        for (int x = 0; x < field_.getWidth(); ++x) {
            field_.getCell(Position(x, y)).setHidden();
        }
    }
    for (std::size_t i = 0; i < robots_.size(); ++i) {
        if (!robots_[i].isAlive()) continue;
        if (robots_[i].getFaction() != Faction::Player) continue;

        Position center = positions_[i];
        int radius = robots_[i].getVisibilityRange();

        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                Position p(center.getX() + dx, center.getY() + dy);
                if (field_.isInside(p)) {
                    field_.getCell(p).setVisible();
                }
            }
        }
    }
}

bool World::hasLivingEnemies() const {
    for (const Robot& robot : robots_) {
        if (robot.getFaction() == Faction::Enemy && robot.isAlive()) {
            return true;
        }
    }
    return false;
}

EventDispatcher& World::getEvents() {
    return events_;
}

World::AbilityResult World::useAbility(Robot& user, Ability& ability, const Position& target) {
    if (user.getCurrentEnergy() < ability.getEnergyCost()) {
        events_.notify(Event(EventType::NotEnoughEnergy, user.getFaction()));
        return AbilityResult::NotEnoughEnergy;
    }
    // цель проверяем до Перегрузки промах по вводу не должен сжигать статус
    if (!ability.canUse(user, *this, target)) {
        return AbilityResult::InvalidTarget;
    }
    if (user.onAbilityAttempt()) {
        events_.notify(Event(EventType::AbilityBlocked, user.getFaction()));
        return AbilityResult::Overloaded;
    }
    user.spendEnergy(ability.getEnergyCost());
    events_.notify(Event(EventType::AbilityUsed, user.getFaction(), user.getFaction(), 0,
                         ability.getName()));
    ability.use(user, *this, target);
    return AbilityResult::Used;
}

bool World::teleportRobot(Robot& robot, const Position& target) {
    if (!field_.isInside(target) || !field_.isPassable(target) || !isCellFree(target)) {
        return false;
    }
    int index = findRobotIndex(robot);
    if (index < 0) {
        throw std::invalid_argument("robot does not exist");
    }
    positions_[index] = target;
    stepOnCell(robot, target);
    return true;
}

int World::damageRobot(Robot& source, Robot& target, int amount) {
    int healthBefore = target.getCurrentHealth();
    int rankBefore = source.getRank();
    target.takeDamage(amount);
    int dealt = healthBefore - target.getCurrentHealth();
    events_.notify(Event(EventType::RobotAttacked, source.getFaction(), target.getFaction(), dealt));
    if (!target.isAlive()) {
        events_.notify(Event(EventType::RobotDied, source.getFaction(), target.getFaction()));
        source.rewardKill();
        notifyRankUp(source, rankBefore);
    }
    return dealt;
}

int World::healRobot(Robot& source, Robot& target, int amount) {
    int healthBefore = target.getCurrentHealth();
    target.heal(amount);
    int healed = target.getCurrentHealth() - healthBefore;
    events_.notify(Event(EventType::RobotHealed, source.getFaction(), target.getFaction(), healed));
    return healed;
}

void World::addStatusTo(Robot& target, std::unique_ptr<Status> status) {
    std::string name = status->getName();
    target.addStatus(std::move(status));
    events_.notify(Event(EventType::StatusApplied, target.getFaction(), target.getFaction(), 0, name));
}

void World::updateStatuses() {
    for (Robot& robot : robots_) {
        if (!robot.isAlive()) {
            continue;
        }
        int healthBefore = robot.getCurrentHealth();
        std::vector<std::string> expired = robot.updateStatuses();

        int lost = healthBefore - robot.getCurrentHealth();
        if (lost > 0) {
            events_.notify(Event(EventType::StatusDamage, robot.getFaction(), robot.getFaction(), lost));
        }
        if (!robot.isAlive()) {
            events_.notify(Event(EventType::RobotDied, robot.getFaction(), robot.getFaction()));
            continue;
        }
        for (const std::string& name : expired) {
            events_.notify(Event(EventType::StatusExpired, robot.getFaction(), robot.getFaction(), 0, name));
        }
    }
}

// Робот наступил на клетку все ее статусы ложатся на робота потом клетка теряет один случайный
void World::stepOnCell(Robot& robot, const Position& position) {
    Cell& cell = field_.getCell(position);
    // копия списка: клетка меняется ниже
    std::vector<StatusType> statuses = cell.getStatuses();
    for (StatusType type : statuses) {
        addStatusTo(robot, StatusFactory::create(type));
    }
    cell.removeRandomStatus();
}

void World::notifyRankUp(const Robot& robot, int oldRank) {
    if (robot.getRank() > oldRank) {
        events_.notify(Event(EventType::RankUp, robot.getFaction(), robot.getFaction(), robot.getRank()));
    }
}
