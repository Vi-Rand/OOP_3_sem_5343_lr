//
// Created by MECHREVO on 07.11.2026.
//

#include "Random.h"
#include <chrono>
#include <random>
#include <stdexcept>

namespace {
    std::mt19937& engine() { //генератор ну тип генератора как я понимаю который хорошо работает ибо сипипи эт вам не питончик где все просто и красвио и без всех приколов хдддд
        static std::mt19937 generator(static_cast<unsigned int>(
            std::chrono::steady_clock::now().time_since_epoch().count()));
        return generator; // эта штука работате от времени так что как то так
    }
}

int Random::range(int minValue, int maxValue) {
    if (minValue > maxValue) {
        throw std::invalid_argument("random range is empty");
    }
    std::uniform_int_distribution<int> distribution(minValue, maxValue); //так работает распределение метода рандома на нужный диапазон
    return distribution(engine());
}

void Random::seed(unsigned int value) {
    engine().seed(value);
}
