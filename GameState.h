//
// Created by allan on 12/2/2024.
//

#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "Tile.h"
#include "Toolbox.h"
#include <random>

class Tile;

class GameState {
public:
    enum PlayStatus { WIN, LOSS, PLAYING };
    GameState(sf::Vector2i _dimensions = sf::Vector2i(25, 16), int _numberOfMines = 50);
    GameState(const char* filepath);
    int getFlagCount();
    int getMineCount();
    Tile* getTile(int x, int y);
    PlayStatus getPlayStatus();
    void setPlayStatus(PlayStatus _status);
private:
    sf::Vector2i dimensions;
    int flags;
    int mines;
    PlayStatus playStatus;
    std::vector<std::vector<Tile*>> tiles;
};



#endif //GAMESTATE_H
