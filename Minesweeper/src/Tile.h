

#ifndef TILE_H
#define TILE_H
#include <SFML/Graphics.hpp>
#include <vector>

// Tile.h
// Author: Yiqiao (Emily) Huang
// Version: 1.0 - April 2025
// Description: Implementation of the Tile.h file for a Minesweeper game.


class Tile {
public:
    Tile();
    void setPosition(float x, float y);
    void setMine(bool isMine);
    void setFlag(bool flagged);
    void reveal();
    void setRevealed(bool rev); // Declaration of setRevealed
    void addAdjacentTile(Tile* tile);
    int countAdjacentMines();
    
    bool isMine() const { return hasMine; }
    bool isFlagged() const { return hasFlag; }
    bool isRevealed() const { return revealed; }
    sf::Sprite& getSprite() { return sprite; }
    sf::Sprite& getFlagSprite() { return flagSprite; }
    sf::Sprite& getMineSprite() { return mineSprite; }
    std::vector<Tile*>& getAdjacentTiles() { return adjacentTiles; }
    
    void setTexture(sf::Texture* texture) { sprite.setTexture(*texture); }
    void setFlagTexture(sf::Texture* texture) { flagSprite.setTexture(*texture); }
    void setMineTexture(sf::Texture* texture) { mineSprite.setTexture(*texture); }
    void setNumberTexture(sf::Texture* texture, int number);

private:
    bool hasMine;
    bool hasFlag;
    bool revealed;
    sf::Sprite sprite;
    sf::Sprite flagSprite;
    sf::Sprite mineSprite;
    std::vector<Tile*> adjacentTiles;
};

#endif