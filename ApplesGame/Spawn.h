#pragma once
#include "Constants.h"
#include "Player.h"
#include "Rock.h"
#include <vector>

namespace ApplesGame
{
    bool isSafeDistance(const Position2D& pos1, const Position2D& pos2, float minDistance);

    Position2D generateSafeApplePosition(const Player& player,
        const std::vector<Rock>& rocks,
        const Position2D occupiedPositions[],
        int numOccupied);

    Position2D generateSafeRockPosition(const Player& player,
        const std::vector<Rock>& existingRocks);
}