//
// Created by MECHREVO on 06.10.2026.
//

#include "Robot.h"
#include <algorithm>
#include <stdexcept>

namespace{
    constexpr int AtkEnergyCost = 5;
    constexpr int HealEnergyCost = 3;
    constexpr int HealPower = 10;

    constexpr int MaxHealthGrowth = 10;

    constexpr int AttackGrowth = 2;

    constexpr int MaxEnergyGrowth = 5;

    constexpr double XpToNextRankMultiplier = 1.5;

    constexpr int XpPerKill = 10;

    constexpr int AttackMovementCost = 1;

    //constexpr int XpPerAttack = 10;
    //Не знаю необходимо это или нет, в рпг только за победы опыт даётся вроде, но как будто не всегда
    //constexpr int XpPerHeal = 5;
}

Robot::Robot(Faction faction,
        int maxHealth,
        int attackPower,
        int maxEnergy,
        int speed,
        int visibilityRange,
        int expToNextRank)
    : faction_(faction),
      maxHealth_(maxHealth),
      currentHealth_(maxHealth),
      attackPower_(attackPower),
      maxEnergy_(maxEnergy),
      currentEnergy_(maxEnergy),
      rank_(1),
      curExp_(0),
      expToNextRank_(expToNextRank),
      speed_(speed),
      remainingMovement_(speed),
      visibilityRange_(visibilityRange) {
    if (maxHealth_ <= 0) {
        throw std::invalid_argument("maxHealth must be positive");
    }
    if (attackPower_ < 0) {
        throw std::invalid_argument("attackPower must be non-negative");
    }
    if (maxEnergy_ <= 0) {
        throw std::invalid_argument("maxEnergy must be positive");
    }
    if (speed_ < 0) {
        throw std::invalid_argument("speed must be non-negative");
    }
    if (visibilityRange_ < 0) {
        throw std::invalid_argument("visibilityRange must be non-negative");
    }
    if (expToNextRank <= 0) {
        throw std::invalid_argument("experienceForNextRank must be positive");
    }
}

// getters

Faction Robot::getFaction() const {
    return faction_;
}

int Robot::getMaxHealth() const {
    return maxHealth_;
}

int Robot::getCurrentHealth() const {
    return currentHealth_;
}

int Robot::getAttackPower() const {
    return attackPower_;
}

int Robot::getMaxEnergy() const {
    return maxEnergy_;
}

int Robot::getCurrentEnergy() const {
    return currentEnergy_;
}

int Robot::getRank() const {
    return rank_;
}

int Robot::getCurExp() const {
    return curExp_;
}

int Robot::getExpToNextRank() const {
    return expToNextRank_;
}

int Robot::getSpeed() const {
    return speed_;
}

int Robot::getRemainingMovment() const {
    return remainingMovement_;
}

int Robot::getVisibilityRange() const {
    return visibilityRange_;
}

// setters

void Robot::setMaxHealth(int value) {
    if (value <= 0) {
        throw std::invalid_argument("maxHealth must be positive");
    }
    maxHealth_ = value;
    currentHealth_ = std::min(currentHealth_, maxHealth_);
}

void Robot::setCurrentHealth(int value) {
    if (value < 0 || value > maxHealth_) {
        throw std::invalid_argument("currentHealth out of range");
    }
    currentHealth_ = value;
}

void Robot::setAttackPower(int value) {
    if (value < 0) {
        throw std::invalid_argument("attackPower must be non-negative");
    }
    attackPower_ = value;
}

void Robot::setMaxEnergy(int value) {
    if (value <= 0) {
        throw std::invalid_argument("maxEnergy must be positive");
    }
    maxEnergy_ = value;
    currentEnergy_ = std::min(currentEnergy_, maxEnergy_);
}

void Robot::setCurrentEnergy(int value) {
    if (value < 0 || value > maxEnergy_) {
        throw std::invalid_argument("currentEnergy out of range");
    }
    currentEnergy_ = value;
}

void Robot::setSpeed(int value) {
    if (value < 0) {
        throw std::invalid_argument("speed must be non-negative");
    }
    speed_ = value;
    remainingMovement_ = std::min(remainingMovement_, speed_);
}

void Robot::setVisibilityRange(int value) {
    if (value < 0) {
        throw std::invalid_argument("visibilityRange must be non-negative");
    }
    visibilityRange_ = value;
}

void Robot::setExpToNextRank(int value) {
    if (value <= 0) {
        throw std::invalid_argument("experienceForNextRank must be positive");
    }
    expToNextRank_ = value;
}
void Robot::setRank(int value) {
    if (value < 1) {
        throw std::invalid_argument("rank must be at least 1");
    }
    rank_ = value;
}

void Robot::setCurrentExp(int value) {
    if (value < 0 || value >= expToNextRank_) {
        throw std::invalid_argument("experience out of range");
    }
    curExp_ = value;
}

void Robot::setPendingUpgrades(int value) {
    if (value < 0) {
        throw std::invalid_argument("pending upgrades must be non-negative");
    }
    pendingUpgrades_ = value;
}

void Robot::setRemainingMovement(int value) {
    if (value < 0 || value > speed_) {
        throw std::invalid_argument("remaining movement out of range");
    }
    remainingMovement_ = value;
}


// actions

void Robot::takeDamage(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("damage must be non-negative");
    }
    for (auto& status : statuses_) {
        amount = status->absorbDamage(amount);
    }
    removeExpiredStatuses();
    currentHealth_ = std::max(0, currentHealth_ - amount);
}

void Robot::heal(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("heal amount must be non-negative");
    }
    currentHealth_ = std::min(maxHealth_, currentHealth_ + amount);
}

bool Robot::isAlive() const {
    return currentHealth_ > 0;
}



bool Robot::spendEnergy(int cost) {
    if (cost < 0) {
        throw std::invalid_argument("energy amount must be non-negative");
    }
    if (currentEnergy_ < cost) {
        return false;
    }
    currentEnergy_ -= cost;
    return true;
}

void Robot::restoreEnergy(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("energy amount must be non-negative");
    }
    currentEnergy_ = std::min(maxEnergy_, currentEnergy_ + amount);
}



void Robot::gainExp(int exp) {
    if (exp < 0) {
        throw std::invalid_argument("experience amount must be non-negative");
    }
    curExp_ += exp;
    while (curExp_ >= expToNextRank_) {
        lvlUp();
    }
}

void Robot::lvlUp() {
    curExp_ -= expToNextRank_;
    ++rank_;
    if (faction_ == Faction::Player) {
        ++pendingUpgrades_;
    }
    maxHealth_ += MaxHealthGrowth;
    currentHealth_ = maxHealth_;

    attackPower_ += AttackGrowth;

    maxEnergy_ += MaxEnergyGrowth;
    currentEnergy_ = maxEnergy_;


    expToNextRank_ =
        static_cast<int>(expToNextRank_ * XpToNextRankMultiplier) + 1;
}



void Robot::interactWith(Robot& other) {
    if (!other.isAlive()) {
        return;
    }

    if (other.faction_ != faction_) {

        if (spendEnergy(AtkEnergyCost)) {
            other.takeDamage(attackPower_);
            if (!other.isAlive()) {
                gainExp(XpPerKill);
            }
        }
    } else {
        if (spendEnergy(HealEnergyCost)) {
            if (currentHealth_ <= other.currentHealth_) {
                heal(HealPower);
            } else {
                other.heal(HealPower);
            }
        }
    }
}
//Движение

void Robot::resetMovement() {
    remainingMovement_ = speed_;
}

bool Robot::canMove(int cost) const {
    if (cost < 0) {
        throw std::invalid_argument("movement cost must be non-negative");
    }
    return remainingMovement_ >= cost;
}

void Robot::spendMovement(int cost) {
    if (!canMove(cost)) {
        throw std::invalid_argument("not enough movement points");
    }
    remainingMovement_ -= cost;
}


// Способности

void Robot::addAbility(std::unique_ptr<Ability> ability) {
    if (ability == nullptr) {
        throw std::invalid_argument("ability must not be null");
    }
    if (hasAbility(ability->getType())) {
        throw std::invalid_argument("robot already has this ability");
    }
    abilities_.push_back(std::move(ability));
}

bool Robot::hasAbility(AbilityType type) const {
    for (const auto& ability : abilities_) {
        if (ability->getType() == type) {
            return true;
        }
    }
    return false;
}

Ability* Robot::findAbility(AbilityType type) {
    for (auto& ability : abilities_) {
        if (ability->getType() == type) {
            return ability.get();
        }
    }
    return nullptr;
}

const Ability* Robot::findAbility(AbilityType type) const {
    for (const auto& ability : abilities_) {
        if (ability->getType() == type) {
            return ability.get();
        }
    }
    return nullptr;
}

std::size_t Robot::getAbilityCount() const {
    return abilities_.size();
}

Ability& Robot::getAbility(std::size_t index) {
    return *abilities_.at(index);
}

const Ability& Robot::getAbility(std::size_t index) const {
    return *abilities_.at(index);
}

int Robot::getPendingUpgrades() const {
    return pendingUpgrades_;
}

void Robot::spendUpgrade() {
    if (pendingUpgrades_ <= 0) {
        throw std::invalid_argument("no pending upgrades");
    }
    --pendingUpgrades_;
}

void Robot::rewardKill() {
    gainExp(XpPerKill);
}

// Статусы

void Robot::addStatus(std::unique_ptr<Status> status) {
    if (status == nullptr) {
        throw std::invalid_argument("status must not be null");
    }
    for (auto& existing : statuses_) {
        if (existing->getType() == status->getType()) {
            // такой статус уже есть - он сам решает, как сложиться с новым
            existing->merge(*status);
            return;
        }
    }
    statuses_.push_back(std::move(status));
}

bool Robot::hasStatus(StatusType type) const {
    for (const auto& status : statuses_) {
        if (status->getType() == type) {
            return true;
        }
    }
    return false;
}

const std::vector<std::unique_ptr<Status>>& Robot::getStatuses() const {
    return statuses_;
}

bool Robot::isMovementBlocked() const {
    for (const auto& status : statuses_) {
        if (status->blocksMovement()) {
            return true;
        }
    }
    return false;
}

void Robot::clearStatuses() {
    statuses_.clear();
}

bool Robot::onAbilityAttempt() {
    bool blocked = false;
    for (auto& status : statuses_) {
        if (status->onAbilityAttempt()) {
            blocked = true;
        }
    }
    removeExpiredStatuses();
    return blocked;
}

std::vector<std::string> Robot::updateStatuses() {
    int damage = 0;
    std::vector<std::string> expired;
    for (auto& status : statuses_) {
        damage += status->onTurnEnd();
        if (status->isExpired()) {
            expired.push_back(status->getName());
        }
    }
    removeExpiredStatuses();
    // урон наносим уже после цикла: takeDamage сам трогает список статусов
    if (damage > 0) {
        takeDamage(damage);
    }
    return expired;
}

void Robot::removeExpiredStatuses() {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
                       [](const std::unique_ptr<Status>& status) { return status->isExpired(); }),
        statuses_.end());
}