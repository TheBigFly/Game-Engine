/*
** EPITECH PROJECT, 2025
** Bomberman
** File description:
** SettingsScene - Implementation
*/

#include "SettingsScene.hpp"
#include "Ecs/Components/Comp_Button.hpp"
#include "Ecs/Components/Comp_Text.hpp"
#include "EntityFactory.hpp"
#include "MainMenuScene.hpp"

#include <iostream>

namespace bomberman {
namespace scene {

namespace Key = graphical_rtype::Key;

namespace {
constexpr int BTN_MOVE_UP = 1;
constexpr int BTN_MOVE_DOWN = 2;
constexpr int BTN_MOVE_LEFT = 3;
constexpr int BTN_MOVE_RIGHT = 4;
constexpr int BTN_ACTION = 5;
constexpr int BTN_SPECIAL_ACTION = 6;
constexpr int BTN_COLORBLIND = 7;
constexpr int BTN_RESET = 8;
constexpr int BTN_SAVE = 9;
} // namespace

SettingsScene::SettingsScene(graphical_rtype::IGraphicalLIbrary &graphical, LobbyClient &lobby,
                             InputManager &inputManager, network::INetworkFactory &factory,
                             const std::string &host)
    : _graphical(graphical), _lobby(lobby), _inputManager(inputManager), _factory(factory),
      _host(host) {
    _inputManager.trackKey(Key::Escape);

    // Track all possible keys for remapping
    for (int key = 'A'; key <= 'Z'; ++key) {
        _inputManager.trackKey(key);
    }
    _inputManager.trackKey(Key::Up);
    _inputManager.trackKey(Key::Down);
    _inputManager.trackKey(Key::Left);
    _inputManager.trackKey(Key::Right);
    _inputManager.trackKey(Key::Space);
    _inputManager.trackKey(Key::Enter);
    _inputManager.trackKey(Key::LShift);
    _inputManager.trackKey(Key::RShift);
}

void SettingsScene::onEnter(Registry &registry) {
    std::cout << "Entering Bomberman Settings Scene" << std::endl;

    using namespace ecs::component;

    auto &settings = GameSettings::getInstance();

    std::string bgPath = "Bomberman/Client/Assets/sprites/background.png";

    ecs::EntityFactory::createBackground(registry, bgPath, 0, 0, 800, 600, -50.0f, -800.0f, 1600.0f,
                                         SceneType::Settings);
    ecs::EntityFactory::createBackground(registry, bgPath, 800, 0, 800, 600, -50.0f, -800.0f,
                                         1600.0f, SceneType::Settings);

    float winW = WINDOW_WIDTH;
    auto centerX = [winW](const std::string &text, float scale) {
        float textWidth = text.length() * 24 * scale * 0.5f;
        return (winW - textWidth) / 2.0f;
    };

    _titleEntity = ecs::EntityFactory::createText(registry, "SETTINGS", centerX("SETTINGS", 1.8f),
                                                  20, 1.8f, SceneType::Settings);

    // Key mapping section
    float labelX = 80.0f;
    float buttonX = 380.0f;
    float buttonWidth = 180.0f;
    float startY = 70.0f;
    float spacing = 42.0f;

    ecs::EntityFactory::createText(registry, "KEY MAPPING", labelX, startY, 0.9f,
                                   SceneType::Settings);
    startY += spacing;

    // Move Up
    ecs::EntityFactory::createText(registry, "Move Up:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string upKey = settings.getKeyName(settings.getKey(GameAction::MOVE_UP));
    _moveUpButtonEntity = ecs::EntityFactory::createButton(
        registry, upKey, buttonX, startY, BTN_MOVE_UP, buttonWidth, 32, SceneType::Settings);
    startY += spacing;

    // Move Down
    ecs::EntityFactory::createText(registry, "Move Down:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string downKey = settings.getKeyName(settings.getKey(GameAction::MOVE_DOWN));
    _moveDownButtonEntity = ecs::EntityFactory::createButton(
        registry, downKey, buttonX, startY, BTN_MOVE_DOWN, buttonWidth, 32, SceneType::Settings);
    startY += spacing;

    // Move Left
    ecs::EntityFactory::createText(registry, "Move Left:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string leftKey = settings.getKeyName(settings.getKey(GameAction::MOVE_LEFT));
    _moveLeftButtonEntity = ecs::EntityFactory::createButton(
        registry, leftKey, buttonX, startY, BTN_MOVE_LEFT, buttonWidth, 32, SceneType::Settings);
    startY += spacing;

    // Move Right
    ecs::EntityFactory::createText(registry, "Move Right:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string rightKey = settings.getKeyName(settings.getKey(GameAction::MOVE_RIGHT));
    _moveRightButtonEntity = ecs::EntityFactory::createButton(
        registry, rightKey, buttonX, startY, BTN_MOVE_RIGHT, buttonWidth, 32, SceneType::Settings);
    startY += spacing;

    // Action (Place Bomb)
    ecs::EntityFactory::createText(registry, "Place Bomb:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string actionKey = settings.getKeyName(settings.getKey(GameAction::ACTION_PRIMARY));
    _actionButtonEntity = ecs::EntityFactory::createButton(
        registry, actionKey, buttonX, startY, BTN_ACTION, buttonWidth, 32, SceneType::Settings);
    startY += spacing;

    // Special Action (Shift)
    ecs::EntityFactory::createText(registry, "Special:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string specialKey = settings.getKeyName(settings.getKey(GameAction::ACTION_SECONDARY));
    _specialActionButtonEntity =
        ecs::EntityFactory::createButton(registry, specialKey, buttonX, startY, BTN_SPECIAL_ACTION,
                                         buttonWidth, 32, SceneType::Settings);
    startY += spacing;

    startY += 15;

    // Accessibility section
    ecs::EntityFactory::createText(registry, "ACCESSIBILITY", labelX, startY, 0.9f,
                                   SceneType::Settings);
    startY += spacing;

    ecs::EntityFactory::createText(registry, "Colorblind:", labelX, startY + 8, 0.8f,
                                   SceneType::Settings);
    std::string colorblindName = settings.getColorblindModeName();
    _colorblindButtonEntity =
        ecs::EntityFactory::createButton(registry, colorblindName, buttonX, startY, BTN_COLORBLIND,
                                         buttonWidth, 32, SceneType::Settings);

    // Reset and Save buttons
    float bottomButtonY = 480.0f;
    _resetButtonEntity = ecs::EntityFactory::createButton(registry, "Reset", 150, bottomButtonY,
                                                          BTN_RESET, 140, 38, SceneType::Settings);
    _saveButtonEntity = ecs::EntityFactory::createButton(
        registry, "Save & Back", 450, bottomButtonY, BTN_SAVE, 160, 38, SceneType::Settings);

    _backInstructionEntity = ecs::EntityFactory::createText(registry, "Press ESC to cancel",
                                                            centerX("Press ESC to cancel", 0.7f),
                                                            530, 0.7f, SceneType::Settings);
}

void SettingsScene::onExit(Registry &registry) {
    std::cout << "Exiting Bomberman Settings Scene" << std::endl;
}

void SettingsScene::tick_run(Registry &registry) {
    if (_isCapturingKey) {
        handleKeyCapture(registry);
        return;
    }

    if (_inputManager.isKeyJustPressed(Key::Escape)) {
        // Cancel without saving
        GameSettings::getInstance().load(); // Reload from file
        _sceneManager->switchScene(
            std::make_unique<MainMenuScene>(_graphical, _lobby, _inputManager, _factory, _host));
        return;
    }

    handleButtonClicks(registry);
}

void SettingsScene::handleButtonClicks(Registry &registry) {
    auto &buttons = registry.get_components<ecs::component::Button>();
    auto &settings = GameSettings::getInstance();

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!buttons[i] || !buttons[i]->wasClicked)
            continue;

        buttons[i]->wasClicked = false;
        int buttonId = buttons[i]->buttonId;

        switch (buttonId) {
            case BTN_MOVE_UP:
                _isCapturingKey = true;
                _capturingAction = GameAction::MOVE_UP;
                _capturingButtonEntity = _moveUpButtonEntity;
                showPressAKey(registry);
                std::cout << "[Settings] Waiting for new Move Up key..." << std::endl;
                break;

            case BTN_MOVE_DOWN:
                _isCapturingKey = true;
                _capturingAction = GameAction::MOVE_DOWN;
                _capturingButtonEntity = _moveDownButtonEntity;
                showPressAKey(registry);
                std::cout << "[Settings] Waiting for new Move Down key..." << std::endl;
                break;

            case BTN_MOVE_LEFT:
                _isCapturingKey = true;
                _capturingAction = GameAction::MOVE_LEFT;
                _capturingButtonEntity = _moveLeftButtonEntity;
                showPressAKey(registry);
                std::cout << "[Settings] Waiting for new Move Left key..." << std::endl;
                break;

            case BTN_MOVE_RIGHT:
                _isCapturingKey = true;
                _capturingAction = GameAction::MOVE_RIGHT;
                _capturingButtonEntity = _moveRightButtonEntity;
                showPressAKey(registry);
                std::cout << "[Settings] Waiting for new Move Right key..." << std::endl;
                break;

            case BTN_ACTION:
                _isCapturingKey = true;
                _capturingAction = GameAction::ACTION_PRIMARY;
                _capturingButtonEntity = _actionButtonEntity;
                showPressAKey(registry);
                std::cout << "[Settings] Waiting for new Action key..." << std::endl;
                break;

            case BTN_SPECIAL_ACTION:
                _isCapturingKey = true;
                _capturingAction = GameAction::ACTION_SECONDARY;
                _capturingButtonEntity = _specialActionButtonEntity;
                showPressAKey(registry);
                std::cout << "[Settings] Waiting for new Special Action key..." << std::endl;
                break;

            case BTN_COLORBLIND: {
                // Cycle through colorblind modes
                auto currentMode = settings.getColorblindMode();
                int nextMode = (static_cast<int>(currentMode) + 1) % 4;
                settings.setColorblindMode(static_cast<ColorblindMode>(nextMode));
                updateColorblindDisplay(registry);
                std::cout << "[Settings] Colorblind mode: " << settings.getColorblindModeName()
                          << std::endl;
                break;
            }

            case BTN_RESET:
                settings.resetToDefaults();
                updateKeyDisplays(registry);
                updateColorblindDisplay(registry);
                std::cout << "[Settings] Reset to defaults" << std::endl;
                break;

            case BTN_SAVE:
                settings.save();
                _sceneManager->switchScene(std::make_unique<MainMenuScene>(
                    _graphical, _lobby, _inputManager, _factory, _host));
                return;

            default:
                break;
        }
    }
}

void SettingsScene::handleKeyCapture(Registry &registry) {
    int capturedKey = captureAnyKey();

    if (capturedKey == Key::Escape) {
        // Cancel capture
        _isCapturingKey = false;
        updateKeyDisplays(registry);
        std::cout << "[Settings] Key capture cancelled" << std::endl;
        return;
    }

    if (capturedKey != -1) {
        auto &settings = GameSettings::getInstance();
        settings.setKey(_capturingAction, capturedKey);
        _isCapturingKey = false;
        updateKeyDisplays(registry);
        std::cout << "[Settings] Key set to: " << settings.getKeyName(capturedKey) << std::endl;
    }
    // If no key captured yet, "Press a key..." is already displayed from showPressAKey()
}

void SettingsScene::showPressAKey(Registry &registry) {
    auto &texts = registry.get_components<ecs::component::Text>();
    if (_capturingButtonEntity < texts.size() && texts[_capturingButtonEntity].has_value()) {
        texts[_capturingButtonEntity]->content = "Press a key...";
    }
}

int SettingsScene::captureAnyKey() {
    // Check all trackable keys
    std::vector<int> keysToCheck = {Key::Up,    Key::Down,   Key::Left,   Key::Right, Key::Space,
                                    Key::Enter, Key::Escape, Key::LShift, Key::RShift};

    // Add A-Z
    for (int key = 'A'; key <= 'Z'; ++key) {
        keysToCheck.push_back(key);
    }

    for (int key : keysToCheck) {
        if (_inputManager.isKeyJustPressed(key)) {
            return key;
        }
    }
    return -1;
}

void SettingsScene::updateKeyDisplays(Registry &registry) {
    auto &settings = GameSettings::getInstance();
    auto &texts = registry.get_components<ecs::component::Text>();

    auto updateButton = [&](size_t entity, GameAction action) {
        if (entity < texts.size() && texts[entity].has_value()) {
            texts[entity]->content = settings.getKeyName(settings.getKey(action));
        }
    };

    updateButton(_moveUpButtonEntity, GameAction::MOVE_UP);
    updateButton(_moveDownButtonEntity, GameAction::MOVE_DOWN);
    updateButton(_moveLeftButtonEntity, GameAction::MOVE_LEFT);
    updateButton(_moveRightButtonEntity, GameAction::MOVE_RIGHT);
    updateButton(_actionButtonEntity, GameAction::ACTION_PRIMARY);
    updateButton(_specialActionButtonEntity, GameAction::ACTION_SECONDARY);
}

void SettingsScene::updateColorblindDisplay(Registry &registry) {
    auto &settings = GameSettings::getInstance();
    auto &texts = registry.get_components<ecs::component::Text>();

    if (_colorblindButtonEntity < texts.size() && texts[_colorblindButtonEntity].has_value()) {
        texts[_colorblindButtonEntity]->content = settings.getColorblindModeName();
    }
}

} // namespace scene
} // namespace bomberman
