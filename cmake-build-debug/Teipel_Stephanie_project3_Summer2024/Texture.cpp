#include "Texture.h"
#include <iostream>
#include <SFML/Graphics.hpp>
using namespace std;
Texture::Texture() {}


void Texture::loadTextureSprite() {
    mineTexture.loadFromFile("files/images/mine.png");
    mine.setTexture(mineTexture);

    flagTexture.loadFromFile("files/images/flag.png");
    flag.setTexture(flagTexture);

    hiddenTileTexture.loadFromFile("files/images/tile_hidden.png");
    hiddenTile.setTexture(hiddenTileTexture);

    revealedTileTexture.loadFromFile("files/images/tile_revealed.png");
    revealedTile.setTexture(revealedTileTexture);

    number1Texture.loadFromFile("files/images/number_1.png");
    number1.setTexture(number1Texture);

    number2Texture.loadFromFile("files/images/number_2.png");
    number2.setTexture(number2Texture);

    number3Texture.loadFromFile("files/images/number_3.png");
    number3.setTexture(number3Texture);

    number4Texture.loadFromFile("files/images/number_4.png");
    number4.setTexture(number4Texture);

    number5Texture.loadFromFile("files/images/number_5.png");
    number5.setTexture(number5Texture);

    number6Texture.loadFromFile("files/images/number_6.png");
    number6.setTexture(number6Texture);

    number7Texture.loadFromFile("files/images/number_7.png");
    number7.setTexture(number7Texture);

    number8Texture.loadFromFile("files/images/number_8.png");
    number8.setTexture(number8Texture);

    happyFaceTexture.loadFromFile("files/images/face_happy.png");
    happyFace.setTexture(happyFaceTexture);

    winFaceTexture.loadFromFile("files/images/face_win.png");
    winFace.setTexture(winFaceTexture);

    loseFaceTexture.loadFromFile("files/images/face_lose.png");
    loseFace.setTexture(loseFaceTexture);

    digitsTexture.loadFromFile("files/images/digits.png");
    digits.setTexture(digitsTexture);

    debugButtonTexture.loadFromFile("files/images/debug.png");
    debugButton.setTexture(debugButtonTexture);

    pauseButtonTexture.loadFromFile("files/images/pause.png");
    pauseButton.setTexture(pauseButtonTexture);

    playButtonTexture.loadFromFile("files/images/play.png");
    playButton.setTexture(playButtonTexture);

    leaderboardButtonTexture.loadFromFile("files/images/leaderboard.png");
    leaderboardButton.setTexture(leaderboardButtonTexture);
}
