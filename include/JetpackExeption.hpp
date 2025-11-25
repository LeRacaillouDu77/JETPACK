/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** JetpackExeption.hpp
*/

#pragma once
#include <iostream>
#include <exception>

class Jetpack_Server_Exeption : public std::exception
{
    public:
        Jetpack_Server_Exeption(const std::string &message) : _message(message) {}
        const char *what() const noexcept override {
            return _message.c_str();
        }
    private:
        std::string _message;
};

class Jetpack_Client_Exeption : public std::exception
{
    public:
        Jetpack_Client_Exeption(const std::string &message) : _message(message) {}
        const char *what() const noexcept override {
            return _message.c_str();
        }
    private:
        std::string _message;
};
