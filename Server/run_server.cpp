/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** run_server.cpp
*/

#include "../include/server.hpp"

void Server::loadMap()
{
    ifstream mapFile(_map_path);
    if (!mapFile.is_open())
        throw Jetpack_Server_Exeption("Erreur: Fichier map introuvable");
    const int SCROLLABLE_WIDTH = 8200 - 1280; // Largeur défilable
    const int MAX_COLS = SCROLLABLE_WIDTH / ELEMENT_SIZE; // 101 colonnes
    const int MAX_ROWS = 720 / ELEMENT_SIZE; // 10 lignes
    int row = 0;
    string line;

    while (getline(mapFile, line)) {
        if (row >= MAX_ROWS)
            break;
        for (int col = 0; col < min(static_cast<int>(line.size()), MAX_COLS); col++) {
            const char current_char = line[col];
            if (current_char != 'c' && current_char != 'e' && current_char != 'x' &&
                current_char != 'p' && current_char != 'y' && current_char != 'b' &&
                current_char != 'o') {
                continue;
            }
            _elements.push_back({ static_cast<int>(_elements.size()),
                current_char,
                static_cast<int>((col * ELEMENT_SIZE) + (720 / 3.5)),
                row * ELEMENT_SIZE + ELEMENT_SIZE,
                true
            });
        }
        row++;
    }
}

Server::Server(int port, char *path_map, bool debug_mode) : _players_ready(REQUIRED_PLAYERS, false)
{
    _port = port;
    _is_debug_mode = debug_mode;
    _map_path = string(path_map);
    _server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (_server_sock == -1)
        throw Jetpack_Server_Exeption("Socket failed: " + string(strerror(errno)));
    memset(&_server_addr, 0, sizeof(_server_addr));
    _server_addr.sin_family = AF_INET;
    _server_addr.sin_port = htons(_port);
    _server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(_server_sock, (struct sockaddr*)&_server_addr, sizeof(_server_addr)) < 0)
        throw Jetpack_Server_Exeption("Bind failed: " + string(strerror(errno)));
    if (listen(_server_sock, BACKLOG) < 0)
        throw Jetpack_Server_Exeption("Listen failed: " + string(strerror(errno)));
    _clients.push_back({_server_sock, POLLIN, 0});
    for (size_t i = 0; i < MAX_CLIENTS; i++) {
        _clients.push_back({-1, 0, 0});
    }
    _players.clear();
    All_ready = true;
    _hasActiveClient = false;
    loadMap();
    _background_clock = clock();
    background_value = 0;
}

Server::~Server()
{
    close(_server_sock);
    for (auto& client : _clients) {
        if (client.fd > 0) {
            close(client.fd);
        }
    }
}

void Server::run()
{
    const float frameTime = 20.0f; // 60 FPS
    auto lastTime = steady_clock::now();

    while (true) {
        auto currentTime = steady_clock::now();
        float deltaTime = duration<float, milli>(currentTime - lastTime).count();
        int pollTimeout = max(0, static_cast<int>(frameTime - deltaTime));

        if (poll(_clients.data(), _clients.size(), pollTimeout) < 0)
            throw Jetpack_Server_Exeption("Poll error: " + string(strerror(errno)));
        if (_clients[0].revents & POLLIN)
            accept_clients();
        for (size_t i = 1; i < _clients.size(); i++) {
            if (_clients[i].revents & POLLIN) {
                if (!get_clients_data(i)) {
                    int disconnected_id = _clients[i].fd;
                    close(_clients[i].fd);
                    _players.erase(disconnected_id);
                    int player_index = disconnected_id - 4;
                    if (player_index >= 0 && player_index < static_cast<int>(_players_ready.size()))
                        _players_ready[player_index] = false;
                    _disconnected_players.insert(disconnected_id);
                    _clients.erase(_clients.begin() + i);
                    string msg = "PLAYER_LEFT:" + to_string(disconnected_id) + "\n";
                    send_data(msg);
                    i--;
                }
            }
        }
        if (deltaTime >= frameTime) {
            updateGameState();
            lastTime = currentTime;
        }
    }
}
