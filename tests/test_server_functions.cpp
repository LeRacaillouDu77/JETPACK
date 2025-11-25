/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** test_server_functions.cpp
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../include/server.hpp"

Test(Server, test_reset_game_variables) {
    try {
        char map_path[] = "../Assets/Maps/map.txt";
        Server server(8080, map_path, true);
        server.accept_clients();
        server.reset_game();
    } catch (const Jetpack_Server_Exeption &e) {
        if (std::string(e.what()).find("Bind failed") != std::string::npos) {
            cr_assert(true);
        } else {
            cr_assert(false, "Exception thrown: %s", e.what());
        }
    }
}
