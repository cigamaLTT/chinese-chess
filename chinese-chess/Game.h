#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include "AssetManager.h"

class Game {
private:
    sf::RenderWindow window;
    AssetManager assetManager;
    Board board;

public:
    Game();
    void run();
};
