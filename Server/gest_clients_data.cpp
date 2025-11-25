/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** gest_clients.cpp
*/

#include "../include/server.hpp"

void Server::accept_clients()
{
    _client_len = sizeof(_client_addr);
    int new_sock = accept(_server_sock, (struct sockaddr*)&_client_addr, &_client_len);

    if (new_sock == -1) {
        throw Jetpack_Server_Exeption("Accept failed: " + string(strerror(errno)));
    }
    _clients.push_back({new_sock, POLLIN, 0});
    string msg = "ID: " + to_string(new_sock) + "\n";
    send(new_sock, msg.c_str(), msg.size(), 0);
    cout << "New connction from player ID : " << new_sock << endl;
    _players.insert({new_sock, PlayerInfo(700.0f, 30.0f, 30.0f)});
    _players[new_sock].setAlive(true);
    _players[new_sock].setScore(0);
}

void Server::updatePlayerPosition(int client_fd, const string& inputs)
{
    PlayerInfo& player = _players[client_fd];

    if (inputs.find("Z") != string::npos) {
        player.setJetpackActive(true);
    } else
        player.setJetpackActive(false);
}

void Server::send_data(const string& message)
{
    for (size_t i = 1; i < _clients.size(); i++) {
        if (_clients[i].fd != -1) {
            size_t total_sent = 0;
            size_t message_len = message.size();
            const char* data = message.c_str();
            while (total_sent < message_len) {
                ssize_t sent = send(_clients[i].fd, data + total_sent, message_len - total_sent, 0);
                if (sent < 0) {
                    if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        continue;
                    } else {
                        cerr << "Error sending to client " << _clients[i].fd << ": " << strerror(errno) << endl;
                        break;
                    }
                }
                total_sent += sent;
            }
        }
    }
}
