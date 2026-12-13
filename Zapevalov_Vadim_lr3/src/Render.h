//
// Created by MECHREVO on 13.10.2026.
//

#ifndef OOP_LAB_RENDER_H
#define OOP_LAB_RENDER_H
#include <iomanip>
#include <ostream>
#include <string>
#include <vector>

#include "Cell.h"
#include "DifficultySettings.h"
#include "Faction.h"
#include "GameField.h"
#include "GameState.h"
#include "Position.h"
#include "RenderStyle.h"
#include "Robot.h"
#include "World.h"

// Система визуализации выводит то что ей передали
// Style - параметр шаблона, выбирает стиль отображения:
//   стандартные символы и цвета
//   или символы и цвета из файла render.txt
template <typename Style>
class Renderer {
public:
    explicit Renderer(std::ostream& output) : output_(output) {
        enableAnsiColors();
    }

    const Style& getStyle() const {
        return style_;
    }

    void render(const World& world) const {
        const GameField& field = world.getField();
        // шапка с номерами столбцов, чтобы можно было вводить координаты цели
        if (field.getWidth() > 10) {
            output_ << "   ";
            for (int x = 0; x < field.getWidth(); ++x) {
                output_ << x / 10;
            }
            output_ << "\n";
        }
        output_ << "   ";
        for (int x = 0; x < field.getWidth(); ++x) {
            output_ << x % 10;
        }
        output_ << "\n";
        for (int y = 0; y < field.getHeight(); ++y) {
            output_ << std::setw(2) << y << " ";
            for (int x = 0; x < field.getWidth(); ++x) {
                renderCell(world, Position(x, y));
            }
            output_ << "\n";
        }
    }

    void renderLegend() const {
        const char* names[EntityCount] = {"player", "enemy", "wall", "passable cost 1",
                                          "rough terrain cost 3", "unknown", "cell with statuses"};
        output_ << "Legend:\n";
        for (int i = 0; i < EntityCount - 1; ++i) {
            output_ << " " << style_.getSymbol(ViewMode::Standard, static_cast<Entity>(i))
                    << " - " << names[i] << "\n";
        }
        output_ << "View modes (view_mode key switches them):\n";
        for (int m = 0; m < ViewModeCount; ++m) {
            ViewMode mode = static_cast<ViewMode>(m);
            output_ << " " << getViewModeName(mode) << ":";
            bool any = false;
            for (int i = 0; i < EntityCount; ++i) {
                const std::string& color = style_.getColor(mode, static_cast<Entity>(i));
                if (!color.empty()) {
                    output_ << " " << color << style_.getSymbol(mode, static_cast<Entity>(i))
                            << ResetColor << " " << names[i] << ";";
                    any = true;
                }
            }
            if (!any) {
                output_ << " no highlight";
            }
            output_ << "\n";
        }
        output_ << "\n";
    }

    void renderStatus(const World& world) const {
        const Robot& player = world.getPlayerRobot();
        output_ << "HP: " << player.getCurrentHealth() << "/" << player.getMaxHealth()
                << " | Energy: " << player.getCurrentEnergy() << "/" << player.getMaxEnergy()
                << " | Rank: " << player.getRank()
                << " | Exp: " << player.getCurExp() << "/" << player.getExpToNextRank()
                << " | Movement: " << player.getRemainingMovment() << "/" << player.getSpeed()
                << '\n';
        if (!player.getStatuses().empty()) {
            output_ << "Statuses:";
            for (const auto& status : player.getStatuses()) {
                output_ << " " << status->getDescription() << ";";
            }
            output_ << '\n';
        }
    }

    void renderAbilities(const World& world) const {
        const Robot& player = world.getPlayerRobot();
        for (std::size_t i = 0; i < player.getAbilityCount(); ++i) {
            output_ << " [" << i + 1 << "] " << player.getAbility(i).getDescription() << '\n';
        }
    }

    // levelCount == 0 - бесконечный режим
    void renderLevelInfo(int level, int levelCount, int turn) const {
        output_ << "Level " << level;
        if (levelCount > 0) {
            output_ << "/" << levelCount;
        } else {
            output_ << " (endless)";
        }
        output_ << " | Turn " << turn << " | View: " << getViewModeName(viewMode_) << "\n";
    }

    void renderDifficulty(const DifficultySettings& difficulty) const {
        const char* names[] = {"Easy", "Normal", "Hard"};
        const char* modifiers[DifficultySettings::ModifierCount] = {
            "only one ability per turn",
            "random status every turn",
            "statuses stay between levels",
            "no ability upgrades on rank up",
        };
        output_ << "Difficulty: " << names[static_cast<int>(difficulty.getDifficulty())]
                << " (enemy strength " << difficulty.getEnemyStrengthPercent() << "%)\n";
        bool any = false;
        for (int i = 0; i < DifficultySettings::ModifierCount; ++i) {
            if (difficulty.has(static_cast<Modifier>(i))) {
                output_ << " Modifier: " << modifiers[i] << "\n";
                any = true;
            }
        }
        if (!any) {
            output_ << " No modifiers\n";
        }
    }

    void renderMenu(const std::string& title, const std::vector<std::string>& options) const {
        output_ << title << "\n";
        for (std::size_t i = 0; i < options.size(); ++i) {
            output_ << " " << i + 1 << ") " << options[i] << "\n";
        }
    }

    void renderMessage(const std::string& text) const {
        output_ << text << "\n";
    }

    // подсказка для ввода, без перевода строки
    void renderPrompt(const std::string& text) const {
        output_ << text << std::flush;
    }

    void renderActionResult(ActionResult result) const {
        switch (result) {
            case ActionResult::Blocked: output_ << "Cannot move there.\n"; break;
            case ActionResult::Slowed: output_ << "You are slowed and cannot move.\n"; break;
            case ActionResult::NoSuchAbility: output_ << "You have no such ability.\n"; break;
            case ActionResult::InvalidTarget: output_ << "This ability cannot be used there.\n"; break;
            case ActionResult::AbilityLimit:
                output_ << "Difficulty modifier: only one ability per turn.\n";
                break;
            // о нехватке энергии и перегрузке уже сообщили события
            case ActionResult::NotEnoughEnergy:
            case ActionResult::Overloaded:
            case ActionResult::Done:
                break;
        }
    }

    void nextViewMode() {
        viewMode_ = static_cast<ViewMode>((static_cast<int>(viewMode_) + 1) % ViewModeCount);
    }

private:
    void renderCell(const World& world, const Position& position) const {
        const Cell& cell = world.getField().getCell(position);
        const Robot* robot = nullptr;
        Entity entity = Entity::Unknown;
        if (cell.isExplored()) {
            if (cell.isVisible()) {
                robot = world.getRobotAt(position);
            }
            entity = getEntity(cell, robot);
        }
        char symbol = style_.getSymbol(viewMode_, entity);
        std::string color = style_.getColor(viewMode_, entity);
        // статусы клетки - текущая информация, поэтому подсвечиваем только видимые клетки
        const std::string& statusColor = style_.getColor(viewMode_, Entity::StatusCell);
        if (robot == nullptr && cell.isVisible() && cell.hasStatuses() && !statusColor.empty()) {
            color = statusColor;
        }
        if (color.empty()) {
            output_ << symbol;
        } else {
            output_ << color << symbol << ResetColor;
        }
    }

    Entity getEntity(const Cell& cell, const Robot* robot) const {
        if (robot != nullptr) {
            return robot->getFaction() == Faction::Player ? Entity::Player : Entity::Enemy;
        }
        if (!cell.isPassable()) {
            return Entity::Wall;
        }
        if (cell.getMovementCost() >= RoughCost) {
            return Entity::Rough;
        }
        return Entity::Floor;
    }

    static const char* getViewModeName(ViewMode mode) {
        switch (mode) {
            case ViewMode::Standard: return "Standard";
            case ViewMode::Enemies: return "Enemies";
            case ViewMode::Impassable: return "Impassable";
            case ViewMode::StatusCells: return "Status cells";
        }
        return "";
    }

    static constexpr int RoughCost = 3;

    Style style_;
    std::ostream& output_;
    ViewMode viewMode_ = ViewMode::Standard;
};

#endif //OOP_LAB_RENDER_H
