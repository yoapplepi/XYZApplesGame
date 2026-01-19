#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Mode.h"

namespace ApplesGame
{
    struct Player
    {
        Position2D position;
        float speed;
        PlayerDirection direction;
        sf::Sprite sprite;
        sf::Texture texture;
    };

    void initPlayer(Player& player);
    void updatePlayerInput(Player& player);
    void updatePlayerMovement(Player& player, float deltaTime,const GameMode& Mode);
    void applySpeedBoost(Player& player, float boost);  // Новая функция
    bool checkPlayerOutOfBounds(const Player& player);
    void drawPlayer(sf::RenderWindow& window, Player& player);
}