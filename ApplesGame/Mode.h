#pragma once
#include <cstdint>

namespace ApplesGame
{
    enum GameModeFlags : uint8_t
    {
        MODE_FINITE_APPLES = 1 << 0,
        MODE_ACCELERATION = 1 << 1
    };

    struct GameMode
    {
        uint8_t flags = 0;
        int totalApples = 0;
        int applesRemaining = 0;

        bool hasFlag(GameModeFlags flag) const { return (flags & flag) != 0; }
        void toggleFlag(GameModeFlags flag) { flags ^= flag; }

        bool isFiniteApples() const { return hasFlag(MODE_FINITE_APPLES); }
        bool hasAcceleration() const { return hasFlag(MODE_ACCELERATION); }
    };
}