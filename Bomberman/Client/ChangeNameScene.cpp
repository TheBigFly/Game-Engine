/*
** EPITECH PROJECT, 2025
** RType
** File description:
** ChangeNameScene - Implementation
*/

#include "ChangeNameScene.hpp"
#include "EntityFactory.hpp"
#include "MainMenuScene.hpp"

#include "../../Lib/Ecs/Components/Comp_SceneEntity.hpp"
#include "../../Lib/Ecs/Components/Comp_Text.hpp"
#include "../../Lib/Graphical/GraphicalLibrary.hpp"

#include <iostream>

namespace ecs {
namespace scene {

namespace Key = graphical_rtype::Key;

ChangeNameScene::ChangeNameScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                                 InputManager &inputManager, network::INetworkFactory &factory,
                                 const std::string &host, const std::string &currentName)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host), _textInput(currentName), _playerName(currentName) {
    _inputManager.trackKey(Key::Escape);
    _inputManager.trackKey(Key::Enter);
    _inputManager.trackKey(Key::Space);
    _inputManager.trackKey(Key::Backspace);

    for (int key = 'A'; key <= 'Z'; ++key) {
        _inputManager.trackKey(key);
    }
}

void ChangeNameScene::onEnter(Registry &registry) {
    std::cout << "Entering Change Name Scene" << std::endl;

    using namespace ecs::component;

    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 0, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::ChangeName);
    EntityFactory::createBackground(registry, "R-type/Client/Assets/sprites/background.png", 800, 0,
                                    800, 600, -50.0f, -800.0f, 1600.0f, SceneType::ChangeName);

    auto winSize = _graphical.getWindowSize();
    int winW = WINDOW_WIDTH;
    auto centerX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.6f;
        return (winW - textWidth) / 2.0f;
    };

    _titleEntity = EntityFactory::createText(registry, "CHANGE NAME", centerX("CHANGE NAME", 2.3f),
                                             100, 2.0f, SceneType::ChangeName);

    _promptEntity = EntityFactory::createText(
        registry, "Enter your new name:", centerX("Enter your new name:", 1.0f), 250, 1.0f,
        SceneType::ChangeName);

    float inputLeftX = winW * 0.35f;
    _inputEntity = EntityFactory::createText(registry, "> " + _textInput, inputLeftX, 300, 1.2f,
                                             SceneType::ChangeName);

    _instructionEntity = EntityFactory::createText(registry, "Press ENTER to confirm",
                                                   centerX("Press ENTER to confirm", 0.8f), 400,
                                                   0.8f, SceneType::ChangeName);

    _backInstructionEntity = EntityFactory::createText(registry, "Press ESC to cancel",
                                                       centerX("Press ESC to cancel", 0.8f), 450,
                                                       0.8f, SceneType::ChangeName);
}

void ChangeNameScene::onExit(Registry &registry) {
    std::cout << "Exiting Change Name Scene" << std::endl;
}

void ChangeNameScene::tick_run(Registry &registry) {
    _frameCount++;

    handleTextInput(registry);
    updateInputDisplay(registry);
}

void ChangeNameScene::handleTextInput(Registry &registry) {
    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        std::cout << "Name change cancelled" << std::endl;
        _sceneManager->switchScene(
            std::make_unique<bomberman::scene::MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    for (char c = 'A'; c <= 'Z'; ++c) {
        if (_inputManager.isKeyJustPressed(c)) {
            if (_textInput.length() < 31) {
                // Add lowercase by default, uppercase if Shift is held
                bool shiftHeld = _graphical.isBeingPressed(Key::LShift) ||
                                 _graphical.isBeingPressed(Key::RShift);
                _textInput += shiftHeld ? c : (c + 32);
            }
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Space)) {
        if (_textInput.length() < 31) {
            _textInput += ' ';
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Backspace)) {
        if (!_textInput.empty()) {
            _textInput.pop_back();
        }
    }

    if (_inputManager.isKeyJustPressed(Key::Enter)) {
        if (!_textInput.empty()) {
            std::cout << "Name changed to: " << _textInput << std::endl;
            _playerName = _textInput;
            _lobby.setPlayerName(_playerName);
            _sceneManager->switchScene(std::make_unique<bomberman::scene::MainMenuScene>(
                _graphical, _lobby, _inputManager, _factory, _host));
        }
    }
}

void ChangeNameScene::updateInputDisplay(Registry &registry) {
    auto &textComponents = registry.get_components<component::Text>();

    if (_inputEntity < textComponents.size() && textComponents[_inputEntity].has_value()) {
        std::string displayText = "> " + _textInput;

        if ((_frameCount / 30) % 2 == 0) {
            displayText += "_";
        }

        textComponents[_inputEntity]->content = displayText;
    }
}

} // namespace scene
} // namespace ecs
