// Board.cpp
// Author: Yiqiao (Emily) Huang
// Version: 1.0 - April 2025
// Description: Implementation of the Board class for a Minesweeper game.
//              Handles tile setup, rendering, mine placement, and game logic.

#include "Board.h"
#include <fstream>
#include <sstream>
#include <random>
#include <iostream>

Board::Board() : columns(0), rows(0), mineCount(0), flagCount(0), debugMode(false), gameOver(false), victory(false) {}

//Properly cleans up dynamically allocated memory for tiles
Board::~Board() {
    for (auto& row : tiles) {
        for (Tile* tile : row) {
            delete tile;
        }
    }
}

// Loads board configuration from a file
void Board::loadConfig(const std::string& configFile) {
    std::ifstream file(configFile);
    if (file.is_open()) {
        file >> columns >> rows >> mineCount;
        file.close();
        std::cout << "Config loaded: " << columns << "x" << rows << ", " << mineCount << " mines" << std::endl;
    }
}

//Initializes game baord, button, textures
void Board::initialize() {
    loadTextures();
    setupButtons();
    
    // Clear any existing tiles
    for (auto& row : tiles) {
        for (Tile* tile : row) {
            delete tile;
        }
    }
    tiles.clear();
    
    // Initialize tiles
    tiles.resize(rows, std::vector<Tile*>(columns));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            tiles[i][j] = new Tile();
            tiles[i][j]->setPosition(j * 32, i * 32);
            tiles[i][j]->setTexture(&textures["tile_hidden"]);
            tiles[i][j]->setFlagTexture(&textures["flag"]);
            tiles[i][j]->setMineTexture(&textures["mine"]);
        }
    }
    
    // Set up adjacent tiles
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (i > 0) tiles[i][j]->addAdjacentTile(tiles[i-1][j]);
            if (i < rows-1) tiles[i][j]->addAdjacentTile(tiles[i+1][j]);
            if (j > 0) tiles[i][j]->addAdjacentTile(tiles[i][j-1]);
            if (j < columns-1) tiles[i][j]->addAdjacentTile(tiles[i][j+1]);
            if (i > 0 && j > 0) tiles[i][j]->addAdjacentTile(tiles[i-1][j-1]);
            if (i > 0 && j < columns-1) tiles[i][j]->addAdjacentTile(tiles[i-1][j+1]);
            if (i < rows-1 && j > 0) tiles[i][j]->addAdjacentTile(tiles[i+1][j-1]);
            if (i < rows-1 && j < columns-1) tiles[i][j]->addAdjacentTile(tiles[i+1][j+1]);
        }
    }
    
    placeMines();
    flagCount = 0;
    gameOver = false;
    victory = false;
    debugMode = false;
    faceSprite.setTexture(textures["face_happy"]);
    updateCounter();
    std::cout << "Board initialized with " << mineCount << " mines" << std::endl;
}

// April 14, 2025 - Loads all necessary textureses for the game board and UI
// Used Prof. Fox's tutorial "A Class to Manage sf::Texture Objects" as inspiration
void Board::loadTextures() {
    textures["tile_hidden"].loadFromFile("images/tile_hidden.png");
    textures["tile_revealed"].loadFromFile("images/tile_revealed.png");
    textures["mine"].loadFromFile("images/mine.png");
    textures["flag"].loadFromFile("images/flag.png");
    textures["face_happy"].loadFromFile("images/face_happy.png");
    textures["face_win"].loadFromFile("images/face_win.png");
    textures["face_lose"].loadFromFile("images/face_lose.png");
    textures["debug"].loadFromFile("images/debug.png");
    textures["test_1"].loadFromFile("images/test_1.png");
    textures["test_2"].loadFromFile("images/test_2.png");
    textures["test_3"].loadFromFile("images/test_3.png");
    textures["digits"].loadFromFile("images/digits.png");
    
    for (int i = 1; i <= 8; ++i) {
        textures["number_" + std::to_string(i)].loadFromFile("images/number_" + std::to_string(i) + ".png");
    }
}

//Sets up the positions and textures for control buttons and UI elements
void Board::setupButtons() {
    faceSprite.setTexture(textures["face_happy"]);
    faceSprite.setPosition((columns * 32 - 64) / 2, rows * 32);
    
    debugSprite.setTexture(textures["debug"]);
    debugSprite.setPosition(columns * 32 - 256, rows * 32);
    
    test1Sprite.setTexture(textures["test_1"]);
    test1Sprite.setPosition(columns * 32 - 192, rows * 32);
    
    test2Sprite.setTexture(textures["test_2"]);
    test2Sprite.setPosition(columns * 32 - 128, rows * 32);
    
    test3Sprite.setTexture(textures["test_3"]);
    test3Sprite.setPosition(columns * 32 - 64, rows * 32);
    
    counterSprites.resize(3);
    for (int i = 0; i < 3; ++i) {
        counterSprites[i].setTexture(textures["digits"]);
        counterSprites[i].setPosition(i * 21, rows * 32);
    }
}

//Randomly places minds on the baord, avoiding duplicates
void Board::placeMines() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> rowDist(0, rows-1);
    std::uniform_int_distribution<> colDist(0, columns-1);
    
    int placed = 0;
    while (placed < mineCount) {
        int r = rowDist(gen);
        int c = colDist(gen);
        Tile* tile = tiles[r][c];
        if (!tile->isMine() && !tile->isRevealed() && !tile->isFlagged()) {
            tile->setMine(true);
            placed++;
            std::cout << "Mine placed at (" << r << ", " << c << ")" << std::endl;
        }
    }
}

//Draws the game board, tiles, mines, flags, numbers, and UI buttons
void Board::draw(sf::RenderWindow& window) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            Tile* tile = tiles[i][j];
            
            // Set correct texture based on tile state
            if (tile->isRevealed()) {
                tile->setTexture(&textures["tile_revealed"]);
            } else {
                tile->setTexture(&textures["tile_hidden"]);
            }
            
            // Draw the tile's base sprite
            window.draw(tile->getSprite());
            
            // Draw number for revealed non-mine tiles
            if (tile->isRevealed() && !tile->isMine()) {
                int adjacentMines = tile->countAdjacentMines();
                if (adjacentMines > 0) {
                    tile->setNumberTexture(&textures["number_" + std::to_string(adjacentMines)], adjacentMines);
                    window.draw(tile->getSprite()); // Redraw with number texture
                }
            }
            
            // Draw flag if flagged
            if (tile->isFlagged()) {
                window.draw(tile->getFlagSprite());
            }
            
            // Draw mine in debug mode or game over
            if ((debugMode || gameOver) && tile->isMine()) {
                window.draw(tile->getMineSprite());
            }
        }
    }
    
    window.draw(faceSprite);
    window.draw(debugSprite);
    window.draw(test1Sprite);
    window.draw(test2Sprite);
    window.draw(test3Sprite);
    
    for (auto& sprite : counterSprites) {
        window.draw(sprite);
    }
}

//Porcess player clicks - left click reveals, right click toggles flags
void Board::handleClick(sf::Vector2i mousePos, bool rightClick) {
    std::cout << "Click at (" << mousePos.x << ", " << mousePos.y << "), Right: " << rightClick << std::endl;
    
    if (gameOver) {
        if (faceSprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
            std::cout << "Reset button clicked" << std::endl;
            reset();
        }
        return;
    }
    
    // Check for button clicks
    if (mousePos.y >= rows * 32) {
        if (debugSprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) && !rightClick) {
            std::cout << "Debug button clicked" << std::endl;
            toggleDebug();
            return;
        }
        if (test1Sprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) && !rightClick) {
            std::cout << "Test 1 button clicked" << std::endl;
            loadTestBoard(1);
            return;
        }
        if (test2Sprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) && !rightClick) {
            std::cout << "Test 2 button clicked" << std::endl;
            loadTestBoard(2);
            return;
        }
        if (test3Sprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) && !rightClick) {
            std::cout << "Test 3 button clicked" << std::endl;
            loadTestBoard(3);
            return;
        }
        if (faceSprite.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y)) && !rightClick) {
            std::cout << "Reset button clicked" << std::endl;
            reset();
            return;
        }
        std::cout << "Click in button area but no button hit" << std::endl;
        return;
    }
    
    // Handle tile clicks
    int col = mousePos.x / 32;
    int row = mousePos.y / 32;
    
    if (row >= 0 && row < rows && col >= 0 && col < columns) {
        Tile* tile = tiles[row][col];
        std::cout << "Tile at (" << row << ", " << col << ") - Revealed: " << tile->isRevealed()
                  << ", Flagged: " << tile->isFlagged() << ", Mine: " << tile->isMine() << std::endl;
        
        if (rightClick && !tile->isRevealed()) {
            bool wasFlagged = tile->isFlagged();
            tile->setFlag(!wasFlagged);
            flagCount += wasFlagged ? -1 : 1;
            std::cout << "Flag toggled, flagCount: " << flagCount << std::endl;
            updateCounter();
            checkVictory(); // Check victory after flagging
        }
        else if (!rightClick && !tile->isFlagged() && !tile->isRevealed()) {
            if (tile->isMine()) {
                std::cout << "Mine clicked, game over" << std::endl;
                endGame(false);
            }
            else {
                std::cout << "Revealing tile" << std::endl;
                revealTile(row, col);
                checkVictory();
            }
        }
        else {
            std::cout << "Tile not clickable (already revealed or flagged)" << std::endl;
        }
    }
    else {
        std::cout << "Click outside tile bounds (row: " << row << ", col: " << col << ")" << std::endl;
    }
}

void Board::toggleDebug() {
    debugMode = !debugMode;
    std::cout << "Debug mode: " << debugMode << std::endl;
}

void Board::loadTestBoard(int testNumber) {
    for (auto& row : tiles) {
        for (Tile* tile : row) {
            tile->setMine(false);
            tile->setFlag(false);
            tile->setTexture(&textures["tile_hidden"]);
            tile->setRevealed(false);
        }
    }
    
    std::string filename = "boards/testBoard" + std::to_string(testNumber) + ".brd";
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string line;
        for (int i = 0; i < rows && std::getline(file, line); ++i) {
            for (int j = 0; j < columns && j < line.length(); ++j) {
                if (line[j] == '1') {
                    tiles[i][j]->setMine(true);
                }
            }
        }
        file.close();
    }
    
    flagCount = 0;
    gameOver = false;
    victory = false;
    faceSprite.setTexture(textures["face_happy"]);
    updateCounter();
}

void Board::reset() {
    std::cout << "Resetting board" << std::endl;
    
    // Clear all tile states
    for (auto& row : tiles) {
        for (Tile* tile : row) {
            tile->setMine(false);
            tile->setFlag(false);
            tile->setTexture(&textures["tile_hidden"]);
            tile->setRevealed(false);
        }
    }
    
    // Reinitialize board
    placeMines();
    flagCount = 0;
    gameOver = false;
    victory = false;
    debugMode = false;
    faceSprite.setTexture(textures["face_happy"]);
    updateCounter();
    std::cout << "Board reset complete" << std::endl;
}

void Board::revealTile(int x, int y) {
    if (x >= 0 && x < rows && y >= 0 && y < columns) {
        Tile* tile = tiles[x][y];
        if (!tile->isRevealed() && !tile->isFlagged()) {
            tile->reveal();
            tile->setTexture(&textures["tile_revealed"]);
            if (tile->countAdjacentMines() == 0) {
                for (Tile* adj : tile->getAdjacentTiles()) {
                    int adjX = static_cast<int>(adj->getSprite().getPosition().y / 32);
                    int adjY = static_cast<int>(adj->getSprite().getPosition().x / 32);
                    if (adjX >= 0 && adjX < rows && adjY >= 0 && adjY < columns) {
                        revealTile(adjX, adjY);
                    }
                }
            }
        }
    }
}

void Board::checkVictory() {
    bool allNonMinesRevealed = true;
    bool allMinesFlagged = true;
    int flaggedMines = 0;
    
    for (auto& row : tiles) {
        for (Tile* tile : row) {
            // Check if any non-mine tiles are not revealed
            if (!tile->isMine() && !tile->isRevealed()) {
                allNonMinesRevealed = false;
            }
            // Check if all mines are flagged
            if (tile->isMine()) {
                if (!tile->isFlagged()) {
                    allMinesFlagged = false;
                } else {
                    flaggedMines++;
                }
            }
        }
    }
    
    std::cout << "Victory check: NonMinesRevealed=" << allNonMinesRevealed
              << ", MinesFlagged=" << allMinesFlagged << ", FlaggedMines=" << flaggedMines
              << ", flagCount=" << flagCount << ", mineCount=" << mineCount << std::endl;
    
    // Victory if all non-mine tiles are revealed OR all mines are flagged correctly
    //Added 4/20/25
    if (allNonMinesRevealed || (allMinesFlagged && flaggedMines == mineCount && flagCount == mineCount)) {
        std::cout << "Victory condition met" << std::endl;
        endGame(true);
    }
}

void Board::endGame(bool win) {
    gameOver = true;
    victory = win;
    
    if (win) {
        std::cout << "Setting face_win texture" << std::endl;
        for (auto& row : tiles) {
            for (Tile* tile : row) {
                if (tile->isMine() && !tile->isFlagged()) {
                    tile->setFlag(true);
                    flagCount++;
                }
            }
        }
        faceSprite.setTexture(textures["face_win"]);
        updateCounter();
    }
    else {
        for (auto& row : tiles) {
            for (Tile* tile : row) {
                if (tile->isMine()) {
                    tile->reveal();
                    tile->setTexture(&textures["tile_revealed"]);
                    // Mine sprite drawn in draw() during game over
                }
            }
        }
        faceSprite.setTexture(textures["face_lose"]);
    }
}

void Board::updateCounter() {
    int remaining = mineCount - flagCount;
    if (remaining < -99) remaining = -99;
    if (remaining > 999) remaining = 999;
    
    int digits[3] = {0, 0, 0};
    if (remaining < 0) {
        digits[0] = 10; // Negative sign
        remaining = -remaining;
    }
    
    digits[2] = remaining % 10;
    remaining /= 10;
    digits[1] = remaining % 10;
    remaining /= 10;
    digits[0] = (digits[0] == 10) ? 10 : remaining % 10;
    
    for (int i = 0; i < 3; ++i) {
        counterSprites[i].setTextureRect(sf::IntRect(digits[i] * 21, 0, 21, 32));
    }
}

int Board::getWidth() const {
    return columns * 32;
}

int Board::getHeight() const {
    return rows * 32 + 100;
}