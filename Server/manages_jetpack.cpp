/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** manages_jetpack.cpp
*/

#include "../include/server.hpp"

void PlayerInfo::setJetpackActive(bool active)
{
    _jetpackActive = active;
}

bool PlayerInfo::isJetpackActive() const
{
    return _jetpackActive;
}

void Server::jetpack_motor()
{
    const float gravity = 0.7f;
    const float jetpackForce = -1.2f;
    const float maxY = 720.0 - PLAYERSIZE;
    const float minY = 50.0;

    for (auto& [playerId, player] : _players) {
        float newVelocity = player.getVelocity() + gravity;
        if (player.isJetpackActive()) {
            newVelocity += jetpackForce;
        }
        float newY = player.getY() + newVelocity;
        if (newY < minY) {
            newY = minY;
            newVelocity = 0.0f;
        } else if (newY > maxY) {
            newY = maxY;
            newVelocity = 0.0f;
        }
        player.setY(newY);
        player.setVelocity(newVelocity);
        string updateMsg = "POS_PLAYER" + to_string(playerId) + ":" + to_string(newY) + "\n";
        send_data(updateMsg);
    }
}

void Server::updateGameState()
{
    if (_players.size() >= 1) {
        jetpack_motor();
        if (game_launch) {
            background_send_info();
            checkCollisions();
            send_element();
            manage_player_state();
        }
    }
}

void Server::send_element()
{
    for (auto& elm: _elements) {
        string msg = "ELEMENT:" + to_string(elm.id) + ":" + elm.type + ":" + to_string(elm.x) + ":" + to_string(elm.y) + ":" + to_string(elm.active) + "\n";
        send_data(msg);
    }
}

void Server::manage_player_state()
{
    for (auto& [playerId, player] : _players) {
        if (!player.isAlive()) {
            if (_dead_sent == false) {
                string msg = "PLAYER_DEAD:" + to_string(playerId) + "\n";
                send_data(msg);
                _dead_sent = true;
                player.setAlive(true);
            }
        } else {
            string mgs2 = "PLAYER_COIN:" + to_string(playerId) + ":" + to_string(player.getScore()) + "\n";
            send_data(mgs2);
        }
    }
}

void Server::reset_game()
{
    _dead_sent = false;
    background_value = 0;
    _background_clock = clock();

    for (auto& [playerId, player] : _players) {
        player.setY(700.0f);
        player.setVelocity(0.0f);
        player.setAlive(true);
        player.setScore(0);
        string updateMsg = "POS_PLAYER" + to_string(playerId) + ":" + to_string(player.getY()) + "\n";
        send_data(updateMsg);
    }
    _elements.clear();
    loadMap();
    send_data("GAME_RESET:TRUE\n");
    send_data("BG_POS:" + to_string(background_value) + "\n");
    game_launch = true;
}
