// Tile.cpp
// Author: Yiqiao (Emily) Huang
// Version: 1.0 - April 2025
// Description: Implementation of the Tile.cpp file for a Minesweeper game.

#include "Tile.h"
#include <iostream>

Tile::Tile() : hasMine(false), hasFlag(false), revealed(false) {}

void Tile::setPosition(float x, float y) {
    sprite.setPosition(x, y);
    flagSprite.setPosition(x, y);
    mineSprite.setPosition(x, y);
}

void Tile::setMine(bool isMine) {
    hasMine = isMine;
    std::cout << "Tile mine set to: " << isMine << std::endl;
}

void Tile::setFlag(bool flagged) {
    hasFlag = flagged;
    std::cout << "Tile flag set to: " << flagged << std::endl;
}

void Tile::reveal() {
    if (!hasFlag && !revealed) {
        revealed = true;
        std::cout << "Tile revealed, Mine: " << hasMine << std::endl;
        if (!hasMine && countAdjacentMines() == 0) {
            for (Tile* adj : adjacentTiles) {
                if (!adj->isRevealed() && !adj->isFlagged()) {
                    adj->reveal();
                }
            }
        }
    }
    else {
        std::cout << "Tile reveal skipped (Flagged: " << hasFlag << ", Revealed: " << revealed << ")" << std::endl;
    }
}

void Tile::addAdjacentTile(Tile* tile) {
    adjacentTiles.push_back(tile);
}

int Tile::countAdjacentMines() {
    int count = 0;
    for (Tile* adj : adjacentTiles) {
        if (adj->isMine()) {
            count++;
        }
    }
    return count;
}

void Tile::setNumberTexture(sf::Texture* texture, int number) {
    sprite.setTexture(*texture);
}

void Tile::setRevealed(bool rev) {
    revealed = rev;
    std::cout << "Tile revealed state set to: " << rev << std::endl;
}