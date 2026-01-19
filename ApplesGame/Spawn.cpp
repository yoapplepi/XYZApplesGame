#include "Spawn.h"
#include <cstdlib>
#include <cmath>

namespace ApplesGame
{
    bool isSafeDistance(const Position2D& pos1, const Position2D& pos2, float minDistance)
    {
        float dx = pos1.x - pos2.x;
        float dy = pos1.y - pos2.y;
        float distanceSquared = dx * dx + dy * dy;
        float minDistanceSquared = minDistance * minDistance;

        return distanceSquared >= minDistanceSquared;
    }

    Position2D generateSafeApplePosition(const Player& player,
        const std::vector<Rock>& rocks,
        const Position2D occupiedPositions[],
        int numOccupied)
    {
        const float MIN_DISTANCE_FROM_PLAYER = 100.f;
        const float MIN_DISTANCE_FROM_ROCK = 60.f;
        const float MIN_DISTANCE_FROM_APPLE = 40.f;
        const int MAX_ATTEMPTS = 50;

        for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt)
        {
            Position2D newPos = {
                APPLE_SIZE + rand() / (float)RAND_MAX * (SCREEN_WIDTH - 2 * APPLE_SIZE),
                APPLE_SIZE + rand() / (float)RAND_MAX * (SCREEN_HEIGHT - 2 * APPLE_SIZE)
            };

            bool isSafe = true;

            if (!isSafeDistance(newPos, player.position, MIN_DISTANCE_FROM_PLAYER))
            {
                isSafe = false;
                continue;
            }

            for (const auto& rock : rocks)
            {
                if (!isSafeDistance(newPos, rock.position, MIN_DISTANCE_FROM_ROCK))
                {
                    isSafe = false;
                    break;
                }
            }

            if (!isSafe) 
                continue;

            for (int i = 0; i < numOccupied; ++i)
            {
                if (!isSafeDistance(newPos, occupiedPositions[i], MIN_DISTANCE_FROM_APPLE))
                {
                    isSafe = false;
                    break;
                }
            }

            if (isSafe)
            {
                return newPos;
            }
        }

        return {
            APPLE_SIZE + rand() / (float)RAND_MAX * (SCREEN_WIDTH - 2 * APPLE_SIZE),
            APPLE_SIZE + rand() / (float)RAND_MAX * (SCREEN_HEIGHT - 2 * APPLE_SIZE)
        };
    }

    Position2D generateSafeRockPosition(const Player& player,
        const std::vector<Rock>& existingRocks)
    {
        const float MIN_DISTANCE_FROM_PLAYER = 150.f;
        const float MIN_DISTANCE_FROM_ROCK = 80.f;
        const int MAX_ATTEMPTS = 50;

        for (int attempt = 0; attempt < MAX_ATTEMPTS; ++attempt)
        {
            Position2D newPos = {
                ROCK_SIZE + rand() / (float)RAND_MAX * (SCREEN_WIDTH - 2 * ROCK_SIZE),
                ROCK_SIZE + rand() / (float)RAND_MAX * (SCREEN_HEIGHT - 2 * ROCK_SIZE)
            };

            bool isSafe = true;

            if (!isSafeDistance(newPos, player.position, MIN_DISTANCE_FROM_PLAYER))
            {
                isSafe = false;
                continue;
            }

            // Проверка расстояния от других камней
            for (const auto& rock : existingRocks)
            {
                if (!isSafeDistance(newPos, rock.position, MIN_DISTANCE_FROM_ROCK))
                {
                    isSafe = false;
                    break;
                }
            }

            if (isSafe)
            {
                return newPos;
            }
        }

        return 
        {
            ROCK_SIZE + rand() / (float)RAND_MAX * (SCREEN_WIDTH - 2 * ROCK_SIZE),
            ROCK_SIZE + rand() / (float)RAND_MAX * (SCREEN_HEIGHT - 2 * ROCK_SIZE)
        };
    }
}