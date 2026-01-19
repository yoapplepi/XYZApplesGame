#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Constants.h"
#include "Player.h"

namespace ApplesGame
{
    struct Rock
    {
        Position2D position;
        sf::Sprite sprite;
    };

    void initRocks(std::vector<Rock>& rocks, sf::Texture& rockTexture, const Player& player);
    bool checkRockCollision(const Player& player, const Rock& rock);
    void drawRocks(sf::RenderWindow& window, const std::vector<Rock>& rocks);
}