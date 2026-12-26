#include "Ground.h"
#include "Config.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
using namespace std;

Ground::Ground(float x, float y, float width,
               float height, float scroll_speed)
    : GameObject(x, y, width, height),
      scroll_speed(scroll_speed)
{
}

vector<Rect> Ground::get_bounds() const {
    return {Rect{0.0f, y, screen_width, height}};
}

void Ground::update(float delta_time){
    x -= scroll_speed * delta_time;

    if (x <= -width) {
        x += width;
    }
}

void Ground::draw(sf::RenderWindow& window) {
    for (const Rect& r : get_bounds()) {
        sf::RectangleShape shape({r.width, r.height});
        shape.setPosition({r.x, r.y});
        shape.setFillColor(sf::Color(220, 190, 110));
        window.draw(shape);

        // moving stripes show scrolling
        for (float sx = std::fmod(x, 40.f) - 40.f; sx < r.width; sx += 40.f) {
            sf::RectangleShape stripe({20.f, 12.f});
            stripe.setPosition({sx, r.y});
            stripe.setFillColor(sf::Color(100, 170, 60));
            window.draw(stripe);
        }
    }
}