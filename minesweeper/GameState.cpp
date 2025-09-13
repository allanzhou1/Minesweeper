//
// Created by allan on 12/2/2024.
//

#include "GameState.h"
#include <fstream>

GameState::GameState(sf::Vector2i _dimensions, int _numberOfMines)
{
    dimensions = _dimensions;
    mines = _numberOfMines;
    flags = mines;
    playStatus = PLAYING;

    tiles.resize(dimensions.y);
    for (int i = 0; i < dimensions.y; i++)
    {
        tiles[i].resize(dimensions.x);
    }
    for (int r = 0; r < tiles.size(); r++)
    {
        for (int c = 0; c < tiles[0].size(); c++)
        {
            tiles[r][c] = new Tile(sf::Vector2f(r,c));
        }
    }

    std::array<Tile*, 8> allNeighbors;
    for (int r = 0; r < tiles.size(); r++)
    {
        for (int c = 0; c < tiles[0].size(); c++)
        {
            allNeighbors[0] = r > 0 && c > 0 ? tiles[r - 1][c - 1] : nullptr;
            allNeighbors[1] = r > 0 ? tiles[r - 1][c] : nullptr;
            allNeighbors[2] = r > 0 && c < tiles[0].size() - 1 ? tiles[r - 1][c + 1] : nullptr;
            allNeighbors[3] = c > 0 ? tiles[r][c - 1] : nullptr;
            allNeighbors[4] = c < tiles[0].size() - 1 ? tiles[r][c + 1] : nullptr;
            allNeighbors[5] = r < tiles.size() - 1 && c > 0 ? tiles[r + 1][c - 1] : nullptr;
            allNeighbors[6] = r < tiles.size() - 1 ? tiles[r + 1][c] : nullptr;
            allNeighbors[7] = r < tiles.size() - 1 && c < tiles[0].size() - 1 ? tiles[r + 1][c + 1] : nullptr;
            tiles[r][c]->setNeighbors(allNeighbors);
        }
    }
}

GameState::GameState(const char* filepath)
{
    std::vector<std::vector<bool>> temp;
    std::ifstream file(filepath);
    std::string line;
    int count = 0;
    mines = 0;
    flags = 0;
    playStatus = PLAYING;
    while(std::getline(file, line))
    {
        if(line.size() != 0)
        {
            temp.push_back(std::vector <bool>());
            for(char c : line)
            {
                if(c == '0')
                {
                    temp[count].push_back(false);
                }
                else
                {
                    temp[count].push_back(true);
                    mines++;
                    flags++;
                }
            }
            count++;
        }
    }
    Toolbox::getInstance().mines = temp;
    dimensions = sf::Vector2i(temp.size(), temp[0].size());
    tiles.resize(dimensions.x);
    for (int i = 0; i < dimensions.x; i++)
    {
        tiles[i].resize(dimensions.y);
    }
    for (int r = 0; r < tiles.size(); r++)
    {
        for (int c = 0; c < tiles[0].size(); c++)
        {
            tiles[r][c] = new Tile(sf::Vector2f(r,c));
        }
    }

    std::array<Tile*, 8> allNeighbors;
    for (int r = 0; r < tiles.size(); r++)
    {
        for (int c = 0; c < tiles[0].size(); c++)
        {
            allNeighbors[0] = r > 0 && c > 0 ? tiles[r - 1][c - 1] : nullptr;
            allNeighbors[1] = r > 0 ? tiles[r - 1][c] : nullptr;
            allNeighbors[2] = r > 0 && c < tiles[0].size() - 1 ? tiles[r - 1][c + 1] : nullptr;
            allNeighbors[3] = c > 0 ? tiles[r][c - 1] : nullptr;
            allNeighbors[4] = c < tiles[0].size() - 1 ? tiles[r][c + 1] : nullptr;
            allNeighbors[5] = r < tiles.size() - 1 && c > 0 ? tiles[r + 1][c - 1] : nullptr;
            allNeighbors[6] = r < tiles.size() - 1 ? tiles[r + 1][c] : nullptr;
            allNeighbors[7] = r < tiles.size() - 1 && c < tiles[0].size() - 1 ? tiles[r + 1][c + 1] : nullptr;
            tiles[r][c]->setNeighbors(allNeighbors);
        }
    }
    Toolbox::getInstance().flags = flags;
    Toolbox::getInstance().numberOfMines = mines;
}


int GameState::getFlagCount()
{
    return flags;
}

int GameState::getMineCount()
{
    return mines;
}

Tile* GameState::getTile(int x, int y)
{
    return tiles[x][y];
}

GameState::PlayStatus GameState::getPlayStatus()
{
    return playStatus;
}

void GameState::setPlayStatus(PlayStatus _status)
{
    playStatus = _status;
}
