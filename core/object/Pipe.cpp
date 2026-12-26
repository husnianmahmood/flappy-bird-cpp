#include "Pipe.h"
#include<iostream>
#include <SFML/Graphics.hpp>
using namespace std;

int Pipe::pipe_count =0;

Pipe::Pipe(float x, float gap_y, float gap_height, float speed, float ground_y)
    : GameObject(x, gap_y, 50.0f, gap_height), gap_height(gap_height), speed(speed), passed(false), ground_y(ground_y) {
        pipe_count++; // Increment the pipe count when a new pipe is created
        cout<<"Pipe created. Total pipes: " << pipe_count << endl;
}

std::vector<Rect> Pipe::get_bounds() const {
    return {Rect{x, 0.0f, width, y}, Rect{x, y + gap_height, width, ground_y - (y + gap_height)}};
}

Pipe::~Pipe()
{
    pipe_count--; // Decrement the pipe count when a pipe is destroyed
    cout<<"Pipe destroyed. Total pipes: " << pipe_count << endl;
}

void Pipe::update(float delta_time){
    x -= speed * delta_time; // Move the pipe to the left based on speed and delta_time

}

void Pipe::draw(sf::RenderWindow& window) {
    for (const Rect& r : get_bounds()) {
        sf::RectangleShape shape({r.width, r.height});
        shape.setPosition({r.x, r.y});
        shape.setFillColor(sf::Color(80, 180, 60));
        window.draw(shape);
    }
}

bool Pipe::is_passed() const
{
    return passed;
}

// Mark pipe as passed
void Pipe::mark_passed()
{
    passed = true;
}

int Pipe::get_pipe_count(){
    return pipe_count;
    
}