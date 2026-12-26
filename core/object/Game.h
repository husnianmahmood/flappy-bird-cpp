#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

#include "Bird.h"
#include "Ground.h"
#include "PipeManager.h"
#include "ScoreManager.h"
#include "HighScore.h"

enum class GameState { menu, playing, game_over };

class Game {
private:
    sf::RenderWindow window;
    sf::Font font;              // text se pehle declare hona zaroori hai
    sf::Text score_text;
    sf::Text message_text;
    sf::Text title_text;
    sf::Text start_text;
    sf::Text author_text;
    sf::Text instructor_text;
    sf::RectangleShape start_button;

    std::unique_ptr<Bird> bird;
    std::unique_ptr<Ground> ground;
    std::unique_ptr<PipeManager> pipes;
    ScoreManager score;
    HighScore high_score;
    GameState state;

    void process_events();
    void update(float delta_time);
    void render();
    void restart();
    void end_game();
    void center_text(sf::Text& text, float y);

public:
    Game();
    void run();
};