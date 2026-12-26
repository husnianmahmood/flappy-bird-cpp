#ifndef PIPE_H
#define PIPE_H
#include <iostream>

#include "Collidable.h"
#include "GameObject.h"
    

class Pipe : public GameObject, public Collidable {
    private:
        float gap_height; // gap height between top and bottom pipes
        float speed; // speed at which the pipe moves to the left

        bool passed; // flag to check if the bird has passed the pipe

        static int pipe_count; // static variable to keep track of the number of pipes created

        float ground_y;
    
    public:

        Pipe(float x,float gap_y, float gap_height, float speed, float ground_y);

        Pipe(const Pipe&) = delete; // Delete copy constructor to prevent copying of Pipe objects

        // Inherit the Collidable interface
        std::vector<Rect> get_bounds() const override;

        ~Pipe();

        void update(float delta_time) override;

        void draw(sf::RenderWindow& window) override;

        bool is_passed() const;
        void mark_passed();


        static int get_pipe_count();
        

};

#endif