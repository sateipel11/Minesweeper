#include <SFML/Graphics.hpp>
#include "Welcome.h"
#include "GameScreen.h"
#include <iostream>
#include <string>

int main() {
    std::string message = "WELCOME TO MINESWEEPER!";
    std::string color = "Blue";
    Welcome welcome(message, color, 10, 10, 10, "Player1", std::chrono::seconds(120));

    std::string filename = "files/config.cfg";
    welcome.readFile(filename);

    welcome = Welcome(message, color, welcome.getColCount(), welcome.getRowCount(), welcome.getMineCount(), welcome.playerName, welcome.total_time);
    sf::RenderWindow window(sf::VideoMode((welcome.getColCount() * 32), (welcome.getRowCount() * 32 + 100)), message);

    welcome.enterNameBox(window);

    return 0;
}
