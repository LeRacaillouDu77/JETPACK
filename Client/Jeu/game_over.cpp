/*
** EPITECH PROJECT, 2024
** Jetpack
** File description:
** game_over.cpp
*/

#include "../../include/game.hpp"

void Game::draw_game_over()
{
    if (!_star_texture.getSize().x) {
        _star_texture.loadFromFile("Assets/Sprite/star.png");
        if (_star_texture.getSize().x > 0) {
            _star_sprite.setTexture(_star_texture);
            _star_sprite.setScale(0.3f, 0.3f);
            _star_sprite.setOrigin(114, 92);
        }
    }
    handleInput_game_over();
    render_game_over();
}

void Game::handleInput_game_over()
{
    sf::Event event;
    sf::Vector2i mousePos = sf::Mouse::getPosition(_window);
    bool isHovering = _button_background.getGlobalBounds().contains(mousePos.x, mousePos.y);

    if (isHovering) {
        _button_background.setFillColor(sf::Color(150, 150, 150));
        _return_menu_button.setFillColor(sf::Color::Yellow);
    } else {
        _button_background.setFillColor(sf::Color(100, 100, 100));
        _return_menu_button.setFillColor(sf::Color::White);
    }
    if (_has_reset == false) {
        _im_ready = false;
        _client.sendNotReady(_client.get_clientId());
        _has_reset = true;
    }
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            _window.close();
            _client.stop();
        }
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                if (_button_background.getGlobalBounds().contains(mousePos.x, mousePos.y)) {
                    _button_background.setFillColor(sf::Color(50, 50, 50));
                    _return_menu_button.setFillColor(sf::Color::Red);
                    _window.draw(_button_background);
                    _window.draw(_return_menu_button);
                    _window.display();
                    sf::sleep(sf::milliseconds(100));
                    _client.set_display_menu(true);
                    _game_over = false;
                    reset_all_sprites();
                    _has_reset = false;
                }
            }
        }
    }
}

void Game::setupGameOverTitle()
{
    _game_over_text.setFont(_font);
    _game_over_text.setString("Game Over");
    _game_over_text.setCharacterSize(70);
    _game_over_text.setFillColor(sf::Color::Red);
    _game_over_text.setPosition(
        (_window.getSize().x - _game_over_text.getLocalBounds().width) / 2,
        _window.getSize().y / 6
    );
}

int Game::findBestPlayer()
{
    const auto& players = _client.get_players();
    int bestScore = -1;
    int bestScorePlayerId = -1;

    for (const auto& player : players) {
        int playerId = player.first;
        int score = _client.get_player_score(playerId);
        if (score > bestScore) {
            bestScore = score;
            bestScorePlayerId = playerId;
        }
    }
    return bestScorePlayerId;
}

void Game::setupScoreTable(int startY, int totalHeight)
{
    int tableWidth = 550;
    sf::RectangleShape scoreTableBackground;
    scoreTableBackground.setSize(sf::Vector2f(tableWidth, totalHeight));
    scoreTableBackground.setFillColor(sf::Color(50, 50, 50, 200));
    scoreTableBackground.setOutlineColor(sf::Color(200, 200, 200));
    scoreTableBackground.setOutlineThickness(2);
    scoreTableBackground.setPosition(
        (_window.getSize().x - tableWidth) / 2,
        startY
    );

    sf::Text tableHeader;
    tableHeader.setFont(_font);
    tableHeader.setString("ScoresBoard");
    tableHeader.setCharacterSize(35);
    tableHeader.setFillColor(sf::Color(220, 220, 220));
    tableHeader.setPosition(
        (_window.getSize().x - tableHeader.getLocalBounds().width) / 2,
        startY + 15
    );
    _window.draw(scoreTableBackground);
    _window.draw(tableHeader);
}

void Game::setupPlayerScores(int bestScorePlayerId, int startY, int headerSpace, int scoreHeight, int spacing)
{
    const auto& players = _client.get_players();
    _game_over_scores_text.clear();
    int index = 1;

    for (const auto& player : players) {
        int playerId = player.first;
        int score = _client.get_player_score(playerId);
        sf::Text scoreText;
        scoreText.setFont(_font2);

        std::string scoreStr;
        if (playerId == _client.get_clientId()) {
            scoreStr = "You: " + std::to_string(score);
        } else {
            scoreStr = "Player " + std::to_string(index) + ": " + std::to_string(score);
        }
        scoreText.setString(scoreStr);
        scoreText.setCharacterSize(35);
        if (playerId == bestScorePlayerId) {
            scoreText.setFillColor(sf::Color(255, 215, 0));
        } else {
            scoreText.setFillColor(sf::Color::White);
        }
        scoreText.setPosition(
            (_window.getSize().x - scoreText.getLocalBounds().width) / 2,
            startY + headerSpace + (index - 1) * (scoreHeight + spacing) + 20
        );
        _game_over_scores_text[playerId] = scoreText;
        if (playerId == bestScorePlayerId) {
            _star_sprite.setPosition(
                (_window.getSize().x - scoreText.getLocalBounds().width) / 2 - 50,
                startY + headerSpace + (index - 1) * (scoreHeight + spacing) + 40
            );
            static float rotation = 0.0f;
            rotation += 0.1f;
            _star_sprite.setRotation(rotation);
        }
        index++;
    }
}

void Game::setupReturnButton(int startY, int totalHeight)
{
    _button_background.setSize(sf::Vector2f(300, 60));
    _button_background.setPosition(
        (_window.getSize().x - 300) / 2,
        startY + totalHeight + 60
    );
    _return_menu_button.setFont(_font);
    _return_menu_button.setString("Return to Menu");
    _return_menu_button.setCharacterSize(30);
    _return_menu_button.setPosition(
        (_window.getSize().x - _return_menu_button.getLocalBounds().width) / 2,
        startY + totalHeight + 70
    );
}

void Game::drawGameOverElements(int bestScorePlayerId)
{
    _window.draw(_game_over_text);
    for (const auto& [id, scoreText] : _game_over_scores_text) {
        _window.draw(scoreText);
        if (id == bestScorePlayerId) {
            _window.draw(_star_sprite);
        }
    }
    _window.draw(_button_background);
    _window.draw(_return_menu_button);
}

void Game::render_game_over()
{
    _window.clear();
    _window.draw(_background);

    setupGameOverTitle();
    const auto& players = _client.get_players();
    int bestScorePlayerId = findBestPlayer();
    int scoreHeight = 40;
    int spacing = 20;
    int headerSpace = 60;
    int footerSpace = 40;
    int totalHeight = players.size() * (scoreHeight + spacing) + headerSpace + footerSpace;
    int startY = (_window.getSize().y / 2) - (totalHeight / 2);

    setupScoreTable(startY, totalHeight);
    setupPlayerScores(bestScorePlayerId, startY, headerSpace, scoreHeight, spacing);
    setupReturnButton(startY, totalHeight);
    drawGameOverElements(bestScorePlayerId);
    _window.display();
}
