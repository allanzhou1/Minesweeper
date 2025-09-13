//
// Created by allan on 12/2/2024.
//

#ifndef TOOLBOX_H
#define TOOLBOX_H

#include <SFML/Graphics.hpp>
#include "GameState.h"
#include "Button.h"

class GameState;
class Tile;
class Button;

class Toolbox {
public:
    sf::RenderWindow window;
    GameState* gameState;
    Button* debugButton;
    Button* newGameButton;
    Button* testButton1;
    Button* testButton2;
    static Toolbox& getInstance();
    std::vector<std::vector<bool>> mines;
    sf::Vector2i arrayDimensions;
    int numberOfMines;
    int numRevealed;
    bool test = false;
    sf::Texture debug;
    sf::Texture digits;
    sf::Texture face_happy;
    sf::Texture face_lose;
    sf::Texture face_win;
    sf::Texture flag;
    sf::Texture mine;
    sf::Texture test_1;
    sf::Texture test_2;
    sf::Texture test_3;
    sf::Texture tile_hidden;
    sf::Texture tile_revealed;
    std::vector<sf::Texture> nums;
    sf::RenderTexture renderTexture;
    sf::Sprite* lose;
    sf::Sprite* win;
    sf::Sprite* happy;
    std::vector<sf::Sprite> numSprites;
    sf::Sprite digit1;
    sf::Sprite digit2;
    sf::Sprite digit3;
    int flags;
    bool random = true;
    int numRandomMines = 50;
    bool debugClick = false;
private:
    Toolbox();
};



#endif //TOOLBOX_H
