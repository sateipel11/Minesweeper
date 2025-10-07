#include "Tile.h"
#include <iostream>
#include "Texture.h"
#include <SFML/Graphics.hpp>
using namespace std;

Tile::Tile() : textures(*(new Texture())) {}

Tile::Tile(const sf::Sprite& sprite, const Texture& textures)
    : sprite(sprite), textures(textures), mineLocation(false), revealed(false){}

void Tile::addAdjacentCell(Tile* tile) {
    nearbyCells.push_back(tile);
}

void Tile::setMine(bool value) {
    mineLocation = value;
}

bool Tile::hasMine() const {
    return mineLocation;
}

void Tile::setSprite(const sf::Sprite& sprite) {
    this->sprite = sprite;
}

const sf::Sprite& Tile::getSprite() const {
    return sprite;
}
void Tile::setRevealed(bool isRevealed) {
    revealed = isRevealed;
}

bool Tile::isRevealed() const {
    return revealed;
}

bool Tile::isFlagged() const {
    return flagged;
}
void Tile::setFlagged(bool flag) {
    flagged = flag;
}

const vector<Tile*>& Tile::getAdjacentCells() const {
    return nearbyCells;
}

void Tile::clearNearbyCells() {
    nearbyCells.clear();
}