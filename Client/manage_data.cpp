/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** manage_data.cpp
*/

#include "../include/client.hpp"

void Client::manage_data_player(const string &data)
{
    size_t separator = data.find(':', 10);
    if (separator != string::npos) {
        int playerId = stoi(data.substr(10, separator - 10));
        float y = stof(data.substr(separator + 1));
        if (_is_debug_mode)
            cout << "Player " << playerId << " position: " << y << endl;
        _players[playerId] = y;
        if (playerId == _client_id) {
            _player_y = y;
        }
    }
}

void Client::manage_data_element(const string &data)
{
    size_t start = 8;
    size_t end = data.find(':', start);
    int id = stoi(data.substr(start, end - start));
    start = end + 1;
    end = data.find(':', start);
    char type = data[start];
    start = end + 1;
    end = data.find(':', start);
    int x = stoi(data.substr(start, end - start));
    start = end + 1;
    end = data.find(':', start);
    int y = stoi(data.substr(start, end - start));
    start = end + 1;
    bool active = stoi(data.substr(start));
    _elements[id] = make_tuple(type, x, y, active);
}

void Client::reset_game_state()
{
    _player_dead = false;
    _dead_player_id = -1;
    _elements.clear();
    _player_scores.clear();
    _pos_background = 0;
}

int Client::get_pos_background()
{
    return _pos_background;
}

int Client::get_player_score(int player_id) const
{
    auto it = _player_scores.find(player_id);
    return it != _player_scores.end() ? it->second : 0;
}

bool Client::has_collected_coin()
{
    bool result = _coin_collected;

    _coin_collected = false;
    return result;
}