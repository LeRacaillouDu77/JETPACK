/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** main_menu.cpp
*/

#include "../../include/game.hpp"

void Game::setup_menu()
{
    _im_ready = false;
    _menu_background_texture.loadFromFile("Assets/Sprite/menu_bg.png");
    _menu_background.setTexture(_menu_background_texture);
    _font.loadFromFile("Assets/Sprite/jetpack_font.ttf");
    _font2.loadFromFile("Assets/Sprite/goofy.ttf");

    _text.setFont(_font); // "Press Space to start the game" or "wait for more players..."
    _text.setCharacterSize(40);
    _text.setPosition(1280 / 2 - 200, 720 - 120);

    _text2.setFont(_font); // "Number of players"
    _text2.setString(" Players ");
    _text2.setCharacterSize(30);
    _text2.setFillColor(sf::Color::Black);
    _text2.setPosition(574, 510);

    _text3.setFont(_font); // int : Number of players
    _text3.setCharacterSize(30);
    _text3.setFillColor(sf::Color::Black);
    _text3.setPosition(700, 510);

    _text4.setFont(_font); // "Ready" or "Not ready"
    _text4.setCharacterSize(30);

    _menu_music.openFromFile("Assets/Sprite/theme.ogg");
    _menu_music.setLoop(true);
    _menu_music.setVolume(20);
}

void Game::draw_menu()
{
    handleInput_menu();
    render_menu();
}

void Game::handleInput_menu()
{
    sf::Event event;

    _menu_music.play();
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
            _client.stop();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                if (_client.get_players().size() >= 2) {
                    if (_im_ready) {
                        _client.sendNotReady(_client.get_clientId());
                        _im_ready = false;
                    } else {
                        _client.sendReady(_client.get_clientId());
                        _im_ready = true;
                    }
                }
            }
        }
    }
}

void Game::render_menu()
{
    _window.clear();
    _window.draw(_menu_background);
    setup_text();
    _window.draw(_text);
    _window.draw(_text2);
    _window.draw(_text3);
    _window.draw(_text4);

    _window.display();
}

void Game::setup_text()
{
    _text3.setString(to_string(_client.get_players().size()));
    if (_client.get_players().size() >= REQUIRED_PLAYERS) {
        _text.setString("Press Space to start the game !");
        _text.setPosition(1280 / 2 - 250, 720 - 120);
        _text.setFillColor(sf::Color::Green);
    } else {
        _text.setString("Waiting for more players...");
        _text.setFillColor(sf::Color::Red);
        _im_ready = false;
    }
    if (_im_ready) {
        _text4.setString("Ready");
        _text4.setPosition(380, 110);
        _text4.setFillColor(sf::Color::Green);
    } else {
        _text4.setString("Not ready");
        _text4.setPosition(350, 110);
        _text4.setFillColor(sf::Color::Red);
    }
}
