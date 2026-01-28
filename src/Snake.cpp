#include "Snake.hpp"
#include <algorithm>

Snake::Snake(int gridWidth, int gridHeight, int cellSize)
    : gridWidth(gridWidth), gridHeight(gridHeight), cellSize(cellSize) {
    // Initialize snake at the center with 3 segments
    int startX = gridWidth / 2;
    int startY = gridHeight / 2;
    
    segments.push_back(SnakeSegment(startX, startY));
    segments.push_back(SnakeSegment(startX - 1, startY));
    segments.push_back(SnakeSegment(startX - 2, startY));
}

void Snake::update() {
    moveCounter++;
    
    if (moveCounter >= MOVE_DELAY) {
        moveCounter = 0;
        
        // Update direction
        dirX = nextDirX;
        dirY = nextDirY;
        
        // Calculate new head position
        SnakeSegment newHead(
            (segments.front().x + dirX + gridWidth) % gridWidth,
            (segments.front().y + dirY + gridHeight) % gridHeight
        );
        
        segments.push_front(newHead);
        
        // Remove tail (unless food was eaten - handled by Game)
        segments.pop_back();
    }
}

void Snake::draw(sf::RenderWindow& window) {
    // Draw head
    if (!segments.empty()) {
        sf::RectangleShape head(sf::Vector2f(cellSize - 1, cellSize - 1));
        head.setPosition(sf::Vector2f(
            segments.front().x * cellSize + 1,
            segments.front().y * cellSize + 1
        ));
        head.setFillColor(sf::Color::Green);
        window.draw(head);
        
        // Draw body
        for (size_t i = 1; i < segments.size(); ++i) {
            sf::RectangleShape body(sf::Vector2f(cellSize - 1, cellSize - 1));
            body.setPosition(sf::Vector2f(
                segments[i].x * cellSize + 1,
                segments[i].y * cellSize + 1
            ));
            body.setFillColor(sf::Color(0, 200, 0));
            window.draw(body);
        }
    }
}

void Snake::changeDirection(int dx, int dy) {
    // Prevent the snake from reversing into itself
    if ((dx != -dirX || dy != -dirY) && (dx != 0 || dy != 0)) {
        nextDirX = dx;
        nextDirY = dy;
    }
}

void Snake::reset() {
    segments.clear();
    dirX = 1;
    dirY = 0;
    nextDirX = 1;
    nextDirY = 0;
    moveCounter = 0;
    
    int startX = gridWidth / 2;
    int startY = gridHeight / 2;
    
    segments.push_back(SnakeSegment(startX, startY));
    segments.push_back(SnakeSegment(startX - 1, startY));
    segments.push_back(SnakeSegment(startX - 2, startY));
}

bool Snake::isSelfColliding() const {
    if (segments.size() < 2) return false;
    
    const SnakeSegment& head = segments.front();
    for (size_t i = 1; i < segments.size(); ++i) {
        if (head == segments[i]) {
            return true;
        }
    }
    return false;
}

bool Snake::isOutOfBounds() const {
    const SnakeSegment& head = segments.front();
    return head.x < 0 || head.x >= gridWidth || 
           head.y < 0 || head.y >= gridHeight;
}
