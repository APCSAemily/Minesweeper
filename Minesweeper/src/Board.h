// Tile.h
// Author: Yiqiao (Emily) Huang
// Version: 1.0 - April 2025
// Description: Implementation of the Tile.h file for a Minesweeper game.


#ifndef BOARD_H
#define BOARD_H
#include "Tile.h"
#include <SFML/Graphics.hpp>
#include <map>
#include <string>
#include <random>

class Board {
public:
    Board();
    ~Board();
    void loadConfig(const std::string& configFile);
    void initialize();
    void draw(sf::RenderWindow& window);
    void handleClick(sf::Vector2i mousePos, bool rightClick);
    void toggleDebug();
    void loadTestBoard(int testNumber);
    void reset();
    int getWidth() const;  // Added declaration
    int getHeight() const; // Added declaration
    
private:
    int columns;
    int rows;
    int mineCount;
    int flagCount;
    bool debugMode;
    bool gameOver;
    bool victory;
    std::vector<std::vector<Tile*>> tiles;
    std::map<std::string, sf::Texture> textures;
    sf::Sprite faceSprite;
    sf::Sprite debugSprite;
    sf::Sprite test1Sprite;
    sf::Sprite test2Sprite;
    sf::Sprite test3Sprite;
    std::vector<sf::Sprite> counterSprites;
    
    void loadTextures();
    void setupButtons();
    void placeMines();
    void updateCounter();
    void revealTile(int x, int y);
    void checkVictory();
    void endGame(bool win);
};

#endif