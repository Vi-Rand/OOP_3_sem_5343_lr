//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_RENDERSTYLE_H
#define OOP_LAB_RENDERSTYLE_H
#include <string>

// Режимы отображения поля
enum class ViewMode {
    Standard,
    Enemies,
    Impassable,
    StatusCells,
};

// Что изображается в клетке
enum class Entity {
    Player,
    Enemy,
    Wall,
    Floor,
    Rough,
    Unknown,
    StatusCell, // только цвет подсветки
};

constexpr int ViewModeCount = 4;
constexpr int EntityCount = 7;
constexpr const char* ResetColor = "\033[0m";

// В консоли Windows ANSI-цвета нужно включать вручную
void enableAnsiColors();


class RenderStyle {
public:
    RenderStyle(); // стандартные символы и цвета

    char getSymbol(ViewMode mode, Entity entity) const;
    // ANSI-код цвета, пустая строка - без цвета
    const std::string& getColor(ViewMode mode, Entity entity) const;
    // пустая строка - всё хорошо
    const std::string& getError() const;
protected:
    void setDefaults();
    void set(ViewMode mode, Entity entity, char symbol, const std::string& color);

    char symbols_[ViewModeCount][EntityCount];
    std::string colors_[ViewModeCount][EntityCount];
    std::string error_;
};

// Стандартная визуализация - ничего не меняет
class DefaultStyle : public RenderStyle {
};

// Визуализация, настраиваемая через файл
class FileStyle : public RenderStyle {
public:
    explicit FileStyle(const std::string& fileName = "render.txt");
private:
    bool loadFromFile(const std::string& fileName);
    bool fail(const std::string& reason);
};


#endif //OOP_LAB_RENDERSTYLE_H
