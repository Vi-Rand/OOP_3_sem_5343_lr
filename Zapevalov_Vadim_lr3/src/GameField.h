//
// Created by MECHREVO on 10.10.2026.
//

#ifndef OOP_LAB_GAMEFIELD_H
#define OOP_LAB_GAMEFIELD_H

#include <vector>

#include "Cell.h"
#include "Position.h"
class GameField {
    public:
    GameField(int width, int height);
    int getWidth() const;
    int getHeight() const;

    bool isInside(const Position &position) const;

    Cell& getCell(const Position &position);
    const Cell& getCell(const Position &position) const;

    bool isPassable(const Position &position) const;
    int getMovementCost(const Position &position) const;
    void setCell(const Position &position, const Cell &cell);
    private:
    void validatePosition(const Position &position) const;

    int width_, height_;
    std::vector<std::vector<Cell>> cells_;
};


#endif //OOP_LAB_GAMEFIELD_H
