#include "Welcome.h"
#include "GameScreen.h"
#include <fstream>
#include <SFML/Graphics.hpp>
#include <cctype>
using namespace std;

Welcome::Welcome() : Overall_Data(), message(""), color("") {}

Welcome::Welcome(const string& message, const string& color, int colCount, int rowCount, int mineCount, string playerName, chrono::seconds total_time)
    : Overall_Data(colCount, rowCount, mineCount, "", total_time), message(message), color(color) {}


void Welcome::DisplayBackground() {
    sf::RenderWindow window(sf::VideoMode((getColCount() * 32), (getRowCount() * 32 + 100)), message);
    sf::Color backgroundColor = sf::Color::Blue;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
        window.clear(backgroundColor);
        window.display();
    }
}

void Welcome::DisplayTitle(sf::RenderWindow &window) {
    sf::Font font;
    if (!font.loadFromFile("files/font.ttf")) {
        cerr << "Error loading font" << endl;
    }
    sf::Text titleStr;
    titleStr.setFont(font);
    titleStr.setString(message);
    titleStr.setCharacterSize(24);
    titleStr.setFillColor(sf::Color::White);
    titleStr.setStyle(sf::Text::Bold | sf::Text::Underlined);

    sf::Text enterStr;
    enterStr.setFont(font);
    enterStr.setString("Enter your name:");
    enterStr.setCharacterSize(20);
    enterStr.setFillColor(sf::Color::White);
    enterStr.setStyle(sf::Text::Bold);

    sf::FloatRect textRect = titleStr.getLocalBounds();
    titleStr.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    textRect = enterStr.getLocalBounds();
    enterStr.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);

    float x = window.getSize().x / 2.0f;
    float y = window.getSize().y / 2.0f - 150.0f;
    float otherY = window.getSize().y / 2.0f - 75.0f;

    titleStr.setPosition(sf::Vector2f(x, y));
    enterStr.setPosition(sf::Vector2f(x, otherY));

    window.draw(titleStr);
    window.draw(enterStr);
}

void Welcome::updateName(sf::Text text, const std::string& inputText) {
    text.setString(inputText);
}

void Welcome::enterNameBox(sf::RenderWindow &window) {
    sf::Font font;
    if (!font.loadFromFile("files/font.ttf")) {
        cerr << "Error loading font" << endl;
    }
    sf::Text text;
    std::string inputText;
    text.setFont(font);
    text.setCharacterSize(18);
    text.setFillColor(sf::Color::Yellow);
    text.setStyle(sf::Text::Bold);

    sf::Text cursor;
    cursor.setFont(font);
    cursor.setCharacterSize(18);
    cursor.setFillColor(sf::Color::Yellow);
    cursor.setStyle(sf::Text::Bold);
    cursor.setString('|');
    int firstChar = 0;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode < 128 && event.text.unicode >= 32) {
                    char inputChar = static_cast<char>(event.text.unicode);
                    if (islower(inputChar) && firstChar == 0) {
                        inputChar = toupper(inputChar);
                    }
                    if (isupper(inputChar) && firstChar != 0) {
                        inputChar = tolower(inputChar);
                    }
                    if (isalpha(inputChar) && firstChar < 10) {
                        inputText += inputChar;
                    }
                    firstChar++;
                }
                else if (event.text.unicode == 8 && !inputText.empty()) {
                    inputText.pop_back();
                    firstChar--;
                }
                text.setString(inputText);
            }
            if (event.type == sf::Event::KeyPressed && firstChar != 0) {
                if (event.key.code == sf::Keyboard::Enter) {
                    enterPressed = !enterPressed;
                }
            }
        }
        if (enterPressed) {
            playerName = inputText;
            GameScreen gameScreen("Game Screen", getColCount(), getRowCount(), getMineCount(), playerName, getTotalTime());
            window.close();
            gameScreen.DisplayBackground();
            break;
        }
        sf::FloatRect textRect = text.getLocalBounds();
        text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
        float x = window.getSize().x / 2.0f;
        float y = window.getSize().y / 2.0f - 45.0f;
        text.setPosition(sf::Vector2f(x, y));
        cursor.setPosition(x + text.getLocalBounds().width, y);

        window.clear(sf::Color::Blue);
        DisplayTitle(window);
        window.draw(text);
        window.draw(cursor);
        window.display();
    }
}
