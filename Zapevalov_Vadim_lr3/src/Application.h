//
// Created by MECHREVO on 12.12.2026.
//

#ifndef OOP_LAB_APPLICATION_H
#define OOP_LAB_APPLICATION_H
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "DifficultySettings.h"
#include "EndlessLevelGenerator.h"
#include "FileLevelGenerator.h"
#include "Game.h"
#include "GameController.h"
#include "GameMode.h"
#include "InputHandler.h"
#include "KeyBindings.h"
#include "Menu.h"
#include "RandomLevelGenerator.h"
#include "Render.h"
#include "SaveManager.h"

// главное меню
// выбор режима и сложности
// Style - стиль визуализации
template <typename Style>
class Application {
public:
    Application() : input_(std::cin, bindings_), renderer_(std::cout) {
        bindings_.loadFromFile(ControlsFile);
    }

    void run() {
        // оповещаем, если файлы настроек кривые
        if (!bindings_.getError().empty()) {
            renderer_.renderMessage("Warning: " + bindings_.getError() + ". Default controls are used.");
        }
        if (!renderer_.getStyle().getError().empty()) {
            renderer_.renderMessage("Warning: " + renderer_.getStyle().getError()
                                    + ". Default visualization is used.");
        }
        while (!input_.isClosed()) {
            std::size_t choice = askChoice(renderer_, input_, "\n=== Main menu ===",
                                           {"New game", "Load game", "Exit"});
            if (input_.isClosed() || choice == 2) {
                break;
            }
            if (choice == 0) {
                newGame();
            } else {
                loadFromMenu();
            }
        }
        renderer_.renderMessage("Bye!");
    }

private:
    void newGame() {
        std::size_t mode = askChoice(renderer_, input_, "Choose game mode:", {
            "Fixed levels (from files)",
            "Random levels (" + std::to_string(RandomLevelCount) + " levels)",
            "Endless mode",
        });
        std::size_t level = askChoice(renderer_, input_, "Choose difficulty:", {"Easy", "Normal", "Hard"});
        DifficultySettings difficulty(static_cast<Difficulty>(level));
        difficulty.rollModifiers();
        bool loadRequested = startByMode(static_cast<GameMode>(mode), difficulty, false);
        playLoadedGames(loadRequested);
    }

    void loadFromMenu() {
        renderer_.renderPrompt("File name (Enter = save.txt): ");
        std::string fileName = input_.readText();
        if (fileName.empty()) {
            fileName = "save.txt";
        }
        std::string error;
        if (!saveManager_.load(fileName, loadedInfo_, loadedWorld_, error)) {
            renderer_.renderMessage("Load failed: " + error);
            return;
        }
        playLoadedGames(true);
    }

    // пока игрок загружает сохранения запускаем их
    void playLoadedGames(bool loadRequested) {
        while (loadRequested) {
            loadRequested = startByMode(loadedInfo_.mode, loadedInfo_.difficulty, true);
        }
    }

    // здесь режим игры превращается в конкретный шаблон
    bool startByMode(GameMode mode, const DifficultySettings& difficulty, bool fromSave) {
        switch (mode) {
            case GameMode::Fixed:
                return play<FileLevelGenerator>(mode, difficulty, fromSave);
            case GameMode::Random:
                return play<RandomLevelGenerator<RandomLevelCount>>(mode, difficulty, fromSave);
            case GameMode::Endless:
                return play<EndlessLevelGenerator>(mode, difficulty, fromSave);
        }
        return false;
    }

    // true - игрок загрузил сохранение и его нужно запустить
    template <typename LevelGenerator>
    bool play(GameMode mode, const DifficultySettings& difficulty, bool fromSave) {
        Game<LevelGenerator> game(difficulty);
        GameController<LevelGenerator, Style> controller(game, mode, input_, renderer_, bindings_);
        try {
            if (fromSave) {
                game.restore(std::move(loadedWorld_), loadedInfo_.level, loadedInfo_.turn,
                             loadedInfo_.abilityUsed);
                renderer_.renderMessage("Game loaded.");
            } else {
                game.startNewGame();
            }
        } catch (const std::exception& error) {
            renderer_.renderMessage(std::string("Cannot start the game: ") + error.what());
            return false;
        }
        if (controller.run() == SessionEnd::LoadRequested) {
            controller.takeLoadedData(loadedInfo_, loadedWorld_);
            return true;
        }
        return false;
    }

    static constexpr const char* ControlsFile = "controls.txt";

    KeyBindings bindings_;
    InputHandler input_;
    Renderer<Style> renderer_;
    SaveManager saveManager_;
    GameInfo loadedInfo_;
    std::unique_ptr<World> loadedWorld_;
};


#endif //OOP_LAB_APPLICATION_H