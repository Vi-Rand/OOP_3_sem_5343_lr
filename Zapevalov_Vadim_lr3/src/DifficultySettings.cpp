//
// Created by MECHREVO on 12.12.2026.
//

#include "DifficultySettings.h"
#include <vector>
#include "Random.h"

namespace {
    constexpr int EasyStrength = 75;
    constexpr int NormalStrength = 100;
    constexpr int HardStrength = 140;

    constexpr int EasyModifiers = 0;
    constexpr int NormalModifiers = 1;
    constexpr int HardModifiers = 2;
}

DifficultySettings::DifficultySettings(Difficulty difficulty) : difficulty_(difficulty) {
}

void DifficultySettings::rollModifiers() {
    for (bool& modifier : modifiers_) {
        modifier = false;
    }
    int count = EasyModifiers;
    if (difficulty_ == Difficulty::Normal) {
        count = NormalModifiers;
    } else if (difficulty_ == Difficulty::Hard) {
        count = HardModifiers;
    }
    //лучайные модификаторы без повторов
    std::vector<int> pool = {0, 1, 2, 3};
    for (int i = 0; i < count; ++i) {
        int index = Random::range(0, static_cast<int>(pool.size()) - 1);
        modifiers_[pool[index]] = true;
        pool.erase(pool.begin() + index);
    }
}

Difficulty DifficultySettings::getDifficulty() const {
    return difficulty_;
}

bool DifficultySettings::has(Modifier modifier) const {
    return modifiers_[static_cast<int>(modifier)];
}

void DifficultySettings::setModifier(Modifier modifier, bool enabled) {
    modifiers_[static_cast<int>(modifier)] = enabled;
}

int DifficultySettings::getEnemyStrengthPercent() const {
    switch (difficulty_) {
        case Difficulty::Easy: return EasyStrength;
        case Difficulty::Normal: return NormalStrength;
        case Difficulty::Hard: return HardStrength;
    }
    return NormalStrength;
}
