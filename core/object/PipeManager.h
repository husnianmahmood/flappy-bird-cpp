#pragma once


#include "Collidable.h"
#include "Pipe.h"

#include <vector>
#include <memory>
#include <random>


class PipeManager {
    private:
        std::mt19937 rng;
        std::vector<std::unique_ptr<Pipe>> pipes;
        float speed;
        float gap_height;
        float ground_y;
        float spacing;
        
        void spawn_pipe();
        void remove_off_screen();

    public:

        void draw(sf::RenderWindow& window);
        int update_passed(float bird_x);
        PipeManager(float speed, float gap_height, float ground_y, float spacing);

        void update(float delta_time);
        bool collides_with(const Collidable& other) const;
        int get_pipe_total() const;


};