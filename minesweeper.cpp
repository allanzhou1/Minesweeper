#include <iostream>
#include <SFML/Graphics.hpp>
#include "minesweeper.h"
#include "Toolbox.h"

bool getDebugMode()
{
    return Toolbox::getInstance().debugClick;
}


void render()
{
    sf::RenderWindow &window = Toolbox::getInstance().window;
    Toolbox &toolbox = Toolbox::getInstance();
    for(int i = 0; i < 16; i++)
    {
        for(int j = 0; j < 25; j++)
        {
            toolbox.gameState->getTile(i, j)->draw();
        }
    }
    window.draw(*toolbox.newGameButton->getSprite());
    window.draw(*toolbox.debugButton->getSprite());
    window.draw(*toolbox.testButton1->getSprite());
    window.draw(*toolbox.testButton2->getSprite());

    if(toolbox.flags >= 0)
    {
        toolbox.digit1 = toolbox.numSprites[toolbox.flags / 100];
        toolbox.digit2 = toolbox.numSprites[toolbox.flags / 10 % 10];
        toolbox.digit3 = toolbox.numSprites[toolbox.flags % 10];
    }
    else
    {
        toolbox.digit1 = toolbox.numSprites[10];
        toolbox.digit2 = toolbox.numSprites[-1 * toolbox.flags / 10];
        toolbox.digit3 = toolbox.numSprites[-1 * toolbox.flags % 10];
    }

    toolbox.digit1.setPosition(0, toolbox.arrayDimensions.y * 32);
    toolbox.digit2.setPosition(21, toolbox.arrayDimensions.y * 32);
    toolbox.digit3.setPosition(42, toolbox.arrayDimensions.y * 32);
    window.draw(toolbox.digit1);
    window.draw(toolbox.digit2);
    window.draw(toolbox.digit3);
}

void toggleDebugMode()
{
    Toolbox::getInstance().debugClick = !Toolbox::getInstance().debugClick;
    for(int i = 0; i < Toolbox::getInstance().arrayDimensions.y; i++)
    {
        for(int j = 0; j < Toolbox::getInstance().arrayDimensions.x; j++)
        {
            if(Toolbox::getInstance().test == false && Toolbox::getInstance().mines[i][j] == true)
            {
                Toolbox::getInstance().gameState->getTile(i,j)->setState(Tile::State::EXPLODED);
            }
            else if(Toolbox::getInstance().test == true && Toolbox::getInstance().mines[i][j] == true)
            {
                Toolbox::getInstance().gameState->getTile(i,j)->setState(Tile::State::HIDDEN);
            }
        }
    }
    Toolbox::getInstance().test = !Toolbox::getInstance().test;
}

void restart()
{
    Toolbox &toolbox = Toolbox::getInstance();
    int newMines = Toolbox::getInstance().numRandomMines;
    toolbox.numRevealed = 0;
    toolbox.flags = toolbox.numberOfMines;
    sf::Vector2i& dimensions = Toolbox::getInstance().arrayDimensions;
    if(toolbox.random)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> distribx(0, dimensions.x - 1);
        std::uniform_int_distribution<int> distriby(0, dimensions.y - 1);
        std::vector temp(dimensions.y, std::vector<bool>(dimensions.x));
        for (int i = 0; i < newMines; i++)
        {
            int x = distribx(gen);
            int y = distriby(gen);
            while (temp[y][x])
            {
                x = distribx(gen);
                y = distriby(gen);
            }
            temp[y][x] = true;
        }
        Toolbox::getInstance().flags = newMines;
        Toolbox::getInstance().mines = temp;
        delete Toolbox::getInstance().gameState;
        toolbox.gameState = new GameState(toolbox.arrayDimensions, toolbox.numRandomMines);
    }
    toolbox.newGameButton->setSprite(toolbox.happy);
}

int launch()
{
    Toolbox& toolbox = Toolbox::getInstance();
    std::function res = restart;
    toolbox.newGameButton = new Button(sf::Vector2f(400 - toolbox.face_happy.getSize().x / 2, toolbox.arrayDimensions.y * 32), res);
    toolbox.newGameButton->setSprite(toolbox.happy);
    toolbox.debugButton = new Button(sf::Vector2f(400 + 3 * toolbox.debug.getSize().x / 2, toolbox.arrayDimensions.y * 32), toggleDebugMode);
    sf::Sprite* debug = new sf::Sprite(toolbox.debug);
    toolbox.debugButton->setSprite(debug);
    toolbox.testButton1 = new Button(sf::Vector2f(400 + 5 * toolbox.debug.getSize().x / 2, toolbox.arrayDimensions.y * 32), res);
    sf::Sprite* t1 = new sf::Sprite(toolbox.test_1);
    toolbox.testButton1->setSprite(t1);
    toolbox.testButton2 = new Button(sf::Vector2f(400 + 7 * toolbox.debug.getSize().x / 2, toolbox.arrayDimensions.y * 32), res);
    sf::Sprite* t2 = new sf::Sprite(toolbox.test_2);
    toolbox.testButton2->setSprite(t2);
    restart();
    sf::RenderWindow& window = Toolbox::getInstance().window;
    while(window.isOpen())
    {
        sf::Event event;
        while(window.pollEvent(event))
        {
            if(event.type == sf::Event::Closed)
            {
                window.close();
            }
            if(event.type == sf::Event::MouseButtonPressed)
            {
                if(event.mouseButton.button == sf::Mouse::Left)
                {
                    sf::Vector2i mouse = sf::Mouse::getPosition(window);
                    if(toolbox.gameState->getPlayStatus() == GameState::PLAYING && mouse.x >= 0 && mouse.x < toolbox.arrayDimensions.x*32 && mouse.y >= 0 && mouse.y < toolbox.arrayDimensions.y*32)
                    {
                        toolbox.gameState->getTile(mouse.y/32, mouse.x/32)->onClickLeft();
                        if(toolbox.numRevealed == toolbox.arrayDimensions.x * toolbox.arrayDimensions.y - toolbox.numberOfMines)
                        {
                            toolbox.gameState->setPlayStatus(GameState::WIN);
                            toolbox.newGameButton->setSprite(toolbox.win);
                        }
                    }
                    if(mouse.x >= 400 - toolbox.face_happy.getSize().x / 2 &&  mouse.x <= 400 + toolbox.face_happy.getSize().x / 2 && mouse.y >= toolbox.arrayDimensions.y * 32 && mouse.y <= toolbox.arrayDimensions.y * 32 + toolbox.face_happy.getSize().y)
                    {
                        toolbox.random = true;
                        toolbox.newGameButton->onClick();
                    }
                    if(toolbox.gameState->getPlayStatus() == GameState::PLAYING && mouse.x >= 400 + 3 * toolbox.face_happy.getSize().x / 2 &&  mouse.x <= 400 + 5 * toolbox.face_happy.getSize().x / 2 && mouse.y >= toolbox.arrayDimensions.y * 32 && mouse.y <= toolbox.arrayDimensions.y * 32 + toolbox.face_happy.getSize().y)
                    {
                        toolbox.debugButton->onClick();
                    }
                    if(mouse.x > 400 + 5 * toolbox.face_happy.getSize().x / 2 &&  mouse.x <= 400 + 7 * toolbox.face_happy.getSize().x / 2 && mouse.y >= toolbox.arrayDimensions.y * 32 && mouse.y <= toolbox.arrayDimensions.y * 32 + toolbox.face_happy.getSize().y)
                    {
                        toolbox.random = false;
                        delete toolbox.gameState;
                        toolbox.gameState = new GameState("./boards/testboard1.brd");
                        restart();
                    }
                    if(mouse.x > 400 + 7 * toolbox.face_happy.getSize().x / 2 &&  mouse.x <= 400 + 9 * toolbox.face_happy.getSize().x / 2 && mouse.y >= toolbox.arrayDimensions.y * 32 && mouse.y <= toolbox.arrayDimensions.y * 32 + toolbox.face_happy.getSize().y)
                    {
                        toolbox.random = false;
                        delete toolbox.gameState;
                        toolbox.gameState = new GameState("./boards/testboard2.brd");
                        restart();
                    }
                }
                if(toolbox.gameState->getPlayStatus() == GameState::PLAYING && event.mouseButton.button == sf::Mouse::Right)
                {
                    sf::Vector2i mouse = sf::Mouse::getPosition(window);
                    if(mouse.x >= 0 && mouse.x < toolbox.arrayDimensions.x*32 && mouse.y >= 0 && mouse.y < toolbox.arrayDimensions.y*32)
                    {
                        toolbox.gameState->getTile(mouse.y/32, mouse.x/32)->onClickRight();
                    }
                }
            }
        }
        window.clear(sf::Color::White);
        render();
        window.display();
    }
    return 0;
}

int main()
{
    return launch();
}
