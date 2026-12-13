//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_DIFFICULTYSETTINGS_H
#define OOP_LAB_DIFFICULTYSETTINGS_H

enum class Difficulty {
    Easy,
    Normal,
    Hard,
};

// Модификаторы, которые случайно добавляются в зависимости от сложности
enum class Modifier {
    OneAbilityPerTurn,    // можно использовать только 1 способность 1 раз за ход
    RandomStatusEachTurn, // каждый ход на игрока накладывается случайный статус
    KeepStatuses,         // статусы не снимаются при переходе на новый уровень
    NoUpgrades,           // при повышении ранга нельзя улучшать способности
};

// Настройки сложности: уровень сложности + включенные модификаторы
class DifficultySettings {
public:
    static constexpr int ModifierCount = 4;

    explicit DifficultySettings(Difficulty difficulty = Difficulty::Normal);

    // случайно выбрать модификаторы: Easy - 0, Normal - 1, Hard - 2
    void rollModifiers();

    Difficulty getDifficulty() const;
    bool has(Modifier modifier) const;
    void setModifier(Modifier modifier, bool enabled);

    // во сколько процентов от обычного будут здоровье и атака врагов
    int getEnemyStrengthPercent() const;
private:
    Difficulty difficulty_;
    bool modifiers_[ModifierCount] = {};
};


#endif //OOP_LAB_DIFFICULTYSETTINGS_H
