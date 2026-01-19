#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <unordered_map>
#include <map>
#include "Constants.h"
#include "Mode.h"

namespace ApplesGame
{
    enum class GameStateType
    {
        None,
        MainMenu,
        Playing,
        PauseMenu,
        RecordsTable,
        GameOver,
        Victory
    };

    struct ScoreRecord
    {
        std::string name;
        int score;
    };

    struct RecordsManager
    {
        std::unordered_map<std::string, int> recordsTable;
        void init();
        void submitScore(const std::string& name, int score);
        std::vector<ScoreRecord> getTopRecords(int n);
    };

    extern RecordsManager globalRecordsManager;

    void drawUI(sf::RenderWindow& window, const sf::Font& font, int score,
        GameStateType state, const GameMode& mode, RecordsManager& manager);
    void drawModeSelection(sf::RenderWindow& window, const sf::Font& font, const GameMode& mode);
    void drawExitDialog(sf::RenderWindow& window, const sf::Font& font);
    void drawPauseMenu(sf::RenderWindow& window, const sf::Font& font);
	void drawRecordsTable(sf::RenderWindow& window, const sf::Font& font, RecordsManager& manager);
}