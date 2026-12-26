#pragma once

#include "Collidable.h"
#include "GameObject.h"

class Bird : public GameObject, public Collidable {
    private:
        float velocity, jump_strength, gravity;
    public:
        Bird(float x, float y, float width, float height);
        
        std::vector<Rect> get_bounds() const override;

        // Bird jump function
        void jump();
        // Bird update position function
        void update(float delta_time) override;
        // Bird draw function
        void draw(sf::RenderWindow& window) override;
};