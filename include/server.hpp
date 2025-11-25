/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** server.hpp
*/

#pragma once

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
#include "JetpackExeption.hpp"
#include <chrono>
#include <unordered_map>
#include <set>

#define PLAYERSIZE 137
#define PLAYER_SPRITE_LOCATION "Assets/Sprite/player_sprite_sheet.png"
#define PLAYER_SPRITE_SCALE 0.5
#define MAX_CLIENTS 10
#define REQUIRED_PLAYERS 2
#define PLAYER_ANIMATION_SPEED 75
#define BACKLOG 10
#define PLAYER_X_POS 366

#define PLAYER_HITBOX_WIDTH 109.6
#define PLAYER_HITBOX_HEIGHT 109.6

#define COIN_HITBOX_WIDTH 54.4
#define COIN_HITBOX_HEIGHT 54.4

#define LASER_HITBOX_WIDTH 68
#define LASER_HITBOX_HEIGHT 68

using namespace std;
using namespace std::chrono;

class PlayerInfo {
    private:
        float _y;
        float _width;
        float _height;
        float _velocity;
        bool _jetpackActive = false;
        bool is_alive = true;
        int score = 0;
    public:
        PlayerInfo() = default;
        PlayerInfo(float y, float width, float height) : _y(y), _width(width), _height(height), _velocity(0.0f), _jetpackActive(false) {}
        float getY() const { return _y; }
        float getWidth() const { return _width; }
        float getHeight() const { return _height; }
        void setY(float y) { _y = y; }
        void setJetpackActive(bool active);
        bool isJetpackActive() const;
        void setVelocity(float velocity) { _velocity = velocity; }
        float getVelocity() const { return _velocity; }
        int getScore() const { return score; }
        void setScore(int newScore) { score = newScore; }
        bool isAlive() const { return is_alive; }
        void setAlive(bool alive) { is_alive = alive; }
};

class Element {
    public:
        int id;
        char type;
        int x;
        int y;
        bool active;
};

class Server {
    private:
        unordered_map<int, PlayerInfo> _players;
        int _server_sock;
        struct sockaddr_in _server_addr;
        struct sockaddr_in _client_addr;
        socklen_t _client_len;
        int _port;
        vector<struct pollfd> _clients;
        bool _is_debug_mode;
        string _map_path;
        float _gravity = 0.5f;
        vector<bool> _players_ready;
        set<int> _disconnected_players;
        bool All_ready;
        bool _hasActiveClient;
        vector<Element> _elements;
        int ELEMENT_SIZE = 68;
        clock_t _background_clock;
        int background_value;
        float scroll_speed = 7.0f;
        float max_scroll_speed = 25.0f;
        int game_time = 0;
        bool game_launch = false;
        bool _dead_sent = false;
    public:
        Server(int port, char *path_map, bool debug_mode);
        ~Server();
        void run();
        void accept_clients();
        bool get_clients_data(size_t index);
        void send_data(const string& message);
        void updatePlayerPosition(int client_fd, const string& inputs);
        void updateGameState();
        void loadMap();
        void send_element();
        void jetpack_motor();
        void checkCollisions();
        void background_send_info();
        void manage_player_state();
        void reset_game();
        void ready_function(const string& msg);
};
