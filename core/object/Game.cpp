#include "Game.h"
#include "Collision.h"

#include <algorithm>
#include <iostream>
#include <optional>
#include <string>

Game::Game()
    : window(sf::VideoMode({800u, 600u}), "Flappy Bird"),
      font("C:/Windows/Fonts/arial.ttf"),
      score_text(font, "0", 40),
      message_text(font, "", 32),
      title_text(font, "FLAPPY BIRD", 56),
      start_text(font, "START", 32),
      author_text(font, "Developed by: Husnain Mahmood", 24),
      instructor_text(font, "Instructor: Sir Hafiz Ahmed Ali", 22),
      high_score("highscore.txt"),
      state(GameState::playing),
      start_buffer("start.wav"),
      end_buffer("end.wav"),
      start_sound(start_buffer),
      end_sound(end_buffer),
      music("music.wav")
{
    window.setFramerateLimit(60);

    try {
        high_score.load();
    } catch (const FileError& error) {
        std::cerr << error.what() << '\n';
    }

    restart();
    start_button.setSize({200.f, 60.f});
    start_button.setPosition({300.f, 270.f});
    start_button.setFillColor(sf::Color(240, 140, 40));
    title_text.setOutlineColor(sf::Color(60, 40, 30));
    title_text.setOutlineThickness(4.f);
    center_text(title_text, 130.f);
    center_text(author_text, 390.f);
    center_text(instructor_text, 430.f);
    center_text(start_text, 280.f);
    state = GameState::menu;
    music.setLooping(true);
    music.setVolume(15.f);
}

void Game::restart() {
    bird = std::make_unique<Bird>(150.f, 250.f, 34.f, 24.f);
    ground = std::make_unique<Ground>(0.f, 550.f, 800.f, 50.f, 200.f);
    pipes = std::make_unique<PipeManager>(200.f, 160.f, 550.f, 300.f);
    score.reset();
    state = GameState::playing;
}

void Game::start_game() {
    state = GameState::playing;
    start_sound.play();
    music.play();
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        process_events();
        float delta_time = std::min(clock.restart().asSeconds(), 0.05f);
        if (state == GameState::playing)
            update(delta_time);
        render();
    }
}

void Game::process_events() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Enter && state == GameState::menu)
                start_game();
            else if (key->code == sf::Keyboard::Key::Space && state == GameState::playing)
                bird->jump();
            else if (key->code == sf::Keyboard::Key::R && state == GameState::game_over)
                { restart(); start_game(); }
        }

        if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            sf::Vector2f point = window.mapPixelToCoords(click->position);
            if (state == GameState::menu
                && click->button == sf::Mouse::Button::Left
                && start_button.getGlobalBounds().contains(point))
                start_game();
        }
    }
}

void Game::update(float delta_time) {
    bird->update(delta_time);
    ground->update(delta_time);
    pipes->update(delta_time);
    score.add_points(pipes->update_passed(150.f));

    if (pipes->collides_with(*bird)
        || check_collision(*bird, *ground)
        || bird->get_bounds()[0].y < 0.f)
        end_game();
}

void Game::end_game() {
    state = GameState::game_over;
    music.stop();
    end_sound.play();

    if (high_score.submit(score.get_score())) {
        try {
            high_score.save();
        } catch (const FileError& error) {
            std::cerr << error.what() << '\n';
        }
    }
}

void Game::center_text(sf::Text& text, float y) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, 0.f});
    text.setPosition({400.f, y});
}

void Game::render() {
    window.clear(sf::Color(112, 197, 206));
    pipes->draw(window);
    ground->draw(window);
    bird->draw(window);

    if (state == GameState::menu) {
        window.draw(title_text);
        window.draw(start_button);
        window.draw(start_text);
        window.draw(author_text);
        window.draw(instructor_text);
    } else {
        score_text.setString(std::to_string(score.get_score()));
        center_text(score_text, 20.f);
        window.draw(score_text);
    }

    if (state == GameState::game_over) {
        message_text.setString("GAME OVER\nHigh Score: "
            + std::to_string(high_score.get_high_score())
            + "\nPress R to restart");
        center_text(message_text, 200.f);
        window.draw(message_text);
    }

    window.display();
}

