//
// Created by MECHREVO on 07.11.2026.
//

#ifndef OOP_LAB_EVENTDISPATCHER_H
#define OOP_LAB_EVENTDISPATCHER_H
#include <vector>
#include "Event.h"
#include "Observer.h"

//сюда передаются события а диспетчер перессылает всем кому должен что нужно делать
//типа чтобы логика не знала кто что делает
//требования вот эти отсутвия связей и знаний конечно жесткие
class EventDispatcher {
public:
    void subscribe(Observer* observer);
    void unsubscribe(Observer* observer);
    void notify(const Event& event) const;
private:
    std::vector<Observer*> observers_;
};


#endif //OOP_LAB_EVENTDISPATCHER_H
