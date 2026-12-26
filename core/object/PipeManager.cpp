#include "Config.h"
#include "PipeManager.h"
#include "Collision.h"



bool PipeManager::collides_with(const Collidable& other) const
{
    for (const auto& pipe : pipes)
    {
        if (check_collision(other, *pipe))
        {
            return true;
        }
    }

    return false;
}

PipeManager::PipeManager(float speed, float gap_height, float ground_y, float spacing)
    : speed(speed), gap_height(gap_height), ground_y(ground_y), spacing(spacing), rng(std::random_device{}()) {
}

void PipeManager::spawn_pipe() {

    float min_gap_y = 50;
    float max_gap_y = ground_y - gap_height - 50;

    std::uniform_real_distribution<float> distribution(min_gap_y, max_gap_y);

    float gap_y = distribution(rng);
    
    pipes.push_back(std::make_unique<Pipe>(
        screen_width,
        gap_y,          
        gap_height,
        speed,
        ground_y
    ));
}

void PipeManager::update(float delta_time){

    for (auto& pipe : pipes) {
        pipe->update(delta_time);
        
    }

    remove_off_screen();

    if (pipes.empty() || pipes.back()->get_x() < screen_width - spacing){
        spawn_pipe();
    }
}

int PipeManager::get_pipe_total() const
{
    return static_cast<int>(pipes.size());
}



void PipeManager::remove_off_screen()
{
    if (!pipes.empty() &&
        pipes.front()->get_x() + pipes.front()->get_width() < 0)
    {
        pipes.erase(pipes.begin());
    }
}

int PipeManager::update_passed(float bird_x) {
    int count = 0;
    for (auto& pipe : pipes) {
        if (!pipe->is_passed() && pipe->get_x() + pipe->get_width() < bird_x) {
            pipe->mark_passed();
            ++count;
        }
    }
    return count;
}


void PipeManager::draw(sf::RenderWindow& window) {
    for (const auto& pipe : pipes) {
        pipe->draw(window);
    }
}