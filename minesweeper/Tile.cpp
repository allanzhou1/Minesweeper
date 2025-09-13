//
// Created by allan on 12/2/2024.
//

#include "Tile.h"

Tile::Tile(sf::Vector2f position)
{
    location = position;
    sprite.setTexture(Toolbox::getInstance().tile_hidden);
    sprite.setPosition(location.y * Toolbox::getInstance().tile_hidden.getSize().y, location.x * Toolbox::getInstance().tile_hidden.getSize().x);
    std::vector<std::vector<bool>> allMines = Toolbox::getInstance().mines;
    if(!allMines[location.x][location.y])
    {
        num = 0;
        for(int r = -1; r <= 1; r++)
        {
            for(int c = -1; c <= 1; c++)
            {
                if(location.x + r >= 0 && location.x + r < allMines.size() && location.y + c >= 0 && location.y + c < allMines[0].size() && allMines[location.x + r][location.y + c])
                {
                    num++;
                }
            }
        }
    }
}

sf::Vector2f Tile::getLocation()
{
    return location;
}

Tile::State Tile::getState()
{
    return state;
}

std::array<Tile*, 8>& Tile::getNeighbors()
{
    return neighbors;
}

void Tile::setState(State _state)
{
    if(flagged && !Toolbox::getInstance().debugClick)
    {
        state = FLAGGED;
    } else
    {
        state = _state;
    }
    if(state == HIDDEN)
    {
        sprite.setTexture(Toolbox::getInstance().tile_hidden);
    }
    else if(state == FLAGGED && _state != EXPLODED)
    {
        sprite.setTexture(Toolbox::getInstance().flag);
    }
    else if(state == REVEALED)
    {
        if(num == 0)
        {
            sprite.setTexture(Toolbox::getInstance().tile_revealed);
        } else
        {
            sprite.setTexture(Toolbox::getInstance().nums[num - 1]);
        }
    }
    else if(state == EXPLODED)
    {
        sprite.setTexture(Toolbox::getInstance().mine);
    }
}


void Tile::setNeighbors(std::array<Tile*, 8> _neighbors)
{
    neighbors = _neighbors;
}

void Tile::onClickLeft()
{
    Toolbox &toolbox = Toolbox::getInstance();
    if(state == HIDDEN && num == -1 && !toolbox.debugClick)
    {
        setState(EXPLODED);
        toolbox.gameState->setPlayStatus(GameState::LOSS);
        toolbox.newGameButton->setSprite(toolbox.lose);
    }
    else if(state == HIDDEN && num == 0)
    {
        setState(REVEALED);
        toolbox.numRevealed++;
        revealNeighbors();
    }
    else if(state == HIDDEN)
    {
        setState(REVEALED);
        toolbox.numRevealed++;
    }
}

void Tile::onClickRight()
{
    Toolbox &toolbox = Toolbox::getInstance();
    if(state == HIDDEN)
    {
        toolbox.flags--;
        flagged = true;
        setState(FLAGGED);
    }
    else if(state == FLAGGED)
    {
        setState(HIDDEN);
        toolbox.flags++;
        flagged = false;
    }
    else if(state == EXPLODED && !flagged)
    {
        toolbox.flags--;
        flagged = true;
    }
    else if(state == EXPLODED)
    {
        toolbox.flags++;
        flagged = false;
    }
}

void Tile::draw()
{
    Toolbox::getInstance().window.draw(sprite);
}

void Tile::revealNeighbors()
{
    Toolbox &toolbox = toolbox.getInstance();
    for(int i = 0; i < neighbors.size(); i++)
    {
        if(neighbors[i] != nullptr && neighbors[i]->getState() != REVEALED && neighbors[i]->getState() != FLAGGED)
        {
            neighbors[i]->setState(REVEALED);
            toolbox.numRevealed++;
            if(neighbors[i]->num == 0)
            {
                neighbors[i]->revealNeighbors();
            }
        }
    }
}