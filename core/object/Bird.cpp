#include "Bird.h"
#include <SFML/Graphics.hpp>
#include<iostream>
using namespace std;


Bird::Bird(float x, float y, float width, float height)
    : GameObject(x,y,width,height), velocity(0.0f), jump_strength(420.0f), gravity(1000.0f){}





vector<Rect> Bird::get_bounds() const {
    return {Rect{x, y, width, height}};
}

void Bird::jump() {
    velocity = -jump_strength;   // = lagana hai, -= nahi
}

void Bird::update(float delta_time) {
    velocity += gravity * delta_time;
    if (velocity > 550.f) velocity = 550.f;  // girne ki max speed
    y += velocity * delta_time;
}

void Bird::draw(sf::RenderWindow& window) {
    for (const Rect& r : get_bounds()) {
        sf::RectangleShape shape({r.width, r.height});
        shape.setPosition({r.x, r.y});
        shape.setFillColor(sf::Color::Yellow);
        window.draw(shape);
    }
}