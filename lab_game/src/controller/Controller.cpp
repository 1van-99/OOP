#include "Controller.h"
#include <SFML/Window/Keyboard.hpp>
#include "SFML/Window/Mouse.hpp"

void Controller::handleInput(Game &game) {
    Player *player = game.getPlayerForInput();
    if (player == nullptr) return;

    if (!player->isAlive()) {
        player->setMovementVector(0.0f, 0.0f);
        return;
    }

    float dx = 0.0f;
    float dy = 0.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        dy -= 1;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        dy += 1;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        dx -= 1;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        dx += 1;
    }
    player->setMovementVector(dx, dy);

    bool meleeTriggered = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) || sf::Mouse::isButtonPressed(
                              sf::Mouse::Button::Left);
    if (meleeTriggered) {
        game.playerMeleeAttack();
    }

    bool shootTriggered = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F) || sf::Mouse::isButtonPressed(
                              sf::Mouse::Button::Right);
    if (shootTriggered) {
        game.playerShootAttack();
    }

    bool repairPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1);
    if (repairPressed && !_prevRepairPressed) {
        game.repairBase();
    }
    _prevRepairPressed = repairPressed;

    bool buildPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2);
    if (buildPressed && !_prevBuildPressed) {
        game.buildTurret();
    }
    _prevBuildPressed = buildPressed;
}
