#pragma once
#include <SFML/Audio.hpp>
#include <vector>
#include "Player.h"
#include "Apple.h"
#include "Rock.h"
#include "Constants.h"
#include "Mode.h"
#include "UI.h" 

namespace ApplesGame
{
    void handleModeSelection(GameMode& mode, std::vector<GameStateType>& stack);

    void handleCollisions(Player& player, std::vector<Apple>& apples,
        const std::vector<Rock>& rocks, int& score,
        std::vector<GameStateType>& stack, float& gameOverTimer,
        sf::Sound& eatSound, sf::Sound& crashSound,
        GameMode& mode, RecordsManager& manager);

    void updatePlaying(Player& player, std::vector<Apple>& apples,
        const std::vector<Rock>& rocks, int& score,
        std::vector<GameStateType>& stack, float& gameOverTimer,
        sf::Sound& eatSound, sf::Sound& crashSound,
        float deltaTime, GameMode& mode, RecordsManager& manager);

    void updateGameOver(Player& player, std::vector<Apple>& apples,
        std::vector<Rock>& rocks, sf::Texture& rockTexture,
        sf::Texture& appleTexture, int& score, bool& firstSession,
        std::vector<GameStateType>& stack, float& gameOverTimer,
        float deltaTime, GameMode& mode);
}