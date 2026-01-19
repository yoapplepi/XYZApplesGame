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
    // 1. Инициализация рандома
    srand(static_cast<unsigned>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples Game - XYZ Edition");

    // 2. Ресурсы
    sf::Font font;
    if (!font.loadFromFile(RESOURCES_PATH + "font.ttf")) {
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
    }

    sf::Texture appleTexture, rockTexture;

    // 3. Сущности
    Player player;
    initPlayer(player);

    std::vector<Apple> apples;
    std::vector<Rock> rocks;

    int score = 0;
    bool firstSession = true;
    GameMode gameMode;

    // 4. Стек состояний (Задание 2 + финальные правки)
    std::vector<GameStateType> stateStack;
    stateStack.push_back(GameStateType::MainMenu);

    float gameOverTimer = 0.f;
    sf::Clock gameClock;
    float lastTime = 0.f;

    // 5. Таблица рекордов (Задание 5)
    globalRecordsManager.init();

    // 6. Звуки
    sf::SoundBuffer eatBuf, crashBuf;
    sf::Sound eatSound, crashSound;
    if (eatBuf.loadFromFile(RESOURCES_PATH + "eat.wav")) eatSound.setBuffer(eatBuf);
    if (crashBuf.loadFromFile(RESOURCES_PATH + "crash.wav")) crashSound.setBuffer(crashBuf);

    // ОСНОВНОЙ ЦИКЛ ИГРЫ
    while (window.isOpen())
    {
        float currentTime = gameClock.getElapsedTime().asSeconds();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed) window.close();

            // ОБРАБОТКА НАЖАТИЯ ESC
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
            {
                GameStateType topState = stateStack.back();

                if (topState == GameStateType::Playing) {
                    stateStack.push_back(GameStateType::PauseMenu); // Пауза поверх игры
                }
                else if (topState == GameStateType::RecordsTable) {
                    stateStack.pop_back(); // Возврат из рекордов в меню
                }
                else if (topState == GameStateType::PauseMenu) {
                    stateStack.pop_back(); // Снять паузу по Esc
                }
            }
        }

        GameStateType currentState = stateStack.back();

        // --- ЛОГИКА ОБНОВЛЕНИЯ (FSM) ---
        if (currentState == GameStateType::MainMenu)
        {
            handleModeSelection(gameMode, stateStack);

            // Если перешли в игру, сбрасываем всё
            if (stateStack.back() == GameStateType::Playing)
            {
                score = 0;
                initPlayer(player);
                int appleCount = MIN_APPLES + rand() % (MAX_APPLES - MIN_APPLES + 1);
                initApples(apples, appleTexture, appleCount);
                initRocks(rocks, rockTexture, player);

                if (gameMode.isFiniteApples()) {
                    gameMode.totalApples = appleCount;
                    gameMode.applesRemaining = appleCount;
                }
            }

            // Переход в таблицу рекордов из меню на кнопку R
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::R)) {
                stateStack.push_back(GameStateType::RecordsTable);
            }
        }
        else if (currentState == GameStateType::Playing)
        {
            updatePlaying(player, apples, rocks, score, stateStack, gameOverTimer, eatSound, crashSound, deltaTime, gameMode, globalRecordsManager);
        }
        else if (currentState == GameStateType::PauseMenu)
        {
            // Логика меню паузы
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::P)) {
                stateStack.pop_back(); // Продолжить
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::M)) {
                stateStack.clear();
                stateStack.push_back(GameStateType::MainMenu); // В главное меню
            }
        }
        else if (currentState == GameStateType::GameOver || currentState == GameStateType::Victory)
        {
            updateGameOver(player, apples, rocks, rockTexture, appleTexture, score, firstSession, stateStack, gameOverTimer, deltaTime, gameMode);
        }

        // --- ОТРИСОВКА ---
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
            // Рисуем игровой мир для состояний Игра, Пауза, Победа/Проигрыш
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