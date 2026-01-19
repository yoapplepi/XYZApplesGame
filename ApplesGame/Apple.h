#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Player.h"
#include <vector>

namespace ApplesGame
{
    struct Rock;

    struct Apple
    {
        Position2D position;
        bool isEaten;
        sf::Sprite sprite;
    };

    void initApples(std::vector<Apple>& apples, sf::Texture& appleTexture, int count);

    void respawnApple(Apple& apple, const Player& player,
        const std::vector<Rock>& rocks,
        const std::vector<Apple>& apples);

    bool checkAppleCollision(const Player& player, const Apple& apple);
    void drawApples(sf::RenderWindow& window, const std::vector<Apple>& apples);

    int countActiveApples(const std::vector<Apple>& apples);
}