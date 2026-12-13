//
// Created by MECHREVO on 07.11.2026.
//

#include "EventDispatcher.h"
#include <algorithm>
#include <stdexcept>
//я дурею с этих паттернов
void EventDispatcher::subscribe(Observer* observer) {
    if (observer == nullptr) {
        throw std::invalid_argument("observer must not be null");
    }
    observers_.push_back(observer);
}

void EventDispatcher::unsubscribe(Observer* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer),
                     observers_.end());
}

void EventDispatcher::notify(const Event& event) const {
    for (Observer* observer : observers_) {
        observer->onEvent(event);
    }
}
//получить новость о событии уведомить всех кто должен что чтото случилось 