#pragma once
#include<fstream>
#include <SFML/Graphics.hpp>
using namespace std;

class Texture {
public:
    Texture();

    sf::Texture mineTexture;
    sf::Texture flagTexture;
    sf::Texture hiddenTileTexture;
    sf::Texture revealedTileTexture;
    sf::Texture number1Texture;
    sf::Texture number2Texture;
    sf::Texture number3Texture;
    sf::Texture number4Texture;
    sf::Texture number5Texture;
    sf::Texture number6Texture;
    sf::Texture number7Texture;
    sf::Texture number8Texture;
    sf::Texture happyFaceTexture;
    sf::Texture winFaceTexture;
    sf::Texture loseFaceTexture;
    sf::Texture digitsTexture;
    sf::Texture debugButtonTexture;
    sf::Texture pauseButtonTexture;
    sf::Texture playButtonTexture;
    sf::Texture leaderboardButtonTexture;

    sf::Sprite mine;
    sf::Sprite flag;
    sf::Sprite hiddenTile;
    sf::Sprite revealedTile;
    sf::Sprite number1;
    sf::Sprite number2;
    sf::Sprite number3;
    sf::Sprite number4;
    sf::Sprite number5;
    sf::Sprite number6;
    sf::Sprite number7;
    sf::Sprite number8;
    sf::Sprite happyFace;
    sf::Sprite winFace;
    sf::Sprite loseFace;
    sf::Sprite digits;
    sf::Sprite debugButton;
    sf::Sprite pauseButton;
    sf::Sprite playButton;
    sf::Sprite leaderboardButton;

    void loadTextureSprite();
};


