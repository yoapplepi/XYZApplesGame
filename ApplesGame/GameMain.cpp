#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <ctime>

#include "Constants.h" 
#include "Apple.h"     
#include "Rock.h"      
#include "Player.h"
#include "Game.h"
#include "GameLogic.h"
#include "UI.h"

using namespace ApplesGame;

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples Game - XYZ Edition");

    sf::Font font;
    if (!font.loadFromFile(RESOURCES_PATH + "font.ttf")) 
    {
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    }

    sf::Texture appleTexture, rockTexture;

    Player player;
    initPlayer(player);

    std::vector<Apple> apples;
    std::vector<Rock> rocks;

    int score = 0;
    bool firstSession = true;
    GameMode gameMode;

    std::vector<GameStateType> stateStack;
    stateStack.push_back(GameStateType::MainMenu);

    float gameOverTimer = 0.f;
    sf::Clock gameClock;
    float lastTime = 0.f;

    globalRecordsManager.init();

    sf::SoundBuffer eatBuf, crashBuf;
    sf::Sound eatSound, crashSound;
    if (eatBuf.loadFromFile(RESOURCES_PATH + "eat.wav")) eatSound.setBuffer(eatBuf);
    if (crashBuf.loadFromFile(RESOURCES_PATH + "crash.wav")) crashSound.setBuffer(crashBuf);

    while (window.isOpen())
    {
        float currentTime = gameClock.getElapsedTime().asSeconds();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                GameStateType topState = stateStack.back();

                if (topState == GameStateType::Playing) 
                {
                    stateStack.push_back(GameStateType::PauseMenu); 
                }
                else if (topState == GameStateType::RecordsTable) 
                {
                    stateStack.pop_back(); 
                }
                else if (topState == GameStateType::PauseMenu) 
                {
                    stateStack.pop_back(); 
                }
            }
        }

        GameStateType currentState = stateStack.back();

        if (currentState == GameStateType::MainMenu)
        {
            handleModeSelection(gameMode, stateStack);

            if (stateStack.back() == GameStateType::Playing)
            {
                score = 0;
                initPlayer(player);
                int appleCount = MIN_APPLES + rand() % (MAX_APPLES - MIN_APPLES + 1);
                initApples(apples, appleTexture, appleCount);
                initRocks(rocks, rockTexture, player);

                if (gameMode.isFiniteApples()) 
                {
                    gameMode.totalApples = appleCount;
                    gameMode.applesRemaining = appleCount;
                }
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) 
            {
                stateStack.push_back(GameStateType::RecordsTable);
            }
        }
        else if (currentState == GameStateType::Playing)
        {
            updatePlaying(player, apples, rocks, score, stateStack, gameOverTimer, eatSound, crashSound, deltaTime, gameMode, globalRecordsManager);
        }
        else if (currentState == GameStateType::PauseMenu)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::P)) 
            {
                stateStack.pop_back(); 
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::M)) 
            {
                stateStack.clear();
                stateStack.push_back(GameStateType::MainMenu); 
            }
        }
        else if (currentState == GameStateType::GameOver || currentState == GameStateType::Victory)
        {
            updateGameOver(player, apples, rocks, rockTexture, appleTexture, score, firstSession, stateStack, gameOverTimer, deltaTime, gameMode);
        }

        window.clear();

        if (currentState == GameStateType::MainMenu)
        {
            drawModeSelection(window, font, gameMode);
        }

        else if (currentState == GameStateType::RecordsTable)
        {
            drawRecordsTable(window, font, globalRecordsManager);
        }

        else
        {
            drawApples(window, apples);
            drawRocks(window, rocks);
            drawPlayer(window, player);
            drawUI(window, font, score, currentState, gameMode, globalRecordsManager);

            if (currentState == GameStateType::PauseMenu)
            {
                drawPauseMenu(window, font);
            }
        }

        window.display();
    }

    return 0;
}