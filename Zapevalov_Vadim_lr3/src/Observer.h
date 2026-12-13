//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_OBSERVER_H
#define OOP_LAB_OBSERVER_H
#include "Event.h"
class Observer {
public:
    virtual ~Observer() = default;
    virtual void onEvent(const Event& event) = 0;
};
#endif //OOP_LAB_OBSERVER_H
