//
// Created by MECHREVO on 10.10.2026.
//

#include "GameField.h"
#include <stdexcept>

namespace {
    constexpr int MinFieldSize = 5;
    constexpr int MaxFieldSize = 50;
}

GameField::GameField(int width, int height)
    : width_(width), height_(height),
      cells_(height_, std::vector<Cell>(width_)) {
    if (width_ < MinFieldSize || width_ > MaxFieldSize) {
        throw std::invalid_argument("field width out of allowed range");
    }
    if (height_ < MinFieldSize || height_ > MaxFieldSize) {
        throw std::invalid_argument("field height out of allowed range");
    }
}
int GameField::getWidth() const {
    return width_;
}
int GameField::getHeight() const{
    return height_;
}
bool GameField::isInside(const Position &position) const {
    return position.getX() >= 0 && position.getX() < width_ &&
        position.getY() >= 0 && position.getY() < height_;
}
Cell& GameField::getCell(const Position &position) {
    validatePosition(position);
    return cells_[position.getY()][position.getX()];
}
const Cell& GameField::getCell(const Position &position) const {
    validatePosition(position);
    return cells_[position.getY()][position.getX()];
}
bool GameField::isPassable(const Position &position) const {
    return getCell(position).isPassable();
}
int GameField::getMovementCost(const Position &position) const {
    return getCell(position).getMovementCost();
}
void GameField::setCell(const Position &position, const Cell &cell) {
    validatePosition(position);
    cells_[position.getY()][position.getX()] = cell;
}
void GameField::validatePosition(const Position &position) const {
    if (!isInside(position)) {
        throw std::invalid_argument("position outside the field");
    }
}