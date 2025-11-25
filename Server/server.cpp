/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** main.cpp
*/

#include "../include/server.hpp"

int main(int argc, char** argv)
{
    bool debug_mode = false;

    try {
        if (argc != 5 && argc != 6) {
            throw Jetpack_Server_Exeption("Usage: " + string(argv[0]) + " <port> -m <map> [-d]");
        }
        if (argc == 6) {
            if (string(argv[5]) != "-d")
                throw Jetpack_Server_Exeption("Usage: " + string(argv[0]) + " <port> -m <map> [-d]");
            debug_mode = true;
        }
        Server server(stoi(argv[2]), argv[4], debug_mode);
        server.run();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 84;
    }
    return 0;
}
