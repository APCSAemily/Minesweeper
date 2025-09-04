
// main.cpp
// Author: Yiqiao (Emily) Huang
// Version: 1.0 - April 2025
// Description: Implementation of the main.cpp file for a Minesweeper game.


#include "Board.h"
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    Board board;
    board.loadConfig("boards/config.cfg"); // Load board settings from config file
    board.initialize(); //Set up board with those settings
    
    sf::RenderWindow window(sf::VideoMode(board.getWidth(), board.getHeight()), "Minesweeper");
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left || event.mouseButton.button == sf::Mouse::Right) {
                    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                    if (mousePos.x >= 0 && mousePos.x < board.getWidth() && mousePos.y >= 0 && mousePos.y < board.getHeight()) {
                        bool rightClick = (event.mouseButton.button == sf::Mouse::Right);
                        std::cout << "Event: Click at (" << mousePos.x << ", " << mousePos.y << "), Right: " << rightClick << std::endl;
                        board.handleClick(mousePos, rightClick);
                    }
                    else {
                        std::cout << "Event: Click outside window bounds (" << mousePos.x << ", " << mousePos.y << ")" << std::endl;
                    }
                }
            }
        }
        
        window.clear(sf::Color::White);
        board.draw(window);
        window.display();
    }
    
    return 0;
}