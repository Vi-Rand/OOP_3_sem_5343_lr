//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_GAMECONTROLLER_H
#define OOP_LAB_GAMECONTROLLER_H
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "Command.h"
#include "ConsoleLogger.h"
#include "Game.h"
#include "GameMode.h"
#include "GameState.h"
#include "InputHandler.h"
#include "KeyBindings.h"
#include "Menu.h"
#include "Render.h"
#include "SaveManager.h"

// Чем закончилась сессия
enum class SessionEnd {
    BackToMenu,
    LoadRequested, // игрок загрузил сохранение, его надо запустить
};

// Связывает игру, ввод и визуализацию
// берет команду из системы ввода и передает её в игру,
// просит визуализацию показать результат
// Сохранение и загрузка здесь
template <typename LevelGenerator, typename Style>
class GameController {
public:
    GameController(Game<LevelGenerator>& game, GameMode mode, InputHandler& input,
                   Renderer<Style>& renderer, const KeyBindings& bindings)
        : game_(game), mode_(mode), input_(input), renderer_(renderer),
          bindings_(bindings), logger_(std::cout) {
        // логгер печатает события мира, игра просто подписывает его на каждый уровень
        game_.addObserver(&logger_);
    }

    SessionEnd run() {
        renderer_.renderLegend();
        renderer_.renderMessage("Controls: " + bindings_.getHelp());
        renderer_.renderDifficulty(game_.getDifficulty());
        while (!input_.isClosed()) {
            try {
                if (game_.hasChoice()) {
                    game_.applyChoice(askChoice(renderer_, input_, game_.getChoiceTitle(),
                                                game_.getChoiceOptions()));
                    continue;
                }
                GameState state = game_.getState();
                if (state == GameState::LevelCompleted) {
                    renderer_.renderMessage("Moving to the next level...");
                    game_.nextLevel();
                    continue;
                }
                if (state == GameState::Won || state == GameState::Lost) {
                    renderer_.render(game_.getWorld());
                    renderer_.renderPrompt("Press Enter to return to the menu...");
                    input_.readText();
                    return SessionEnd::BackToMenu;
                }

                showGame();
                renderer_.renderPrompt("Command: ");
                Command command = input_.readCommand();
                switch (command.type) {
                    case CommandType::Menu:
                        return SessionEnd::BackToMenu;
                    case CommandType::Load:
                        if (loadGame()) {
                            return SessionEnd::LoadRequested;
                        }
                        break;
                    case CommandType::Save:
                        saveGame();
                        break;
                    case CommandType::SwitchView:
                        renderer_.nextViewMode();
                        break;
                    case CommandType::Unknown:
                        renderer_.renderMessage("Unknown command.");
                        break;
                    case CommandType::UseAbility:
                        useAbility(command);
                        break;
                    default:
                        renderer_.renderActionResult(game_.executeCommand(command));
                        break;
                }
            } catch (const std::exception& error) {

                renderer_.renderMessage(std::string("Error: ") + error.what());
                return SessionEnd::BackToMenu;
            }
        }
        return SessionEnd::BackToMenu;
    }

    // забрать загруженное сохранение (после SessionEnd::LoadRequested)
    void takeLoadedData(GameInfo& info, std::unique_ptr<World>& world) {
        info = loadedInfo_;
        world = std::move(loadedWorld_);
    }

private:
    void showGame() const {
        const World& world = game_.getWorld();
        renderer_.render(world);
        renderer_.renderLevelInfo(game_.getLevel(), game_.getLevelCount(), game_.getTurn());
        renderer_.renderStatus(world);
        renderer_.renderAbilities(world);
    }

    void useAbility(Command& command) {
        if (game_.abilityNeedsTarget(command.abilityIndex)) {
            renderer_.renderPrompt("Target (x y): ");
            if (!input_.readTarget(command.target)) {
                renderer_.renderMessage("Wrong target format, expected: x y");
                return;
            }
        }
        renderer_.renderActionResult(game_.executeCommand(command));
    }

    std::string askFileName() {
        renderer_.renderPrompt("File name (Enter = " + std::string(DefaultSaveFile) + "): ");
        std::string fileName = input_.readText();
        return fileName.empty() ? DefaultSaveFile : fileName;
    }

    void saveGame() {
        std::string fileName = askFileName();
        GameInfo info;
        info.mode = mode_;
        info.difficulty = game_.getDifficulty();
        info.level = game_.getLevel();
        info.turn = game_.getTurn();
        info.abilityUsed = game_.isAbilityUsedThisTurn();
        std::string error;
        if (saveManager_.save(fileName, info, game_.getWorld(), error)) {
            renderer_.renderMessage("Game saved to " + fileName + ".");
        } else {
            renderer_.renderMessage("Save failed: " + error);
        }
    }

    // true - сохранение прочитано; false - ошибка, текущая игра продолжается как была
    bool loadGame() {
        std::string fileName = askFileName();
        std::string error;
        if (!saveManager_.load(fileName, loadedInfo_, loadedWorld_, error)) {
            renderer_.renderMessage("Load failed: " + error + ". The game continues.");
            return false;
        }
        return true;
    }

    static constexpr const char* DefaultSaveFile = "save.txt";

    Game<LevelGenerator>& game_;
    GameMode mode_;
    InputHandler& input_;
    Renderer<Style>& renderer_;
    const KeyBindings& bindings_;
    ConsoleLogger logger_;
    SaveManager saveManager_;
    GameInfo loadedInfo_;
    std::unique_ptr<World> loadedWorld_;
};
#endif //OOP_LAB_GAMECONTROLLER_H
