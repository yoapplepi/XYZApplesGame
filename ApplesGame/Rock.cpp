#include "Rock.h"
#include "Spawn.h"
#include <cstdlib>

namespace ApplesGame
{
    void initRocks(std::vector<Rock>& rocks, sf::Texture& rockTexture, const Player& player)
    {
        if (!rockTexture.loadFromFile(RESOURCES_PATH + "rock.png"))
        {
            sf::Image img;
            img.create(32, 32, sf::Color(100, 100, 100));
            rockTexture.loadFromImage(img);
        }

        rocks.clear();
        for (int i = 0; i < NUM_ROCKS; ++i)
        {
            Rock rock;
            rock.position = generateSafeRockPosition(player, rocks);
            rock.sprite.setTexture(rockTexture);
            rock.sprite.setOrigin(ROCK_SIZE / 2.f, ROCK_SIZE / 2.f);
            rock.sprite.setScale(ROCK_SIZE / rockTexture.getSize().x,
                ROCK_SIZE / rockTexture.getSize().y);
            rocks.push_back(rock);
        }
    }


    bool checkRockCollision(const Player& player, const Rock& rock)
    {
        return player.position.x + PLAYER_SIZE / 2.f > rock.position.x - ROCK_SIZE / 2.f &&
            player.position.x - PLAYER_SIZE / 2.f < rock.position.x + ROCK_SIZE / 2.f &&
            player.position.y + PLAYER_SIZE / 2.f > rock.position.y - ROCK_SIZE / 2.f &&
            player.position.y - PLAYER_SIZE / 2.f < rock.position.y + ROCK_SIZE / 2.f;
    }

    void drawRocks(sf::RenderWindow& window, const std::vector<Rock>& rocks)
    {
        for (const auto& rock : rocks)
        {
            sf::Sprite sprite = rock.sprite;
            sprite.setPosition(rock.position.x, rock.position.y);
            window.draw(sprite);
        }
    }
}