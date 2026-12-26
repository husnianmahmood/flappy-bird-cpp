#include <SFML/Graphics.hpp>
#include <iostream>

#include "Game.h"

int main() {
    try {
        Game game;
        game.run();
    } catch (const sf::Exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}