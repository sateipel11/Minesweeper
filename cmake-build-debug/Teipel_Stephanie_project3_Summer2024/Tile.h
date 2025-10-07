#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Texture.h"
using namespace std;

class Tile {
public:
    Tile();
    Tile(const sf::Sprite& sprite, const Texture& textures);

    const sf::Sprite& getSprite() const;
    void setSprite(const sf::Sprite& sprite);
    void addAdjacentCell(Tile* tile);
    void setMine(bool hasMine);
    const std::vector<Tile*>& getAdjacentCells() const;
    bool hasMine() const;
    void setRevealed(bool isRevealed);
    bool isRevealed() const;
    bool isFlagged() const;
    void setFlagged(bool flag);
    void clearNearbyCells();

private:
    sf::Sprite sprite;
    bool mineLocation = false;
    bool revealed = false;
    bool flagged = false;
    vector<Tile*> nearbyCells;
    const Texture& textures;
};




