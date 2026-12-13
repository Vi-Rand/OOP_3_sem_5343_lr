//
// Created by MECHREVO on 06.10.2026.
//

#ifndef OOP_LAB_ROBOT_H
#define OOP_LAB_ROBOT_H
#include <memory>
#include <string>
#include <vector>
#include "Ability.h"
#include "Faction.h"
#include "Status.h"

class Robot {
    public:
    Robot(Faction faction,
        int maxHealth,
        int attackPower,
        int maxEnergy,
        int speed,
        int visibilityRange,
        int expToNextRank);
    //getters
    Faction getFaction() const;

    int getMaxHealth() const;
    int getCurrentHealth() const;
    bool isAlive() const;

    int getAttackPower() const;

    int getMaxEnergy() const;
    int getCurrentEnergy() const;

    int getSpeed() const;
    int getRemainingMovment() const;

    int getVisibilityRange() const;

    int getRank() const;
    int getExpToNextRank() const;
    int getCurExp() const;

    //Setters
    void setMaxHealth(int maxHealth);
    void setCurrentHealth(int currentHealth);

    void setAttackPower(int atackPower);

    void setMaxEnergy(int maxEnergy);
    void setCurrentEnergy(int currentEnergy);

    void setSpeed(int speed);
    void setVisibilityRange(int visibilityRange);
    void setExpToNextRank(int expToNextRank);
    // нужны для загрузки сохранения
    void setRank(int rank);
    void setCurrentExp(int exp);
    void setPendingUpgrades(int pendingUpgrades);
    void setRemainingMovement(int movement);

    //actions(?)
    void takeDamage(int damage);
    void heal(int amount);
    void isAlive(bool alive);
    //exp
    void gainExp(int exp);

    //interactoins
    void interactWith(Robot& other);
    //movement
    void resetMovement();
    bool canMove(int cost) const;
    void spendMovement(int cost);

    //Energy
    bool spendEnergy(int amount);
    void restoreEnergy(int amount);
    //Abilities
    void addAbility(std::unique_ptr<Ability> ability);
    bool hasAbility(AbilityType type) const;
    Ability* findAbility(AbilityType type);
    const Ability* findAbility(AbilityType type) const;
    std::size_t getAbilityCount() const;
    Ability& getAbility(std::size_t index);
    const Ability& getAbility(std::size_t index) const;

    //Rank-up choices только игрока
    int getPendingUpgrades() const;
    void spendUpgrade();
    void rewardKill();

    //Statuses
    void addStatus(std::unique_ptr<Status> status);
    bool hasStatus(StatusType type) const;
    const std::vector<std::unique_ptr<Status>>& getStatuses() const;
    bool isMovementBlocked() const;
    // снять все статусы при переходе на следующий уровень
    void clearStatuses();

    // робот пытается применить способность; true  запрет
    bool onAbilityAttempt();
    // конец хода: статусы наносят дот и уменьшают длительность,
    // закончившиеся убираются возвращает названия закончившихся
    std::vector<std::string> updateStatuses();

    private:
    void removeExpiredStatuses();
    void lvlUp();
    Faction faction_;

    int maxHealth_;
    int currentHealth_;
    int attackPower_;
    int maxEnergy_;
    int currentEnergy_;
    int rank_;
    int expToNextRank_;
    int curExp_;
    int speed_;
    int remainingMovement_;
    int visibilityRange_;
    int pendingUpgrades_ = 0;
    std::vector<std::unique_ptr<Ability>> abilities_;
    std::vector<std::unique_ptr<Status>> statuses_;
};


#endif //OOP_LAB_ROBOT_H
