#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Overall_Data.h"
#include "Texture.h"
#include "Tile.h"
#include "LeaderboardScreen.h"

using namespace std;

class GameScreen : public Overall_Data {
public:
    GameScreen();
    GameScreen(const string& message, int colCount, int rowCount, int mineCount, string playerName, std::chrono::seconds total_time);
    void DisplayBackground() override;
    void switchPausePlay(const sf::Vector2i& mousePos);
    void getClock(sf::RenderWindow& window);
    void startClock();

private:
    LeaderboardScreen leaderboardScreen;
    sf::RenderWindow leaderboardScreenWindow;
    void createBoard();
    void placeMines();
    void debugMineField(const sf::Vector2i& mousePos);
    void placeFlags(const sf::Vector2i& mousePos);
    void adjustCounter(sf::RenderWindow& window);
    void numberedTiles(int x, int y);
    void resetGame();
    bool checkGameWon();
    void switchLeaderboardScreen(const sf::Vector2i& mousePos);
    void pauseClock();

    bool gameWon;
    bool gameLost;
    bool clockRunning;
    bool leaderboardShowing;
    int minutes;
    int seconds;
    int flaggedCount;
    string message;
    bool playingGame;
    bool debugging;
    vector<vector<Tile>> board;
    Texture textures;
    int remainingFlags;
    chrono::time_point<chrono::high_resolution_clock> start_time;
    chrono::duration<double> paused_duration;
    chrono::time_point<chrono::high_resolution_clock> pause_time;
    chrono::seconds paused;
};

