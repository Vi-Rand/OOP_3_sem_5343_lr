//
// Created by MECHREVO on 10.10.2026.
//

#include "Cell.h"
#include <stdexcept>
#include "Random.h"
namespace {
    constexpr int MinMovementCost = 1;
    constexpr std::size_t MaxStatuses = 2;
}
Cell::Cell()= default;
Cell::Cell(bool isPassable, int movementCost)
    : isPassable_(isPassable), movementCost_(movementCost) {
    if (movementCost_ < MinMovementCost){
        throw std::invalid_argument("MovementCost must be at least 1.");
    }
}
bool Cell::isPassable() const {
    return isPassable_;
}
int Cell::getMovementCost() const {
    return movementCost_;
}

bool Cell::isExplored() const {
    return isExplored_;
}
bool Cell::isVisible() const {
    return isVisible_;
}
void Cell::setPassable(bool passable) {
    isPassable_ = passable;
}
void Cell::setExplored() {
    isExplored_ = true;
}
void Cell::setVisible() {
    isVisible_ = true;
    isExplored_ = true;
}
void Cell::setHidden() {
    isVisible_ = false;
}
const std::vector<StatusType>& Cell::getStatuses() const {
    return statuses_;
}
bool Cell::hasStatuses() const {
    return !statuses_.empty();
}
void Cell::addStatus(StatusType type) {
    if (statuses_.size() >= MaxStatuses) {
        throw std::invalid_argument("cell can hold at most 2 statuses.");
    }
    statuses_.push_back(type);
}
void Cell::removeRandomStatus() {
    if (statuses_.empty()) {
        return;
    }
    int index = Random::range(0, static_cast<int>(statuses_.size()) - 1);
    statuses_.erase(statuses_.begin() + index);
}
