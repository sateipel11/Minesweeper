#pragma once
#include <iostream>
#include "Overall_Data.h"
#include <SFML/Graphics.hpp>
using namespace std;

class Welcome : public Overall_Data {
public:
    string message;
    string color;
    bool enterPressed = false;

    Welcome();
    Welcome(const string& message, const string& color, int colCount, int rowCount, int mineCount, string playerName, chrono::seconds total_time);

    void DisplayTitle(sf::RenderWindow &window);
    void DisplayBackground() override;
    void enterNameBox(sf::RenderWindow &window);
    void updateName(sf::Text text, const string& inputText);
};


