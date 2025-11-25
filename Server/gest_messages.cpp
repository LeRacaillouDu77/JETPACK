/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** gest_messages.cpp
*/

#include "../include/server.hpp"

void Server::ready_function(const string &msg)
{
    string idStr = msg.substr(13);
    int playerId = stoi(idStr);
    if (_is_debug_mode)
        cout << "Player " << playerId << " is ready" << endl;
    _players_ready[playerId - 4] = true;
    All_ready = true;
    int connectedPlayers = 0;
    for (size_t i = 1; i < _clients.size(); i++) {
        if (_clients[i].fd != -1) {
            connectedPlayers++;
        }
    }
    if (connectedPlayers < 2) {
        All_ready = false;
        if (_is_debug_mode)
            cout << "Not enough players to start: " << connectedPlayers << " connected" << endl;
    }
    for (size_t i = 0; i < _clients.size(); i++) {
        int client_fd = _clients[i].fd;
        int player_index = client_fd - 4;
        if (player_index >= 0 && player_index < static_cast<int>(_players_ready.size())) {
            if (!_players_ready[player_index]) {
                All_ready = false;
                break;
            }
        }
    }
    if (All_ready) {
        if (_is_debug_mode)
            cout << "Starting game with " << connectedPlayers << " players!" << endl;
        scroll_speed = 7.0f;
        send_data("ALL_READY:TRUE\n");
        All_ready = false;
        if (game_launch)
            reset_game();
        else
            game_launch = true;
    }
}

bool Server::get_clients_data(size_t index)
{
    char buffer[1024];
    ssize_t bytes = recv(_clients[index].fd, buffer, sizeof(buffer) - 1, 0);

    if (bytes <= 0) {
        if (_is_debug_mode)
            cout << "Player " << _clients[index].fd << " left the game." << endl;
        _players_ready[_clients[index].fd - 4] = false;
        return false;
    }
    buffer[bytes] = '\0';
    string msg(buffer);
    if (msg.find("INPUT:") == 0) {
        string inputs = msg.substr(6);
        updatePlayerPosition(_clients[index].fd, inputs);
    }
    if (msg.find("READY_PLAYER:") == 0) {
        ready_function(msg);
    } else if (msg.find("NOT_READY_PLAYER:") == 0) {
        string idStr = msg.substr(17);
        int playerId = stoi(idStr);
        if (_is_debug_mode)
            cout << "Player " << playerId << " is not ready" << endl;
        _players_ready[playerId - 4] = false;
    }
    return true;
}