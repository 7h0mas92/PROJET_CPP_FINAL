#include "Food.hpp"
#include <random>
#include <ctime>

Food::Food(int gridWidth, int gridHeight, int cellSize)
    : x(0), y(0), gridWidth(gridWidth), gridHeight(gridHeight), cellSize(cellSize) {
    spawn({});
}

void Food::spawn(const std::deque<SnakeSegment>& snakeSegments) {
    static std::mt19937 gen(static_cast<unsigned>(std::time(nullptr)));
    std::uniform_int_distribution<> distX(0, gridWidth - 1);
    std::uniform_int_distribution<> distY(0, gridHeight - 1);
    
    bool validPosition = false;
    while (!validPosition) {
        x = distX(gen);
        y = distY(gen);
        
        // Make sure food doesn't spawn on snake
        validPosition = true;
        for (const auto& segment : snakeSegments) {
            if (segment.x == x && segment.y == y) {
                validPosition = false;
                break;
            }
        }
    }
}

void Food::draw(sf::RenderWindow& window) {
    sf::RectangleShape food(sf::Vector2f(cellSize - 1, cellSize - 1));
    food.setPosition(sf::Vector2f(x * cellSize + 1, y * cellSize + 1));
    food.setFillColor(sf::Color::Red);
    window.draw(food);
}
