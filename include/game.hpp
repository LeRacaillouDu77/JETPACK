/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** game.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include "JetpackExeption.hpp"
#include "client.hpp"

class Game {
    public:
        Game(int width, int height, const string& title, Client& client);
        void draw();
        void setup_menu();
        void setup_player(int width, int height);
        void setup_background();
        void setup_text();
        void setup_texture();
        void update();
        void render();
        void handleInput();
        void handleInput_menu();
        void render_menu();
        void draw_menu();
        void update_sprite(sf::Sprite *sprite, sf::Clock *clock);
        void update_background();
        void update_element();
        void print_elements();
        void the_sprites(int x, int y, int id, char type, int backgroundOffset);
        void reset_all_sprites();
        bool _is_menu;
        void anime_laser();
        void draw_game_over();
        void render_game_over();
        void handleInput_game_over();

        void setupGameOverTitle();
        int findBestPlayer();
        void setupScoreTable(int startY, int totalHeight);
        void setupPlayerScores(int bestScorePlayerId, int startY, int headerSpace, int scoreHeight, int spacing);
        void setupReturnButton(int startY, int totalHeight);
        void drawGameOverElements(int bestScorePlayerId);

        void print_scores();
        void print_players();
    private:
        Client& _client;
        float _player_x;
        bool _is_debug_mode;
        bool _im_ready;
        unordered_map<int, pair<sf::Sprite, sf::Clock>> _other_players;
        unordered_map<int, sf::Text> _player_scores_text;
        sf::RectangleShape _scores_background;
        bool _game_over;
        bool _has_reset = false;

        sf::Music _coin_sound;
        sf::Music _game_over_sound;
        bool is_game_over_played;

        sf::RectangleShape _button_background;
        unordered_map<int, sf::Sprite> _coins;
        unordered_map<int, sf::Sprite> _mid_laser;

        unordered_map<int, sf::Sprite> _angle_b_laser;
        unordered_map<int, sf::Sprite> _angle_e_laser;

        unordered_map<int, sf::Sprite> _angle_o_laser;
        unordered_map<int, sf::Sprite> _angle_p_laser;

        sf::Clock _coins_clock;
        sf::Clock _lasers_clock;
        sf::Texture _coin_texture;

        sf::Texture _mid_laser_texture;
        sf::Texture _angle_b_laser_texture;
        sf::Texture _angle_e_laser_texture;
        sf::Texture _angle_o_laser_texture;
        sf::Texture _angle_p_laser_texture;

        sf::RenderWindow _window;
        sf::Font _font;
        sf::Font _font2;
        sf::Text _text;
        sf::Text _text2;
        sf::Text _text3;
        sf::Text _text4;

        // GAME
        sf::Sprite _player_;
        sf::Texture _player_texture;
        sf::Clock _clock_player;
        sf::Sprite _background;
        sf::Texture _background_texture;
        sf::Clock _background_clock;

        // MENU
        sf::Sprite _menu_background;
        sf::Texture _menu_background_texture;
        sf::Sprite _menu_play_button;
        sf::Texture _menu_play_button_texture;
        sf::Music _menu_music;

        // GAME OVER
        sf::Text _game_over_text;
        unordered_map<int, sf::Text> _game_over_scores_text;
        sf::Text _return_menu_button;
        sf::Texture _star_texture;
        sf::Sprite _star_sprite;
};
