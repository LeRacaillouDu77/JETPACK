/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** setup_spites.cpp
*/

#include "../../include/game.hpp"

Game::Game(int width, int height, const string& title, Client& client)  : _client(client)
{
    _window.create(sf::VideoMode(width, height), title);
    _window.setFramerateLimit(60);
    setup_menu();
    setup_player(width, height);
    setup_background();
    setup_texture();
}

void Game::setup_player(int width, int height)
{
    _player_texture.loadFromFile(PLAYER_SPRITE_LOCATION);
    _player_.setTexture(_player_texture);
    _player_.setTextureRect(sf::IntRect(0, 0, PLAYERSIZE, PLAYERSIZE));
    _player_.setScale(PLAYER_SPRITE_SCALE, PLAYER_SPRITE_SCALE);
    _player_x = width / 3.5;
    _player_.setPosition(_player_x, height / 2);
}

void Game::setup_background()
{
    _background_texture.loadFromFile("Assets/Sprite/background.png");
    _background.setTexture(_background_texture);
    _background.setTextureRect(sf::IntRect(0, 0, 1280, 720));
    _background_clock = sf::Clock();
}

void Game::setup_texture()
{
    _coin_texture.loadFromFile("Assets/Sprite/coin.png");

    _mid_laser_texture.loadFromFile("Assets/Sprite/mid_laser.png");
    _angle_b_laser_texture.loadFromFile("Assets/Sprite/laser_b.png");
    _angle_e_laser_texture.loadFromFile("Assets/Sprite/laser_e.png");
    _angle_o_laser_texture.loadFromFile("Assets/Sprite/laser_o.png");
    _angle_p_laser_texture.loadFromFile("Assets/Sprite/laser_p.png");

    _coin_sound.openFromFile("Assets/Sprite/coin_pickup_1.wav");
    _coin_sound.setVolume(100);

    _game_over_sound.openFromFile("Assets/Sprite/dud_zapper_pop.wav");
    _game_over_sound.setVolume(100);
    is_game_over_played = false;

    _coins_clock.restart();
    _lasers_clock.restart();
}
