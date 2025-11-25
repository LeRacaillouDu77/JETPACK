/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** update.cpp
*/

#include "../../include/game.hpp"

void Game::update_sprite(sf::Sprite *sprite, sf::Clock *clock)
{
    float y = sprite->getPosition().y;
    if (clock->getElapsedTime().asMilliseconds() > PLAYER_ANIMATION_SPEED) {
        sf::IntRect rect_player1 = sprite->getTextureRect();
        if (y < 720 - PLAYERSIZE)
            rect_player1.top = PLAYERSIZE;
        else
            rect_player1.top = 0;
        if (rect_player1.left < PLAYERSIZE * 3) {
            rect_player1.left += PLAYERSIZE;
        } else
            rect_player1.left = 0;
        sprite->setTextureRect(rect_player1);
        clock->restart();
    }
}

void Game::anime_laser()
{
}

void Game::update_element()
{
    if (_coins_clock.getElapsedTime().asMilliseconds() > 100) { // clock des pieces
        for (auto& [id, coinSprite] : _coins) {
            sf::IntRect coinRect = coinSprite.getTextureRect();
            if (coinRect.left + 73.3 < 420) {
                coinRect.left += 73.3;
            } else {
                coinRect.left = 0;
            }
            coinSprite.setTextureRect(coinRect);
        }
        _coins_clock.restart();
    }
    if (_lasers_clock.getElapsedTime().asMilliseconds() > 100) { // clock des lasers
        for (auto& [id, laserSprite] : _angle_e_laser) {
            sf::IntRect laserRect = laserSprite.getTextureRect();
            if (laserRect.left + 62 < 186) {
                laserRect.left += 62;
            } else {
                laserRect.left = 0;
            }
            laserSprite.setTextureRect(laserRect);
        }
        for (auto& [id, laserSprite] : _angle_b_laser) {
            sf::IntRect laserRect = laserSprite.getTextureRect();
            if (laserRect.left + 62 < 186) {
                laserRect.left += 62;
            } else {
                laserRect.left = 0;
            }
            laserSprite.setTextureRect(laserRect);
        }
        for (auto& [id, laserSprite] : _angle_o_laser) {
            sf::IntRect laserRect = laserSprite.getTextureRect();
            if (laserRect.top + 58 < 186) {
                laserRect.top += 58;
            } else {
                laserRect.top = 0;
            }
            laserSprite.setTextureRect(laserRect);
        }
        for (auto& [id, laserSprite] : _angle_p_laser) {
            sf::IntRect laserRect = laserSprite.getTextureRect();
            if (laserRect.top + 58 < 186) {
                laserRect.top += 58;
            } else {
                laserRect.top = 0;
            }
            laserSprite.setTextureRect(laserRect);
        }
        _lasers_clock.restart();
    }
    print_elements();
}

void Game::update_background()
{
    static float scroll_offset = 0.0f;
    scroll_offset += 5.0f;

    sf::IntRect rect_player1 = _background.getTextureRect();
    rect_player1.left = _client.get_pos_background();
    _background.setTextureRect(rect_player1);
    _background_clock.restart();
    _window.draw(_background);
}
