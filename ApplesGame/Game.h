#pragma once
#include "Player.h"
#include "Apple.h"
#include "Rock.h"
#include "Mode.h"
#include <vector>

namespace ApplesGame
{
    void resetGame(Player& player, std::vector<Apple>& apples, std::vector<Rock>& rocks,
        sf::Texture& rockTexture, sf::Texture& appleTexture,
        int& score, bool& firstSession, GameMode& mode);
}