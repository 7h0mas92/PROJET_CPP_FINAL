#pragma once

#include <SFML/Graphics.hpp>
#include "Snake.hpp"

class Food {
public:
    Food(int gridWidth, int gridHeight, int cellSize);
    
    void spawn(const std::deque<SnakeSegment>& snakeSegments);
    void draw(sf::RenderWindow& window);
    
    int getX() const { return x; }
    int getY() const { return y; }
    
    bool isEatenBy(const SnakeSegment& head) const {
        return x == head.x && y == head.y;
    }
    
private:
    int x, y;
    int gridWidth, gridHeight;
    int cellSize;
};
