#include "Apple.h"
#include "Rock.h"
#include "Spawn.h"
#include <cstdlib>

namespace ApplesGame
{
    void initApples(std::vector<Apple>& apples, sf::Texture& appleTexture, int count)
    {
        if (!appleTexture.loadFromFile(RESOURCES_PATH + "apple.png"))
        {
            sf::Image img;
            img.create(32, 32, sf::Color::Green);
            appleTexture.loadFromImage(img);
        }

        apples.clear();
        apples.resize(count);

        for (int i = 0; i < count; ++i)
        {
            apples[i].isEaten = false;
            apples[i].position = {
                rand() / (float)RAND_MAX * SCREEN_WIDTH,
                rand() / (float)RAND_MAX * SCREEN_HEIGHT
            };
            apples[i].sprite.setTexture(appleTexture);
            apples[i].sprite.setOrigin(APPLE_SIZE / 2.f, APPLE_SIZE / 2.f);
            apples[i].sprite.setScale(APPLE_SIZE / appleTexture.getSize().x,
                APPLE_SIZE / appleTexture.getSize().y);
        }
    }

    void respawnApple(Apple& apple, const Player& player,
        const std::vector<Rock>& rocks,
        const std::vector<Apple>& apples)
    {
        apple.isEaten = false;

        // Собираем позиции других яблок
        std::vector<Position2D> occupiedPositions;

        for (const auto& other : apples)
        {
            if (!other.isEaten && &other != &apple)
            {
                occupiedPositions.push_back(other.position);
            }
        }

        apple.position = generateSafeApplePosition(player, rocks,
            occupiedPositions.data(),
            occupiedPositions.size());
    }

    bool checkAppleCollision(const Player& player, const Apple& apple)
    {
        if (apple.isEaten) return false;

        float dx = player.position.x - apple.position.x;
        float dy = player.position.y - apple.position.y;
        float squareDistance = dx * dx + dy * dy;
        float squareRadiusSum = (APPLE_SIZE + PLAYER_SIZE) * (APPLE_SIZE + PLAYER_SIZE) / 4;

        return squareDistance <= squareRadiusSum;
    }

    void drawApples(sf::RenderWindow& window, const std::vector<Apple>& apples)
    {
        for (const auto& apple : apples)
        {
            if (!apple.isEaten)
            {
                sf::Sprite sprite = apple.sprite;
                sprite.setPosition(apple.position.x, apple.position.y);
                window.draw(sprite);
            }
        }
    }

    int countActiveApples(const std::vector<Apple>& apples)
    {
        int count = 0;
        for (const auto& apple : apples)
        {
            if (!apple.isEaten)
            {
                count++;
            }
        }
        return count;
    }
}