/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** elements.cpp
*/

#include "../../include/game.hpp"

void Game::the_sprites(int x, int y, int id, char type, int backgroundOffset)
{
    int screenX = x - backgroundOffset;
    if (type == 'c') {
        if (_coins.find(id) == _coins.end()) {
            sf::Sprite coinSprite;
            coinSprite.setTexture(_coin_texture);
            coinSprite.setTextureRect(sf::IntRect(0, 0, 73.3, 68));
            coinSprite.setScale(0.8, 0.8);
            coinSprite.setPosition(screenX, y);
            _coins[id] = coinSprite;
        } else {
            _coins[id].setPosition(screenX, y);
        }
    } else if (type == 'e') {
        if (_angle_e_laser.find(id) == _angle_e_laser.end()) {
            sf::Sprite angle_e;
            angle_e.setTexture(_angle_e_laser_texture);
            angle_e.setTextureRect(sf::IntRect(0, 0, 62.75, 58));
            angle_e.setPosition(screenX + 20, y); //!
            _angle_e_laser[id] = angle_e;
        } else {
            _angle_e_laser[id].setPosition(screenX, y);
        }
    } else if (type == 'x') {
        if (_mid_laser.find(id) == _mid_laser.end()) {
            sf::Sprite mid_laser;
            mid_laser.setTexture(_mid_laser_texture);
            mid_laser.setPosition(screenX, y);
            _mid_laser[id] = mid_laser;
        } else {
            _mid_laser[id].setPosition(screenX, y - 13); //!
        }
    } else if (type == 'b') {
        if (_angle_b_laser.find(id) == _angle_b_laser.end()) {
            sf::Sprite angleBLaserSprite;
            angleBLaserSprite.setTexture(_angle_b_laser_texture);
            angleBLaserSprite.setTextureRect(sf::IntRect(0, 0, 62.75, 58));
            angleBLaserSprite.setPosition(screenX, y);
            _angle_b_laser[id] = angleBLaserSprite;
        } else {
            _angle_b_laser[id].setPosition(screenX, y);
        }
    } else if (type == 'o') {
        if (_angle_o_laser.find(id) == _angle_o_laser.end()) {
            sf::Sprite angleOLaserSprite;
            angleOLaserSprite.setTexture(_angle_o_laser_texture);
            angleOLaserSprite.setTextureRect(sf::IntRect(0, 0, 58, 60));
            angleOLaserSprite.setPosition(screenX, y);
            _angle_o_laser[id] = angleOLaserSprite;
        } else {
            _angle_o_laser[id].setPosition(screenX, y);
        }
    } else if (type == 'p') {
        if (_angle_p_laser.find(id) == _angle_p_laser.end()) {
            sf::Sprite anglePLaserSprite;
            anglePLaserSprite.setTexture(_angle_p_laser_texture);
            anglePLaserSprite.setTextureRect(sf::IntRect(0, 0, 58, 60));
            anglePLaserSprite.setPosition(screenX, y);
            _angle_p_laser[id] = anglePLaserSprite;
        } else {
            _angle_p_laser[id].setPosition(screenX, y);
        }
    } else if (type == 'y') {
        if (_mid_laser.find(id) == _mid_laser.end()) {
            sf::Sprite mid_lasery;
            mid_lasery.setTexture(_mid_laser_texture);
            mid_lasery.setRotation(90);
            mid_lasery.setPosition(screenX, y);
            _mid_laser[id] = mid_lasery;
        } else {
            _mid_laser[id].setPosition(screenX + 68, y - 5); //!
        }
    }
}

void Game::print_elements()
{
    sf::IntRect backgroundRect = _background.getTextureRect();
    int backgroundOffset = backgroundRect.left;
    int visibleStartX = backgroundOffset - 100;
    int visibleEndX = backgroundOffset + 1280 + 100;

    const auto& elements = _client.get_elements();

    for (const auto& [id, elementData] : elements) {
        char type = get<0>(elementData);
        int x = get<1>(elementData);
        int y = get<2>(elementData);
        bool active = get<3>(elementData);

        if (active) {
            if (x >= visibleStartX && x <= visibleEndX) {
                the_sprites(x, y, id, type, backgroundOffset);
            }
        } else {
            _coins.erase(id);
            _mid_laser.erase(id);
            _angle_b_laser.erase(id);
            _angle_e_laser.erase(id);
            _angle_o_laser.erase(id);
            _angle_p_laser.erase(id);
        }
    }
}

void Game::reset_all_sprites()
{
    is_game_over_played = false;
    _coins.clear();
    _mid_laser.clear();
    _angle_b_laser.clear();
    _angle_e_laser.clear();
    _angle_o_laser.clear();
    _angle_p_laser.clear();
    _other_players.clear();
    _player_scores_text.clear();
    _game_over_scores_text.clear();
    _game_over_text.setString("");
    _coins_clock.restart();
    _lasers_clock.restart();
    _clock_player.restart();
    _background_clock.restart();
    _background.setTextureRect(sf::IntRect(0, 0, 1280, 720));
    _player_.setTextureRect(sf::IntRect(0, 0, PLAYERSIZE, PLAYERSIZE));
    _player_.setPosition(_player_x, 720 / 2);
}
