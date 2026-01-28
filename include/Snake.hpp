#pragma once

#include <SFML/Graphics.hpp>
#include <deque>
#include <vector>

struct SnakeSegment {
    int x;
    int y;
    
    SnakeSegment(int x = 0, int y = 0) : x(x), y(y) {}
    
    bool operator==(const SnakeSegment& other) const {
        return x == other.x && y == other.y;
    }
};

class Snake {
public:
    Snake(int gridWidth, int gridHeight, int cellSize);
    
    void update();
    void draw(sf::RenderWindow& window);
    void changeDirection(int dx, int dy);
    void reset();
    
    const std::deque<SnakeSegment>& getSegments() const { return segments; }
    SnakeSegment getHead() const { return segments.front(); }
    bool isSelfColliding() const;
    bool isOutOfBounds() const;
    int getLength() const { return segments.size(); }
    
private:
    std::deque<SnakeSegment> segments;
    int dirX = 1, dirY = 0;
    int nextDirX = 1, nextDirY = 0;
    int gridWidth, gridHeight;
    int cellSize;
    int moveCounter = 0;
    
    const int MOVE_DELAY = 5; // Frames before moving
};
