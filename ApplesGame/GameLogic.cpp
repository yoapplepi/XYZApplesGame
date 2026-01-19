#include "GameLogic.h"
#include "Game.h"
#include <SFML/Window/Keyboard.hpp>
#include "UI.h"

namespace ApplesGame
{
    void onPlayerDeath(int score, std::vector<GameStateType>& stack, float& gameOverTimer,
        sf::Sound& crashSound, RecordsManager& manager)
    {
        crashSound.play();
        stack.push_back(GameStateType::GameOver);
        gameOverTimer = 0.f;
        manager.submitScore("Player", score);
    }

    void handleModeSelection(GameMode& mode, std::vector<GameStateType>& stack)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) exit(0);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
        {
            mode.toggleFlag(MODE_FINITE_APPLES);
            sf::sleep(sf::milliseconds(250));
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
        {
            if (!mode.hasAcceleration()) mode.toggleFlag(MODE_ACCELERATION);
            sf::sleep(sf::milliseconds(250));
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
        {
            if (mode.hasAcceleration()) mode.toggleFlag(MODE_ACCELERATION);
            sf::sleep(sf::milliseconds(250));
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
        {
            stack.push_back(GameStateType::Playing);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) 
        { 
            stack.push_back(GameStateType::RecordsTable);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) 
        {
            stack.push_back(GameStateType::Playing);
        }
    }

    void handleCollisions(Player& player, std::vector<Apple>& apples,
        const std::vector<Rock>& rocks, int& score,
        std::vector<GameStateType>& stack, float& gameOverTimer,
        sf::Sound& eatSound, sf::Sound& crashSound,
        GameMode& mode, RecordsManager& manager)
    {
        for (auto& apple : apples)
        {
            if (!apple.isEaten && checkAppleCollision(player, apple))
            {
                apple.isEaten = true;
                score += POINTS_PER_APPLE;
                if (mode.hasAcceleration()) applySpeedBoost(player, APPLE_SPEED_BOOST);

                if (mode.isFiniteApples())
                {
                    mode.applesRemaining--;
                    if (mode.applesRemaining <= 0)
                    {
                        onPlayerDeath(score, stack, gameOverTimer, eatSound, manager);
                        stack.back() = GameStateType::Victory;
                    }
                }
                else respawnApple(apple, player, rocks, apples);
                eatSound.play();
            }
        }

        if (checkPlayerOutOfBounds(player))
        {
            onPlayerDeath(score, stack, gameOverTimer, crashSound, manager);
            return;
        }

        for (const auto& rock : rocks)
        {
            if (checkRockCollision(player, rock))
            {
                onPlayerDeath(score, stack, gameOverTimer, crashSound, manager);
                return;
            }
        }
    }

    void updatePlaying(Player& player, std::vector<Apple>& apples,
        const std::vector<Rock>& rocks, int& score,
        std::vector<GameStateType>& stack, float& gameOverTimer,
        sf::Sound& eatSound, sf::Sound& crashSound,
        float deltaTime, GameMode& mode, RecordsManager& manager)
    {
        updatePlayerInput(player);
        updatePlayerMovement(player, deltaTime, mode);
        handleCollisions(player, apples, rocks, score, stack, gameOverTimer, eatSound, crashSound, mode, manager);
    }

    void updateGameOver(Player& player, std::vector<Apple>& apples,
        std::vector<Rock>& rocks, sf::Texture& rockTexture,
        sf::Texture& appleTexture, int& score, bool& firstSession,
        std::vector<GameStateType>& stack, float& gameOverTimer,
        float deltaTime, GameMode& mode)
    {
        gameOverTimer += deltaTime;
        if (gameOverTimer >= RESTART_DELAY)
        {
            stack.clear();
            stack.push_back(GameStateType::MainMenu);
        }
    }
}