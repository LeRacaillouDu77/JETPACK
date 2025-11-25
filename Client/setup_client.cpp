/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** setup_client.cpp
*/

#include "../include/client.hpp"
#include "../include/game.hpp"

Client::Client(const string& ip, int port, bool debug_mode)
{
    _ip = ip;
    _port = port;
    _running = true;
    _is_debug_mode = debug_mode;
    _display_menu = true;
    connect_to_server();
}

Client::~Client()
{
    stop();
    close(_sock);
}

unordered_map<int, float> const& Client::get_players() const
{
    return _players;
}

void Client::connect_to_server()
{
    _sock = socket(AF_INET, SOCK_STREAM, 0);
    if (_sock < 0)
        throw Jetpack_Client_Exeption("Socket creation failed");
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(_port);
    inet_pton(AF_INET, _ip.c_str(), &server_addr.sin_addr);
    if (connect(_sock, (sockaddr*)&server_addr, sizeof(server_addr)))
        throw Jetpack_Client_Exeption("Connection failed");
    cout << "Connected to server" << endl;
    _networkThread = thread(&Client::network_loop, this);
}

void Client::stop()
{
    _running = false;
    if (_networkThread.joinable())
        _networkThread.join();
}
