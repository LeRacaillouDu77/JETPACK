/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** client.hpp
*/

#pragma once
using namespace std;

#include <string>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <poll.h>
#include <string.h>
#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <iostream>
#include <filesystem>
#include <netdb.h>
#include <vector>
#include <fstream>
#include <thread>
#include <unordered_map>
#include <utility>
#include "JetpackExeption.hpp"
#include <mutex>
#include <atomic>
#include "server.hpp"

class Game;

class Client {
    private:
        unordered_map<int, float> _players;
        unordered_map<int, tuple<char, int, int, bool>> _elements;
        int _sock;
        string _ip;
        int _port;
        bool _running;
        thread _networkThread;
        bool _is_debug_mode;
        int _client_id = -1;
        float _player_y = 0;
        string _networkBuffer;
        bool _display_menu;
        int _pos_background;
        bool _player_dead = false;
        int _dead_player_id = -1;
        unordered_map<int, int> _player_scores;
        bool _coin_collected = false;  // Nouvel indicateur pour la collecte de pièce
    public:
        Client(const string& ip, int port, bool debug_mode);
        ~Client();
        int get_clientId() const { return _client_id;}
        void connect_to_server();
        void network_loop();
        void network_data(const string &data);
        void stop();
        void sendInput(const string& input);
        void sendReady(int playerID);
        void sendNotReady(int playerID);
        void reset_game_state();
        float getY() const { return _player_y; }
        const unordered_map<int, float>& get_players() const;
        const unordered_map<int, tuple<char, int, int, bool>>& get_elements() const { return _elements; }
        bool is_display_menu() const { return _display_menu; }
        void manage_data_player(const string &data);
        void manage_data_element(const string &data);
        int get_pos_background();
        bool is_player_dead() const { return _player_dead; }
        int get_dead_player_id() const { return _dead_player_id; }
        void set_display_menu(bool display) { _display_menu = display; }
        int get_player_score(int player_id) const;
        bool has_collected_coin();
};
