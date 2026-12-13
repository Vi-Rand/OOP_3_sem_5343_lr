//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_GAMESTATE_H
#define OOP_LAB_GAMESTATE_H
// В каком состоянии сейчас игра
enum class GameState {
    ChoosingStartAbility, // игрок выбирает первую способность
    PlayerTurn,           // игрок может делать ходы
    LevelCompleted,       // ожидание перехода на следующий уровень
    Won,                  // пройдены все уровни
    Lost,                 // робот игрока уничтожен
};

// Игра только возвращает результат чем закончилось
// а что выводить решает визуализация
enum class ActionResult {
    Done,
    Blocked,         // нельзя пройти в клетку
    Slowed,          // игрок замедлен
    NoSuchAbility,
    InvalidTarget,
    NotEnoughEnergy,
    Overloaded,
    AbilityLimit,    // модификатор сложности: одна способность за ход
};
#endif //OOP_LAB_GAMESTATE_H
