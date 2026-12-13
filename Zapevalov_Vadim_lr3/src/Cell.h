//
// Created by MECHREVO on 10.10.2026.
//

#ifndef OOP_LAB_CELL_H
#define OOP_LAB_CELL_H
#include <vector>
#include "StatusType.h"

class Cell {
    public:
    Cell();
    Cell(bool isPassable, int movementCost);

    bool isPassable() const;
    int getMovementCost() const;
    bool isExplored() const;
    bool isVisible() const;

    void setPassable(bool isPassable);
    void setMovementCost(int movementCost);

    void setExplored();
    void setVisible();
    void setHidden();
    // статусы
    const std::vector<StatusType>& getStatuses() const;
    bool hasStatuses() const;
    void addStatus(StatusType type);
    void removeRandomStatus();
    private:
    bool isExplored_ = false;
    bool isVisible_ = false;
    bool isPassable_ = true;
    int movementCost_ = 1;
    std::vector<StatusType> statuses_;

};


#endif //OOP_LAB_CELL_H
