#include "UI.h"
#include <sstream>
#include <algorithm>
#include <map>

namespace ApplesGame
{
    RecordsManager globalRecordsManager;

    void RecordsManager::init()
    {
        recordsTable = { {"John", 80}, {"Jane", 40}, {"Alice", 26}, {"Bob", 20} };
    }

    void RecordsManager::submitScore(const std::string& name, int score)
    {
        recordsTable[name] = std::max(recordsTable[name], score);
    }

    std::vector<ScoreRecord> RecordsManager::getTopRecords(int n)
    {
        std::multimap<int, std::string> sortedRecords;
        for (const auto& item : recordsTable) {
            sortedRecords.insert({ item.second, item.first });
        }

        std::vector<ScoreRecord> top;
        int count = 0;
        for (auto it = sortedRecords.rbegin(); it != sortedRecords.rend() && count < n; ++it) 
        {
            top.push_back({ it->second, it->first });
            count++;
        }

        return top;
    }

    void drawPauseMenu(sf::RenderWindow& window, const sf::Font& font) 
    {
        sf::RectangleShape overlay(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
        overlay.setFillColor(sf::Color(0, 0, 0, 150)); 
        window.draw(overlay);

        sf::Text text("PAUSE\n\n1. Resume (P)\n2. Back to Menu (M)", font, 35);
        text.setOrigin(text.getLocalBounds().width / 2, text.getLocalBounds().height / 2);
        text.setPosition(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
        window.draw(text);
    }
    void drawRecordsTable(sf::RenderWindow& window, const sf::Font& font, RecordsManager& manager)
    {
        sf::Text titleText("BEST RECORDS", font, 50);
        titleText.setOrigin(titleText.getLocalBounds().width / 2, titleText.getLocalBounds().height / 2);
        titleText.setPosition(SCREEN_WIDTH / 2, 100);
        window.draw(titleText);
        std::stringstream ss;
        auto topRecords = manager.getTopRecords(10);
        for (size_t i = 0; i < topRecords.size(); ++i)
        {
            ss << i + 1 << ". " << topRecords[i].name << ": " << topRecords[i].score << "\n";
        }

        ss << "\nESC - Back to Menu";
        sf::Text tableText;
        tableText.setFont(font);
        tableText.setCharacterSize(30);
        tableText.setFillColor(sf::Color::Yellow);
        tableText.setString(ss.str());
        sf::FloatRect tableBounds = tableText.getLocalBounds();
        tableText.setOrigin(tableBounds.width / 2, 0);
        tableText.setPosition(SCREEN_WIDTH / 2, 180);
        window.draw(tableText);
	}

    void drawModeSelection(sf::RenderWindow& window, const sf::Font& font, const GameMode& mode)
    {
        sf::Text titleText;
        titleText.setFont(font);
        titleText.setCharacterSize(60);
        titleText.setFillColor(sf::Color::White);
        titleText.setString("SELECT GAME MODE");
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
        titleText.setPosition(SCREEN_WIDTH / 2, 100);
        window.draw(titleText);

        std::stringstream ss;
        ss << "Press keys to toggle modes:\n\n";
        ss << "1 - " << (mode.isFiniteApples() ? "[X]" : "[ ]") << " Finite Apples Mode\n";
        ss << "2 - " << (mode.hasAcceleration() ? "[X]" : "[ ]") << " Acceleration Mode\n";
        ss << "3 - " << (!mode.hasAcceleration() ? "[X]" : "[ ]") << " Constant Speed Mode\n\n";
        ss << (mode.isFiniteApples() ? "Mode: Win by eating all apples\n\n" : "Mode: Infinite survival\n\n");
        ss << "SPACE - Start Game\nESC - Exit";

        sf::Text menuText;
        menuText.setFont(font);
        menuText.setCharacterSize(25);
        menuText.setFillColor(sf::Color(200, 200, 200));
        menuText.setString(ss.str());
        sf::FloatRect menuBounds = menuText.getLocalBounds();
        menuText.setOrigin(menuBounds.width / 2, 0);
        menuText.setPosition(SCREEN_WIDTH / 2, 220);
        window.draw(menuText);
    }

    void drawUI(sf::RenderWindow& window, const sf::Font& font, int score,
        GameStateType state, const GameMode& mode, RecordsManager& manager)
    {
        sf::Text scoreText;
        scoreText.setFont(font);
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(sf::Color::Green);
        scoreText.setString("Score: " + std::to_string(score));
        scoreText.setPosition(10.f, 10.f);
        window.draw(scoreText);

        if (state == GameStateType::GameOver || state == GameStateType::Victory)
        {
            sf::RectangleShape overlay(sf::Vector2f((float)SCREEN_WIDTH, (float)SCREEN_HEIGHT));
            overlay.setFillColor(sf::Color(0, 0, 0, 200));
            window.draw(overlay);

            sf::Text endTitle;
            endTitle.setFont(font);
            endTitle.setCharacterSize(60);
            endTitle.setFillColor(state == GameStateType::Victory ? sf::Color::Green : sf::Color::Red);
            endTitle.setString(state == GameStateType::Victory ? "VICTORY!" : "GAME OVER");
            sf::FloatRect etBounds = endTitle.getLocalBounds();
            endTitle.setOrigin(etBounds.width / 2.f, etBounds.height / 2.f);
            endTitle.setPosition(SCREEN_WIDTH / 2.f, 100.f);
            window.draw(endTitle);

            std::stringstream ss;
            ss << "--- BEST RESULTS ---\n\n";
            auto topRecords = manager.getTopRecords(5);
            for (size_t i = 0; i < topRecords.size(); ++i)
            {
                ss << i + 1 << ". " << topRecords[i].name << ": " << topRecords[i].score << "\n";
            }
            ss << "\nSPACE - Restart Game\nESC - Exit";

            sf::Text tableText;
            tableText.setFont(font);
            tableText.setCharacterSize(25);
            tableText.setFillColor(sf::Color(255, 215, 0));
            tableText.setString(ss.str());
            sf::FloatRect tableBounds = tableText.getLocalBounds();
            tableText.setOrigin(tableBounds.width / 2.f, 0.f);
            tableText.setPosition(SCREEN_WIDTH / 2.f, 220.f);
            window.draw(tableText);
        }
    }
}