//
// Created by MECHREVO on 10.10.2026.
//

#include "Position.h"
#include <algorithm>
#include <cstdlib>
#include <ostream>
Position::Position(int x, int y) : x_(x), y_(y) {
}
int Position::getX() const {
    return x_;
}
int Position::getY() const {
    return y_;
}
void Position::setX(int x) {
    x_ = x;
}
void Position::setY(int y) {
    y_ = y;
}
bool Position::operator==(const Position &other) const {
    return x_ == other.x_ && y_ == other.y_;
}
bool Position::operator!=(const Position &other) const {
    return !(*this == other);
}
Position Position::operator+(const Position &other) const {
    return Position(x_ + other.x_, y_ + other.y_);
}
Position Position::operator-(const Position &other) const {
    return Position(x_ - other.x_, y_ - other.y_);
}
int Position::chebyshevDistance(const Position &other) const {
    return std::max(std::abs(x_ - other.x_), std::abs(y_ - other.y_));
}
//Возможно ещё нужен вывод позиции но я не уверен понадобится ли это полноценно
//таки надо для дебага
std::ostream& operator<<(std::ostream& os, const Position& position) {
    os << "(" << position.getX() << ", " << position.getY() << ")";
    return os;
}