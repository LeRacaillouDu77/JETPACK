/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** network.cpp
*/

#include "../include/client.hpp"

void Client::network_loop()
{
    while (_running) {
        char buffer[1024];
        ssize_t bytes = recv(_sock, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0)
            break;
        buffer[bytes] = '\0';
        _networkBuffer += buffer;
        size_t pos = 0;
        while ((pos = _networkBuffer.find('\n')) != string::npos) {
            string completeMsg = _networkBuffer.substr(0, pos);
            _networkBuffer.erase(0, pos + 1);
            if (!completeMsg.empty()) {
                network_data(completeMsg);
            }
        }
    }
}

void Client::network_data(const string& data)
{
    if (data.find("POS_PLAYER") == 0) {
        manage_data_player(data);
    } else if (data.find("ID:") == 0) {
        string idStr = data.substr(3);
        _client_id = stoi(idStr);
    } else if (data.find("ALL_READY:TRUE") == 0) {
        if (_is_debug_mode)
            cout << "All players are ready, starting game !" << endl;
        _display_menu = false;
        _player_dead = false;
    } else if (data.find("PLAYER_LEFT:") == 0) {
        int disconnectedId = stoi(data.substr(12));
        _players.erase(disconnectedId);
        if (_is_debug_mode)
            cout << "Player " << disconnectedId << " left the game" << endl;
    } else if (data.find("ELEMENT:") == 0) {
        manage_data_element(data);
    } else if (data.find("BG_POS:") == 0) {
        string bgPosStr = data.substr(7);
        int bgPos = stoi(bgPosStr);
        _pos_background = bgPos;
    } else if (data.find("PLAYER_DEAD:") == 0) {
        _dead_player_id = stoi(data.substr(12));
        _player_dead = true;
        if (_is_debug_mode)
            cout << "Player " << _dead_player_id << " is dead" << endl;
    } else if (data.find("PLAYER_COIN:") == 0) {
        size_t firstColon = data.find(':', 12);
        if (firstColon != string::npos) {
            int playerId = stoi(data.substr(12, firstColon - 12));
            int score = stoi(data.substr(firstColon + 1));
            if (playerId == _client_id) {
                int previousScore = 0;
                auto it = _player_scores.find(playerId);
                if (it != _player_scores.end()) previousScore = it->second;
                if (score > previousScore) _coin_collected = true;
            }
            _player_scores[playerId] = score;
        }
    } else if (data.find("GAME_RESET:") == 0) {
        reset_game_state();
        if (_is_debug_mode)
            cout << "Game reset received from server" << endl;
    }
}

void Client::sendInput(const string& input)
{
    string msg = "INPUT:" + input + "\n";
    send(_sock, msg.c_str(), msg.size(), 0);
}

void Client::sendReady(int playerID)
{
    string msg = "READY_PLAYER:" + to_string(playerID) + "\n";
    send(_sock, msg.c_str(), msg.size(), 0);
}

void Client::sendNotReady(int playerID)
{
    string msg = "NOT_READY_PLAYER:" + to_string(playerID) + "\n";
    send(_sock, msg.c_str(), msg.size(), 0);
}
