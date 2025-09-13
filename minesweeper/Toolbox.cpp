//
// Created by allan on 12/2/2024.
//

#include "Toolbox.h"

Toolbox::Toolbox()
{
    window.create(sf::VideoMode(800, 600), "P4 - Minesweeper, Allan Zhou");
    arrayDimensions.x = 25;
    arrayDimensions.y = 16;
    numberOfMines = numRandomMines;
    flags = numberOfMines;
    numRevealed = 0;
    debug.loadFromFile("./images/debug.png");
    digits.loadFromFile("./images/digits.png");
    face_happy.loadFromFile("./images/face_happy.png");
    face_lose.loadFromFile("./images/face_lose.png");
    face_win.loadFromFile("./images/face_win.png");
    flag.loadFromFile("./images/flag.png");
    mine.loadFromFile("./images/mine.png");
    test_1.loadFromFile("./images/test_1.png");
    test_2.loadFromFile("./images/test_2.png");
    test_3.loadFromFile("./images/Test_3.png");
    tile_hidden.loadFromFile("./images/tile_hidden.png");
    tile_revealed.loadFromFile("./images/tile_revealed.png");
    for(int i = 1; i <= 8; i++)
    {
        sf::Texture temp;
        temp.loadFromFile("./images/number_"  + std::to_string(i) + ".png");
        nums.push_back(temp);
    }
    for(int i = 0; i < 11; i++)
    {
        sf::Rect<int> rectangle;
        rectangle = sf::Rect(i * 21, 0, 21, 32);
        sf::Sprite tempSprite = sf::Sprite(digits, rectangle);
        numSprites.push_back(tempSprite);
    }
    renderTexture.create(32,32);
    renderTexture.clear(sf::Color::Transparent);
    sf::Sprite spriteF(flag);
    sf::Sprite spriteHs(tile_hidden);
    renderTexture.draw(spriteHs);
    renderTexture.draw(spriteF);
    renderTexture.display();
    flag = renderTexture.getTexture();
    renderTexture.clear(sf::Color::Transparent);
    sf::Sprite spriteMine(mine);
    renderTexture.draw(spriteHs);
    renderTexture.draw(spriteMine);
    renderTexture.display();
    mine = renderTexture.getTexture();


    sf::Sprite revealed(tile_revealed);
    for(int i = 0; i < 8; i++)
    {
        sf::Sprite number(nums[i]);
        renderTexture.clear(sf::Color::Transparent);
        renderTexture.draw(revealed);
        renderTexture.draw(number);
        renderTexture.display();
        nums[i] = renderTexture.getTexture();
    }
    lose = new sf::Sprite(face_lose);
    win = new sf::Sprite(face_win);
    happy = new sf::Sprite(face_happy);
}

Toolbox& Toolbox::getInstance()
{
    static Toolbox instance;
    return instance;
}
