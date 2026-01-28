#pragma once

#include <SFML/Graphics.hpp>
#include "Snake.hpp"
#include "Food.hpp"
#include "GameState.hpp"

class SnakeGame {
public:
    SnakeGame();
    
    void run();
    
private:
    sf::RenderWindow window;
    Snake snake;
    Food food;
    GameState state;
    int score = 0;
    int highScore = 0;
    sf::Font font;
    
    static constexpr int WINDOW_WIDTH = 1280;
    static constexpr int WINDOW_HEIGHT = 720;
    static constexpr int GRID_WIDTH = 64;
    static constexpr int GRID_HEIGHT = 36;
    static constexpr int CELL_SIZE = 20;
    
    void handleInput();
    void update();
    void draw();
    void drawMenu();
    void drawGameOver();
    void loadFont();
    void resetGame();
};
