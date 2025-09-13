//
// Created by allan on 12/2/2024.
//

#ifndef TILE_H
#define TILE_H

#include <SFML/Graphics.hpp>
#include <array>
#include "Toolbox.h"
#include "GameState.h"

class Tile {
public:
    enum State { REVEALED, HIDDEN, FLAGGED, EXPLODED };
    Tile(sf::Vector2f position);
    sf::Vector2f getLocation();
    State getState();
    std::array<Tile*, 8>& getNeighbors();
    void setState(State _state);
    void setNeighbors(std::array<Tile*, 8> _neighbors);
    void onClickLeft();
    void onClickRight();
    void draw();
protected:
    void revealNeighbors();
private:
    sf::Vector2f location;
    State state = HIDDEN;
    std::array<Tile*, 8> neighbors;
    int num = -1;
    sf::Sprite sprite;
    bool flagged = false;;
};



#endif //TILE_H
