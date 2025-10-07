#include "LeaderboardScreen.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

LeaderboardScreen::LeaderboardScreen()
    : Overall_Data(), message(""), time(""), leaderboardName(""), windowOpen(false) {
    firstPlace.resize(2);
    secondPlace.resize(2);
    thirdPlace.resize(2);
    fourthPlace.resize(2);
    fifthPlace.resize(2);
}

LeaderboardScreen::LeaderboardScreen(const string& message, int colCount, int rowCount, int mineCount, string playerName, std::chrono::seconds total_time)
    : Overall_Data(colCount, rowCount, mineCount, "", total_time), message(message), time(""), leaderboardName(playerName), windowOpen(false) {
    firstPlace.resize(2);
    secondPlace.resize(2);
    thirdPlace.resize(2);
    fourthPlace.resize(2);
    fifthPlace.resize(2);

    readLeaderboardFile("files/leaderboard.txt");
}



void LeaderboardScreen::setShouldUpdate(bool update) {
    shouldUpdate = update;
}

vector<vector<string>> LeaderboardScreen::readLeaderboardFile(const string& filename) {

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening the file" << endl;
        return {};
    }

    rankings.clear();
    string line;
    while (getline(file, line)) {
        istringstream ss(line);
        string time, playerName;
        if (getline(ss, time, ',') && getline(ss, playerName)) {
            rankings.push_back({time, playerName});
        }
    }

    file.close();
    if (rankings.size() > 5) {
        rankings.resize(5);
    }
    return rankings;
}

void LeaderboardScreen::DisplayBackground() {
    if (windowOpen) return;
    windowOpen = true;
    if (shouldUpdate) {
        comparePlacings();
        writeLeaderboard("files/leaderboard.txt");
        shouldUpdate = false;
    }
    int height = (getRowCount() * 16 + 50);
    int width = (getColCount() * 16);
    sf::RenderWindow window(sf::VideoMode(width, height), "Leaderboard");
    sf::Font font;
    if (!font.loadFromFile("files/font.ttf")) {
        cerr << "Error loading font" << endl;
        return;
    }
    sf::Text title;
    title.setFont(font);
    title.setCharacterSize(20);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);
    title.setString("LEADERBOARD");
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.width / 2.0f, titleBounds.height / 2.0f);
    title.setPosition(width / 2.0f, height / 2.0f - 120);
    sf::Text leaderboardContents;
    leaderboardContents.setFont(font);
    leaderboardContents.setCharacterSize(18);
    leaderboardContents.setFillColor(sf::Color::White);
    leaderboardContents.setStyle(sf::Text::Bold);
    std::string leaderboardText;
    for (size_t i = 0; i < rankings.size(); ++i) {
        std::string name = rankings[i][1];
        if (playerName==name) {
            name+='*';
        }
        leaderboardText += to_string(i + 1) + ". \t" + name + "\t" + rankings[i][0] + "\n";
    }

    leaderboardContents.setString(leaderboardText);
    sf::FloatRect leaderboardBounds = leaderboardContents.getLocalBounds();
    leaderboardContents.setOrigin(leaderboardBounds.width / 2.0f, leaderboardBounds.height / 2.0f);
    leaderboardContents.setPosition(width / 2.0f, height / 2.0f + 20);
    sf::Color backgroundColor = sf::Color::Blue;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                windowOpen = false;
            }
        }
        window.clear(backgroundColor);
        window.draw(title);
        window.draw(leaderboardContents);
        window.display();
    }
}

string LeaderboardScreen::convertChronoToString(chrono::seconds duration) {
    auto minutes = chrono::duration_cast<chrono::minutes>(duration);
    auto seconds = duration - chrono::duration_cast<chrono::seconds>(minutes);
    std::ostringstream oss;
    oss << setw(2) << setfill('0') << minutes.count() << ':' << setw(2) << setfill('0') << seconds.count();
    return oss.str();
}
int LeaderboardScreen::secondsTime(const string& time_str) {
    int minutes = stoi(time_str.substr(0, 2));
    int seconds = stoi(time_str.substr(3, 2));
    int time=minutes * 60 + seconds;
    return time;
}

void LeaderboardScreen::comparePlacings() {
    string string_time = convertChronoToString(total_time);
    int newTime = secondsTime(string_time);
    vector<pair<int, vector<string>>> allTimes;
    for (const auto& entry : rankings) {
        allTimes.push_back({secondsTime(entry[0]), entry});
    }
    allTimes.push_back({newTime, {string_time, leaderboardName}});

    sort(allTimes.begin(), allTimes.end());

    if (allTimes.size() > 5) {
        allTimes.resize(5);
    }
    rankings.clear();
    for (const auto& score : allTimes) {
        rankings.push_back(score.second);
    }
}

void LeaderboardScreen::writeLeaderboard(const string& filename) {
    ofstream writeFile(filename);
    if (!writeFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    for (const auto& rank : rankings) {
        writeFile << rank[0] << ',' << rank[1] << '\n';
    }
    writeFile.close();
}


