#include <SFML/Graphics.hpp>
#include "GameScreen.h"
#include "Overall_Data.h"
#include "LeaderboardScreen.h"
#include "Tile.h"
#include <random>
#include <chrono>
#include <set>
using namespace std;

GameScreen::GameScreen()
    : Overall_Data(), leaderboardScreen("Leaderboard", 0, 0, 0, "", std::chrono::seconds(0)),
      playingGame(true), debugging(false), message("Default Message"), minutes(0), seconds(0), flaggedCount(0), remainingFlags(0), gameWon(false), gameLost(false), clockRunning(true), leaderboardShowing(false) {
    textures.loadTextureSprite(); startClock();
}

GameScreen::GameScreen(const string& message, int colCount, int rowCount, int mineCount, string playerName, std::chrono::seconds total_time)
    : Overall_Data(colCount, rowCount, mineCount, playerName, total_time),
      leaderboardScreen("Leaderboard", colCount, rowCount, mineCount, playerName, total_time),
      playingGame(true), debugging(false), message(message), minutes(0), seconds(0), flaggedCount(0),
      remainingFlags(mineCount), gameWon(false), gameLost(false), clockRunning(true), leaderboardShowing(false) {
    textures.loadTextureSprite();
    startClock();
}

void GameScreen::DisplayBackground() {
    sf::RenderWindow window(sf::VideoMode((getColCount() * 32), (getRowCount() * 32 + 100)), message);
    sf::Color backgroundColor = sf::Color::White;
    createBoard();
    placeMines();
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePosition = sf::Mouse::getPosition(window);
                int xCoordinate = mousePosition.x / 32;
                int yCoordinate = mousePosition.y / 32;
                if (!playingGame) {
                    switchLeaderboardScreen(mousePosition);
                    switchPausePlay(mousePosition);
                }
                else{
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        sf::Sprite faceSprite = gameWon ? textures.winFace : (gameLost ? textures.loseFace : textures.happyFace);
                        faceSprite.setPosition(((getColCount() / 2.0f) * 32.0f) - 32, (getRowCount() + 0.5f) * 32.0f);
                        sf::FloatRect faceBounds = faceSprite.getGlobalBounds();
                        if (faceBounds.contains(static_cast<sf::Vector2f>(mousePosition))) {
                            resetGame();
                        } else {
                            numberedTiles(xCoordinate, yCoordinate);
                            switchPausePlay(mousePosition);
                            debugMineField(mousePosition);
                            switchLeaderboardScreen(mousePosition);
                        }
                    } else if (event.mouseButton.button == sf::Mouse::Right) {
                        placeFlags(mousePosition);
                    }
                }
            }
        }

        window.clear(backgroundColor);

        sf::Sprite happyFace = textures.happyFace;
        happyFace.setPosition(((getColCount() / 2.0f) * 32.0f) - 32, (getRowCount() + 0.5f) * 32.0f);
        window.draw(happyFace);
        sf::Sprite debugButton = textures.debugButton;
        debugButton.setPosition((getColCount() * 32.0f) - 304, (getRowCount() + 0.5f) * 32.0f);
        window.draw(debugButton);
        sf::Sprite pausePlayButton = playingGame ? textures.pauseButton : textures.playButton;
        pausePlayButton.setPosition((getColCount() * 32.0f) - 240, (getRowCount() + 0.5f) * 32.0f);
        window.draw(pausePlayButton);
        sf::Sprite leaderboardButton = textures.leaderboardButton;
        leaderboardButton.setPosition((getColCount() * 32.0f) - 176, (getRowCount() + 0.5f) * 32.0f);
        window.draw(leaderboardButton);

        sf::Sprite faceSprite = gameWon ? textures.winFace : (gameLost ? textures.loseFace : textures.happyFace);
        faceSprite.setPosition(((getColCount() / 2.0f) * 32.0f) - 32, (getRowCount() + 0.5f) * 32.0f);
        window.draw(faceSprite);

        for (int i = 0; i < getRowCount(); ++i) {
            for (int j = 0; j < getColCount(); ++j) {
                Tile& tile = board[i][j];
                sf::Sprite tileSprite = tile.getSprite();
                if (tile.isRevealed() || debugging) {
                    sf::Sprite revealedTileSprite = textures.revealedTile;
                    revealedTileSprite.setPosition(j * 32.0f, i * 32.0f);
                    window.draw(revealedTileSprite);
                    window.draw(tileSprite);
                    if (debugging && tile.hasMine()) {
                        sf::Sprite mine(textures.mineTexture);
                        mine.setPosition(j * 32.0f, i * 32.0f);
                        window.draw(mine);
                    }
                } else {
                    sf::Sprite hiddenTileSprite = textures.hiddenTile;
                    hiddenTileSprite.setPosition(j * 32.0f, i * 32.0f);
                    window.draw(hiddenTileSprite);
                }
                if (tile.isFlagged()) {
                    sf::Sprite flagSprite = textures.flag;
                    flagSprite.setPosition(j * 32.0f, i * 32.0f);
                    window.draw(flagSprite);
                }
            }
        }
        adjustCounter(window);
        getClock(window);
        window.display();
    }
}


void GameScreen::switchPausePlay(const sf::Vector2i& mousePos) {
    if (gameWon || gameLost) {
        return;
    }
    sf::Sprite button = playingGame ? textures.pauseButton : textures.playButton;
    sf::FloatRect buttonBounds = button.getGlobalBounds();
    button.setPosition((getColCount() * 32.0f) - 240, (getRowCount() + 0.5f) * 32.0f);
    buttonBounds.left = (getColCount() * 32.0f) - 240;
    buttonBounds.top = (getRowCount() + 0.5f) * 32.0f;
    if (buttonBounds.contains(static_cast<sf::Vector2f>(mousePos))) {
        playingGame = !playingGame;
        if (clockRunning) {
            pauseClock();
        } else {
            startClock();
        }
    }
}

void GameScreen::createBoard() {
    board.resize(getRowCount(), vector<Tile>(getColCount()));
    for (int i = 0; i < getRowCount(); ++i) {
        for (int j = 0; j < getColCount(); ++j) {
            sf::Sprite hiddenTileSprite = textures.hiddenTile;
            hiddenTileSprite.setPosition(j * 32.0f, i * 32.0f);
            board[i][j].setSprite(hiddenTileSprite);

            if (i > 0) {
                board[i][j].addAdjacentCell(&board[i - 1][j]);
            }
            if (i < getRowCount() - 1) {
                board[i][j].addAdjacentCell(&board[i + 1][j]);
            }
            if (j > 0) {
                board[i][j].addAdjacentCell(&board[i][j - 1]);
            }
            if (j < getColCount() - 1) {
                board[i][j].addAdjacentCell(&board[i][j + 1]);
            }
            if (i > 0 && j > 0) {
                board[i][j].addAdjacentCell(&board[i - 1][j - 1]);
            }
            if (i > 0 && j < getColCount() - 1) {
                board[i][j].addAdjacentCell(&board[i - 1][j + 1]);
            }
            if (i < getRowCount() - 1 && j > 0) {
                board[i][j].addAdjacentCell(&board[i + 1][j - 1]);
            }
            if (i < getRowCount() - 1 && j < getColCount() - 1) {
                board[i][j].addAdjacentCell(&board[i + 1][j + 1]);
            }
        }
    }
}

void GameScreen::placeMines() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> xRan(0, getRowCount() - 1);
    uniform_int_distribution<> yRan(0, getColCount() - 1);
    set<pair<int, int>> occupied;
    while (occupied.size() < static_cast<size_t>(getMineCount())) {
        int x = xRan(gen);
        int y = yRan(gen);
        if (occupied.find(make_pair(x, y)) == occupied.end()) {
            board[x][y].setMine(true);
            occupied.insert(make_pair(x, y));
        }
    }
}

void GameScreen::debugMineField(const sf::Vector2i& mousePos) {
    sf::Sprite debugButton = textures.debugButton;
    debugButton.setPosition((getColCount() * 32.0f) - 304, (getRowCount() + 0.5f) * 32.0f);
    sf::FloatRect debugButtonBounds = debugButton.getGlobalBounds();
    if (debugButtonBounds.contains(static_cast<sf::Vector2f>(mousePos))) {
        debugging = !debugging;
    }
}

void GameScreen::placeFlags(const sf::Vector2i& mousePos) {
    if (gameLost || gameWon) {
        return;
    }
    int tileX = mousePos.x / 32;
    int tileY = mousePos.y / 32;
    if (tileX >= 0 && tileX < getColCount() && tileY >= 0 && tileY < getRowCount()) {
        Tile& tile = board[tileY][tileX];
        if (tile.isFlagged()) {
            tile.setFlagged(false);
            if (tile.hasMine()) {
                --flaggedCount;
            }
            ++remainingFlags;
        }
        else {
            tile.setFlagged(true);
            if (tile.hasMine()) {
                ++flaggedCount;
            }
        --remainingFlags;
        }
        if (flaggedCount == getMineCount()) {
            gameWon = true;
        }
        if (gameWon==true) {
            if (tile.hasMine()) {
                tile.setFlagged(true);
            }
        }
    }
}

void GameScreen::adjustCounter(sf::RenderWindow& window) {
    const int y = 32 * (getRowCount() + 0.5f) + 16;
    string counter;
    int value = remainingFlags;
    if (value < 0) {
        counter += '-';
        value = -value;
    }
    counter += to_string(value);
    counter.insert(counter.begin(), 3 - counter.length(), '0');
    for (size_t i = 0; i < counter.length(); ++i) {
        int digit;
        if (counter[i] == '-') {
            digit = 10;
        } else {
            digit = counter[i] - '0';
        }
        sf::Sprite digitSprite(textures.digits);
        digitSprite.setTextureRect(sf::IntRect(digit * 21, 0, 21, 32));
        digitSprite.setPosition(33 + i * 21, y);
        window.draw(digitSprite);
    }
}

void GameScreen::numberedTiles(int x, int y) {
    if (gameLost) {
        return;
    }
    if (x >= 0 && x < getColCount() && y >= 0 && y < getRowCount()) {
        Tile& tile = board[y][x];
        if (tile.isFlagged()) {
            return;
        }
        const vector<Tile*>& adjacents = tile.getAdjacentCells();
        int tileNumber = 0;
        for (Tile* adjacent : adjacents) {
            if (adjacent->hasMine()) {
                tileNumber++;
            }
        }
        sf::Sprite revealed = textures.revealedTile;
        revealed.setPosition(x * 32, y * 32);
        tile.setSprite(revealed);

        tile.setRevealed(true);
        sf::Sprite tileSprite;

        if (tile.hasMine()) {
            tileNumber = 10;
            tileSprite = textures.mine;
            gameLost = true;
            debugging = true;
            clockRunning = false;
        }
        if (tileNumber == 0) {
            tileSprite = textures.revealedTile;
            for (Tile* adjacent : adjacents) {
                if (!adjacent->isRevealed() && !adjacent->hasMine()) {
                    numberedTiles(adjacent->getSprite().getPosition().x / 32, adjacent->getSprite().getPosition().y / 32);
                }
            }
        }
        else {
            if (tileNumber==1) {
                tileSprite = textures.number1;
            }
            else if (tileNumber==2) {
                tileSprite = textures.number2;
            }
            else if (tileNumber==3) {
                tileSprite = textures.number3;
            }
            else if (tileNumber==4) {
                tileSprite = textures.number4;
            }
            else if (tileNumber==5) {
                tileSprite = textures.number5;
            }
            else if (tileNumber==6) {
                tileSprite = textures.number6;
            }
            else if (tileNumber==7) {
                tileSprite = textures.number7;
            }
            else if (tileNumber==8) {
                tileSprite = textures.number8;
            }
        }
        tileSprite.setPosition(x * 32, y * 32);
        tile.setSprite(tileSprite);
    }
    if (checkGameWon()) {
        for (int y = 0; y < getRowCount(); ++y) {
            for (int x = 0; x < getColCount(); ++x) {
                Tile& tile = board[y][x];
                if (tile.hasMine()) {
                    tile.setFlagged(true);
                }
            }
        }
        gameWon = true;
        auto elapsedTime = std::chrono::high_resolution_clock::now() - start_time;
        total_time = chrono::duration_cast<std::chrono::seconds>(elapsedTime);
        textures.happyFace = textures.winFace;

        leaderboardScreen = LeaderboardScreen("Leaderboard", getColCount(), getRowCount(), getMineCount(), getPlayerName(), std::chrono::seconds(total_time));
        leaderboardScreen.setShouldUpdate(true);
        leaderboardScreen.DisplayBackground();
        leaderboardShowing = true;
    }
}

bool GameScreen::checkGameWon() {
    for (int i = 0; i < getRowCount(); ++i) {
        for (int j = 0; j < getColCount(); ++j) {
            const Tile& tile = board[i][j];
            if (!tile.hasMine() && !tile.isRevealed()) {
                return false;
            }
        }
    }
    return true;
}

void GameScreen::resetGame() {
    debugging = false;
    gameWon = false;
    gameLost = false;
    flaggedCount = 0;
    remainingFlags = mineCount;

    for (int i = 0; i < getRowCount(); ++i) {
        for (int j = 0; j < getColCount(); ++j) {
            board[i][j].setRevealed(false);
            board[i][j].setFlagged(false);
            board[i][j].setMine(false);
            board[i][j].clearNearbyCells();
        }
    }

    minutes = 0;
    seconds = 0;
    clockRunning = true;
    paused_duration = std::chrono::seconds(0);
    start_time = std::chrono::high_resolution_clock::now();
    startClock();
    createBoard();
    placeMines();
}

void GameScreen::switchLeaderboardScreen(const sf::Vector2i& mousePos) {
    sf::Sprite leaderboardButton = textures.leaderboardButton;
    leaderboardButton.setPosition((getColCount() * 32.0f) - 176, (getRowCount() + 0.5f) * 32.0f);
    sf::FloatRect leaderboardButtonBounds = leaderboardButton.getGlobalBounds();

    if (leaderboardButtonBounds.contains(static_cast<sf::Vector2f>(mousePos))) {
        if (!leaderboardShowing) {
            pauseClock();
            leaderboardScreen.setShouldUpdate(gameWon);
            leaderboardScreen.DisplayBackground();
            leaderboardShowing = true;
        } else {
            leaderboardShowing = false;
            startClock();
        }
    }
}

void GameScreen::getClock(sf::RenderWindow& window) {
    if (clockRunning) {
        auto current_time = std::chrono::high_resolution_clock::now();
        auto elapsedTime = current_time - start_time;
        long long total_seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsedTime + paused_duration).count();
        minutes = total_seconds / 60;
        seconds = total_seconds % 60;
        if (gameWon) {
            clockRunning = false;
            leaderboardScreen.setShouldUpdate(true);
        }
    }
    int minuteXStart = (getColCount() * 32) - 97;
    int secondXStart = (getColCount() * 32) - 54;
    int timerY = 32 * (getRowCount() + 0.5f) + 16;

    int minuteTens = minutes / 10;
    int minuteOnes = minutes % 10;

    sf::Sprite minuteTensSprite(textures.digits);
    minuteTensSprite.setTextureRect(sf::IntRect(minuteTens * 21, 0, 21, 32));
    minuteTensSprite.setPosition(minuteXStart, timerY);
    window.draw(minuteTensSprite);

    sf::Sprite minuteOnesSprite(textures.digits);
    minuteOnesSprite.setTextureRect(sf::IntRect(minuteOnes * 21, 0, 21, 32));
    minuteOnesSprite.setPosition(minuteXStart + 21, timerY);
    window.draw(minuteOnesSprite);

    int secondTens = seconds / 10;
    int secondOnes = seconds % 10;

    sf::Sprite secondTensSprite(textures.digits);
    secondTensSprite.setTextureRect(sf::IntRect(secondTens * 21, 0, 21, 32));
    secondTensSprite.setPosition(secondXStart, timerY);
    window.draw(secondTensSprite);

    sf::Sprite secondOnesSprite(textures.digits);
    secondOnesSprite.setTextureRect(sf::IntRect(secondOnes * 21, 0, 21, 32));
    secondOnesSprite.setPosition(secondXStart + 21, timerY);
    window.draw(secondOnesSprite);
}

void GameScreen::startClock() {
    if (!clockRunning) {
        paused_duration += std::chrono::high_resolution_clock::now() - pause_time;
        clockRunning = true;
    }
    start_time = std::chrono::high_resolution_clock::now();
}

void GameScreen::pauseClock() {
    if (clockRunning) {
        pause_time = std::chrono::high_resolution_clock::now();
        clockRunning = false;
    }
}


