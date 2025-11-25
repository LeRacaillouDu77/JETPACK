/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** collision.cpp
*/

#include "../include/server.hpp"


bool is_colliding(int player_x, int player_y, int element_x, int element_y, char type)
{
    if (type == 'c') {
        return (player_x + PLAYER_HITBOX_WIDTH * PLAYER_SPRITE_SCALE > element_x && player_x < element_x + COIN_HITBOX_WIDTH &&
                player_y + PLAYER_HITBOX_HEIGHT * PLAYER_SPRITE_SCALE > element_y && player_y < element_y + COIN_HITBOX_HEIGHT);
    } else if (type == 'e') {
        return (player_x + PLAYER_HITBOX_WIDTH * PLAYER_SPRITE_SCALE > element_x && player_x < element_x + LASER_HITBOX_WIDTH &&
                player_y + PLAYER_HITBOX_HEIGHT * PLAYER_SPRITE_SCALE > element_y && player_y < element_y + LASER_HITBOX_HEIGHT);
    }
    return false;
}

void Server::checkCollisions()
{
    for (auto& player : _players) {
        int player_y = player.second.getY();
        int player_x = PLAYER_X_POS;
        for (auto& elt : _elements) {
            int tmp = elt.x - background_value;
            if (elt.type == 'c' && elt.active) {
                // COIN
                if (is_colliding(player_x, player_y, tmp, elt.y, 'c')) {
                    elt.active = false;
                    player.second.setScore(player.second.getScore() + 1);
                }
            } else if (elt.type == 'e' || elt.type == 'b' || elt.type == 'x' || elt.type == 'y' || elt.type == 'o' || elt.type == 'p') {
                // ELECTRIK
                if (is_colliding(player_x, player_y, tmp, elt.y, 'e')) {
                    player.second.setAlive(false);
                }
            }
        }
    }
}

void Server::background_send_info()
{
    clock_t time_elasped = clock();
    if (time_elasped - _background_clock > 100) {
        _background_clock = clock();
        game_time++;
        if (game_time % 100 == 0 && scroll_speed < max_scroll_speed) {
            scroll_speed += 0.2f;
        }
        if (background_value + 1280 < 8200) {
            background_value += static_cast<int>(scroll_speed);
        } else {
            background_value = 0;
        }
        send_data("BG_POS:" + to_string(background_value) + "\n");
    }
}
