/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** client.cpp
*/

#include "../include/client.hpp"
#include "../include/JetpackExeption.hpp"
#include "../include/game.hpp"

int main(int argc, char** argv)
{
    bool debug_mode = 0;

    try {
        if (argc != 5 && argc != 6)
            throw Jetpack_Client_Exeption("Usage: " + string(argv[0]) + " -p <port> -m <map> [-d]");
        if (argc == 6) {
            if (string(argv[5]) != "-d")
                throw Jetpack_Client_Exeption("Usage: " + string(argv[0]) + " -p <port> -m <map> [-d]");
            debug_mode = true;
        }
        Client client(argv[2], stoi(argv[4]), debug_mode);
        Game game(1280, 720, "Jetpack", client);
        game.draw();
    } catch (Jetpack_Client_Exeption &e) {
        cerr << "Error: " << e.what() << endl;
        return 84;
    }
    return 0;
}
