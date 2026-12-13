//
// Created by MECHREVO on 10.10.2026.
//

#ifndef OOP_LAB_POSITION_H
#define OOP_LAB_POSITION_H

#include <iosfwd>
class Position {
    public:
    Position() = default;
    Position(int x, int y);

    int getX() const;
    int getY() const;

    void setX(int x);
    void setY(int y);

    bool operator==(const Position &position) const;
    bool operator!=(const Position &position) const;

    Position operator+(const Position &position) const;
    Position operator-(const Position &position) const;
    //дистанция по человечески
    int chebyshevDistance(const Position &position) const;
    private:
    int x_ = 0;
    int y_ = 0;
    //дистанция по человечески

};

std::ostream& operator<<(std::ostream& os, const Position& position);
#endif //OOP_LAB_POSITION_H
