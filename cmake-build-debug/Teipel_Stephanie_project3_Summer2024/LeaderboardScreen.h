#pragma once
#include <iostream>
#include "Overall_Data.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

using namespace std;

class LeaderboardScreen : public Overall_Data {
public:
    string message;
    string time;
    string leaderboardName;
    vector<string> firstPlace;
    vector<string> secondPlace;
    vector<string> thirdPlace;
    vector<string> fourthPlace;
    vector<string> fifthPlace;
    vector<vector<string>> rankings;
    bool windowOpen;
    bool shouldUpdate = false;

    LeaderboardScreen();
    LeaderboardScreen(const string& message, int colCount, int rowCount, int mineCount, string playerName, std::chrono::seconds total_time);
    void setShouldUpdate(bool update);
    vector<vector<string>> readLeaderboardFile(const string& filename);
    void DisplayBackground() override;
    string convertChronoToString(chrono::seconds duration);
    int secondsTime(const string& time_str);
    void comparePlacings();
    void writeLeaderboard(const string& filename);
};

