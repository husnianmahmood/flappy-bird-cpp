#pragma once

#include "Collidable.h"
#include "GameObject.h"

class Ground : public GameObject, public Collidable {
    private:
        float scroll_speed;
    public:
        Ground(float x, float y, float width, float height, float scroll_speed);

        std::vector<Rect> get_bounds() const override;
        
        void update(float delta_time) override;

        void draw(sf::RenderWindow& window) override;


};