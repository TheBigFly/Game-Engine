#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include "Ecs/Registry/Registry.hpp"
#include "Ecs/includes/Components.hpp"
#include "Ecs/includes/System.hpp"

namespace ecs {
    namespace system {

        class ConcreteRender : public ISystem {
        private:
            sf::RenderWindow &_window;
        public:
            ConcreteRender(sf::RenderWindow &win) : _window(win) {}

            void tick_run(Registry &registry) override {
                auto &drawables = registry.get_components<component::Drawable>();
                auto &positions = registry.get_components<component::Position>();

                _window.clear(sf::Color::Black);

                for (size_t i = 0; i < drawables.size() && i < positions.size(); ++i) {
                    auto &draw = drawables[i];
                    auto &pos = positions[i];

                    if (draw && pos) {
                        sf::RectangleShape rect({50.f, 50.f});
                        rect.setPosition(sf::Vector2f(pos->x, pos->y));
                        rect.setFillColor(sf::Color::Cyan);
                        
                        _window.draw(rect);
                    }
                }
                _window.display();
            }
        };
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "ECS Test");
    window.setFramerateLimit(60);

    Registry registry;

    registry.register_component<ecs::component::Position>();
    registry.register_component<ecs::component::Velocity>();
    registry.register_component<ecs::component::Controllable>();
    registry.register_component<ecs::component::Drawable>();

    registry.get_system_manager().add_system(std::make_shared<ecs::system::Input>());
    registry.get_system_manager().add_system(std::make_shared<ecs::system::Movement>());

    registry.get_system_manager().add_system(std::make_shared<ecs::system::ConcreteRender>(window));

    size_t player = registry.spawn_entity();

    registry.add_component(player, ecs::component::Position(100.f, 100.f));
    registry.add_component(player, ecs::component::Velocity(0.f, 0.f));
    registry.add_component(player, ecs::component::Controllable(false, false, false, false, false));
    registry.add_component(player, ecs::component::Drawable("player.png"));

    std::cout << "Player created with ID: " << player << std::endl;

    while (window.isOpen()) {

        while (const auto event = window.pollEvent()) {
             if (event->is<sf::Event::Closed>()) {
                window.close();
             }
        }

        SparseArray<ecs::component::Controllable> &controllables = registry.get_components<ecs::component::Controllable>();

        if (player < controllables.size() && controllables[player]) {
            auto &ctrl = controllables[player].value();
            
            ctrl.moveUp    = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)    || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z);
            ctrl.moveDown  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)  || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
            ctrl.moveLeft  = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)  || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q);
            ctrl.moveRight = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
        }

        registry.get_system_manager().run(registry);
    }

    return 0;
}