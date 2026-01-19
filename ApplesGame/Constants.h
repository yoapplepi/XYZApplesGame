#pragma once
#include <string>

namespace ApplesGame
{
    const std::string RESOURCES_PATH = "Resources/";
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;
    const float INITIAL_SPEED = 100.f;
    const float SPEED_INCREMENT = 10.0f;
    const float PLAYER_SIZE = 40.f;
    const float ACCELERATION = 20.f;
    const int MAX_APPLES = 30;
    const int MIN_APPLES = 10;
    const float APPLE_SIZE = 30.f;
    const float RESTART_DELAY = 3.0f;
    const int NUM_ROCKS = 5;
    const float ROCK_SIZE = 40.f;
    const int POINTS_PER_APPLE = 10;
    const float APPLE_SPEED_BOOST = 15.f;

    struct Vector2D
    {
        float x = 0;
        float y = 0;
    };

    enum class PlayerDirection
    {
        Right = 0,
        Up,
        Left,
        Down
    };

    enum class GameState
    {
        ModeSelection,
        Playing,
        GameOver,
        Victory
    };

    typedef Vector2D Position2D;
}