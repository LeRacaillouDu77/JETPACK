/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** run_jetpack.cpp
*/

#include "../../include/game.hpp"

void Game::handleInput()
{
    sf::Event event;
    string input;

    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
            _client.stop();
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        input = "Z";
    } else {
        input = "S";
    }
    if (!input.empty()) {
        _client.sendInput(input);
    }
}

void Game::print_scores()
{
    const auto& currentPlayers = _client.get_players();
    vector<int> scores_to_remove;
    for (const auto& [id, _] : _player_scores_text) {
        if (currentPlayers.find(id) == currentPlayers.end())
            scores_to_remove.push_back(id);
    }
    for (int id : scores_to_remove)
        _player_scores_text.erase(id);
    if (!_scores_background.getSize().x) {
        _scores_background.setSize(sf::Vector2f(170, currentPlayers.size() * 30 + 20));
        _scores_background.setFillColor(sf::Color(30, 30, 30));
        _scores_background.setOutlineColor(sf::Color(200, 200, 200));
        _scores_background.setOutlineThickness(2);
    } else {
        _scores_background.setSize(sf::Vector2f(170, currentPlayers.size() * 30 + 20));
    }
    _scores_background.setPosition(10, 10);
    int y_pos = 20;
    int player_number = 1;
    for (const auto& player : currentPlayers) {
        int playerId = player.first;
        int score = _client.get_player_score(playerId);
        if (_player_scores_text.find(playerId) == _player_scores_text.end()) {
            sf::Text scoreText;
            scoreText.setFont(_font2);
            scoreText.setCharacterSize(24);
            if (playerId == _client.get_clientId())
                scoreText.setFillColor(sf::Color(135, 206, 250));
            else
                scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition(20, y_pos);
            _player_scores_text[playerId] = scoreText;
        }
        if (playerId == _client.get_clientId()) {
            _player_scores_text[playerId].setFillColor(sf::Color(135, 206, 250));
            _player_scores_text[playerId].setString("You: " + to_string(score));
        } else
            _player_scores_text[playerId].setString("Player " + to_string(player_number) + ": " + to_string(score));
        _player_scores_text[playerId].setPosition(20, y_pos);
        y_pos += 30;
        player_number++;
    }
}

void Game::print_players()
{
    const auto& currentPlayers = _client.get_players();
    vector<int> to_remove;
    for (const auto& entry : _other_players) {
        if (currentPlayers.find(entry.first) == currentPlayers.end())
            to_remove.push_back(entry.first);
    }
    for (int id : to_remove)
        _other_players.erase(id);
    for (const auto& player : currentPlayers) {
        int playerId = player.first;
        if (playerId == _client.get_clientId()) continue;
        if (_other_players.find(playerId) == _other_players.end()) {
            sf::Sprite newSprite;
            newSprite.setTexture(_player_texture);
            newSprite.setTextureRect(sf::IntRect(0, 0, PLAYERSIZE, PLAYERSIZE));
            newSprite.setScale(PLAYER_SPRITE_SCALE, PLAYER_SPRITE_SCALE);
            newSprite.setPosition(_player_x, player.second);
            sf::Color tmp_color = newSprite.getColor();
            tmp_color.a = 150;
            newSprite.setColor(tmp_color);
            _other_players[playerId] = make_pair(newSprite, sf::Clock());
        } else
            _other_players[playerId].first.setPosition(_player_x, player.second);
        update_sprite(&_other_players[playerId].first, &_other_players[playerId].second);
    }
}

void Game::update()
{
    float x = _player_x;
    float y = _client.getY();
    _player_.setPosition(x, y);
    update_element();
    update_sprite(&_player_, &_clock_player);
    if (_client.has_collected_coin()) {
        _coin_sound.stop();
        _coin_sound.play();
    }
    print_players();
    print_scores();
}

void Game::draw()
{
    _game_over = false;

    while (_window.isOpen()) {
        if (_client.is_display_menu() == true)
            draw_menu();
        else if (_client.is_player_dead() || _game_over) {
            if (is_game_over_played == false) {
                _game_over_sound.stop();
                _game_over_sound.play();
                is_game_over_played = true;
            }
            draw_game_over();
            _menu_music.stop();
        } else {
            handleInput();
            update();
            render();
        }
    }
}

void Game::render()
{
    _window.clear(sf::Color::Black);
    update_background();
    for (const auto& [id, sprite] : _coins)
        _window.draw(sprite);
    for (const auto& [id, sprite] : _mid_laser)
        _window.draw(sprite);
    for (const auto& [id, sprite] : _angle_b_laser)
        _window.draw(sprite);
    for (const auto& [id, sprite] : _angle_e_laser)
        _window.draw(sprite);
    for (const auto& [id, sprite] : _angle_o_laser)
        _window.draw(sprite);
    for (const auto& [id, sprite] : _angle_p_laser)
        _window.draw(sprite);
    for (const auto& entry : _other_players)
        _window.draw(entry.second.first);
    _window.draw(_player_);
    _window.draw(_scores_background);
    for (const auto& [id, scoreText] : _player_scores_text) {
        _window.draw(scoreText);
    }
    _window.display();
}
