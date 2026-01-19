#include "Player.h"

namespace ApplesGame
{
    void initPlayer(Player& player)
    {
        player.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f };
        player.speed = INITIAL_SPEED;
        player.direction = PlayerDirection::Right;

        if (!player.texture.loadFromFile(RESOURCES_PATH + "player.png"))
        {
            sf::Image img;
            img.create(50, 50, sf::Color::Red);
            player.texture.loadFromImage(img);
        }
        player.sprite.setTexture(player.texture);
        player.sprite.setOrigin(PLAYER_SIZE / 2.f, PLAYER_SIZE / 2.f);
        player.sprite.setScale(PLAYER_SIZE / player.texture.getSize().x,
            PLAYER_SIZE / player.texture.getSize().y);
    }

    void updatePlayerInput(Player& player)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            player.direction = PlayerDirection::Right;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            player.direction = PlayerDirection::Up;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            player.direction = PlayerDirection::Left;
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            player.direction = PlayerDirection::Down;
    }

    void updatePlayerMovement(Player& player, float deltaTime, const GameMode& mode)
    {
        if (mode.hasAcceleration())
        {
            player.speed += ACCELERATION * deltaTime;
        }

        switch (player.direction)
        {
        case PlayerDirection::Right:
            player.position.x += player.speed * deltaTime;
            player.sprite.setRotation(0.f);
            break;
        case PlayerDirection::Up:
            player.position.y -= player.speed * deltaTime;
            player.sprite.setRotation(270.f);
            break;
        case PlayerDirection::Left:
            player.position.x -= player.speed * deltaTime;
            player.sprite.setRotation(180.f);
            break;
        case PlayerDirection::Down:
            player.position.y += player.speed * deltaTime;
            player.sprite.setRotation(90.f);
            break;
        }
    }

    void applySpeedBoost(Player& player, float boost)
    {
        player.speed += boost;
    }

    bool checkPlayerOutOfBounds(const Player& player)
    {
        float halfSize = PLAYER_SIZE / 2.f;

        return player.position.x - halfSize < 0 ||
            player.position.x + halfSize > SCREEN_WIDTH ||
            player.position.y - halfSize < 0 ||
            player.position.y + halfSize > SCREEN_HEIGHT;
    }

    void drawPlayer(sf::RenderWindow& window, Player& player)
    {
        player.sprite.setPosition(player.position.x, player.position.y);
        window.draw(player.sprite);
    }
}