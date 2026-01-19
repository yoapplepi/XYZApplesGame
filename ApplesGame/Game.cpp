#include "Game.h"
#include <cstdlib>

namespace ApplesGame
{
    void resetGame(Player& player, std::vector<Apple>& apples, std::vector<Rock>& rocks,
        sf::Texture& rockTexture, sf::Texture& appleTexture,
        int& score, bool& firstSession, GameMode& mode)
    {
        player.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f };
        player.speed = INITIAL_SPEED;
        player.direction = PlayerDirection::Right;
        score = 0;

        initRocks(rocks, rockTexture, player);

        int appleCount = MIN_APPLES + rand() % (MAX_APPLES - MIN_APPLES + 1);

        if (mode.isFiniteApples())
        {
            mode.totalApples = appleCount;
            mode.applesRemaining = appleCount;
        }
        else
        {
            mode.totalApples = 0;
            mode.applesRemaining = 0;
        }

        initApples(apples, appleTexture, appleCount);

        firstSession = false;
    }
}