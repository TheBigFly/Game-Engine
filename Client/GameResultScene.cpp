/*
** EPITECH PROJECT, 2025
** RType
** File description:
** GameResultScene - Implementation
*/

#include "GameResultScene.hpp"
#include "EntityFactory.hpp"
#include "MainMenuScene.hpp"

#include "../Ecs/Components/Comp_Button.hpp"
#include "../Ecs/Components/Comp_SceneEntity.hpp"

#include <iostream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int BTN_BACK_TO_MENU = 1;
} // namespace

GameResultScene::GameResultScene(graphical_rtype::GraphicalLibrary &graphical, LobbyClient &lobby,
                                 InputManager &inputManager, network::INetworkFactory &factory,
                                 const std::string &host, GameResultType resultType,
                                 int32_t finalScore)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _resultType(resultType), _finalScore(finalScore) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey(Key::Enter);
}

void GameResultScene::onEnter(Registry &registry) {
    std::cout << "Entering Game Result Scene" << std::endl;

    using namespace ecs::component;

    EntityFactory::createBackground(registry, "Client/Assets/sprites/background.png", 0, 0, 800,
                                    600, -50.0f, -800.0f, 1600.0f, SceneType::GameResult);
    EntityFactory::createBackground(registry, "Client/Assets/sprites/background.png", 800, 0, 800,
                                    600, -50.0f, -800.0f, 1600.0f, SceneType::GameResult);

    auto winSize = _graphical.getWindowSize();
    int winW = WINDOW_WIDTH;
    auto centerX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.6f;
        return (winW - textWidth) / 2.0f;
    };
    int buttonWidth = 300;
    float buttonCenterX = (WINDOW_WIDTH - buttonWidth) / 2.0f + 70.0f;

    std::string title;
    std::string message;

    switch (_resultType) {
        case GameResultType::Victory:
            title = "VICTORY!";
            message = "Congratulations! You defeated the boss!";
            break;
        case GameResultType::Defeat:
            title = "DEFEAT";
            message = "Game Over. Better luck next time!";
            break;
        case GameResultType::Disconnected:
            title = "DISCONNECTED";
            message = "Connection to server lost.";
            break;
    }

    _titleEntity = EntityFactory::createText(registry, title, centerX(title, 2.5f), 150, 2.5f,
                                             SceneType::GameResult);

    std::string scoreText = "Final Score: " + std::to_string(_finalScore);
    _scoreEntity = EntityFactory::createText(registry, scoreText, centerX(scoreText, 1.5f) + 40.0f,
                                             250, 1.5f, SceneType::GameResult);

    _messageEntity = EntityFactory::createText(registry, message, centerX(message, 1.0f) + 60.0f,
                                               320, 1.0f, SceneType::GameResult);

    _backButtonEntity =
        EntityFactory::createButton(registry, "Back to Menu", buttonCenterX, 420, BTN_BACK_TO_MENU,
                                    buttonWidth, 26, SceneType::GameResult);
    EntityFactory::createButtonSprite(registry, 
        "Client/Assets/sprites/Menu_buttons.png", 
        (winW - buttonWidth) / 2, 410, 61, 26, 61, 26, 448, 269, 5, buttonWidth / WINDOW_WIDTH,
        SceneType::GameResult);
}

void GameResultScene::onExit(Registry &registry) {
    std::cout << "Exiting Game Result Scene" << std::endl;
}

void GameResultScene::tick_run(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape) || _inputManager.isKeyJustPressed(Key::Enter)) {
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    handleButtonClicks(registry);
}

void GameResultScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<component::Button>();

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i] || !buttons[i]->wasClicked)
            continue;

        buttons[i]->wasClicked = false;

        switch (buttons[i]->buttonId) {
            case BTN_BACK_TO_MENU:
                std::cout << "Back to Menu clicked!" << std::endl;
                _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;

            default:
                break;
        }
    }
}
} // namespace scene
} // namespace ecs
