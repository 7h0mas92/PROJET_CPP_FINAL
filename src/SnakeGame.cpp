#include "SnakeGame.hpp"
#include <sstream>
#include <fstream>
#include <iostream>

SnakeGame::SnakeGame()
    : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Snake Game"),
      snake(GRID_WIDTH, GRID_HEIGHT, CELL_SIZE),
      food(GRID_WIDTH, GRID_HEIGHT, CELL_SIZE),
      state(GameState::MENU) {
    window.setFramerateLimit(60);
    loadFont();
}

void SnakeGame::loadFont() {
    // Try to load a system font
    #ifdef __APPLE__
    if (!font.openFromFile("/Library/Fonts/Arial Unicode.ttf")) {
        if (!font.openFromFile("/System/Library/Fonts/Helvetica.ttc")) {
            if (!font.openFromFile("/System/Library/Fonts/HelveticaNeue.ttc")) {
                std::cerr << "Warning: Could not load font. Text rendering will be unavailable." << std::endl;
            }
        }
    }
    #elif _WIN32
    if (!font.openFromFile("C:\\Windows\\Fonts\\arial.ttf")) {
        std::cerr << "Warning: Could not load font. Text rendering will be unavailable." << std::endl;
    }
    #else
    if (!font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        std::cerr << "Warning: Could not load font. Text rendering will be unavailable." << std::endl;
    }
    #endif
}

void SnakeGame::run() {
    while (window.isOpen() && state != GameState::QUIT) {
        handleInput();
        update();
        draw();
    }
}

void SnakeGame::handleInput() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            state = GameState::QUIT;
        } else if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
            if (keyEvent->code == sf::Keyboard::Key::Escape) {
                window.close();
                state = GameState::QUIT;
            }
            
            if (state == GameState::MENU) {
                if (keyEvent->code == sf::Keyboard::Key::Enter) {
                    state = GameState::PLAYING;
                    resetGame();
                }
            } else if (state == GameState::PLAYING) {
                if (keyEvent->code == sf::Keyboard::Key::Space) {
                    state = GameState::PAUSED;
                }
                // Arrow keys or WASD for movement
                if (keyEvent->code == sf::Keyboard::Key::Up || keyEvent->code == sf::Keyboard::Key::W) {
                    snake.changeDirection(0, -1);
                } else if (keyEvent->code == sf::Keyboard::Key::Down || keyEvent->code == sf::Keyboard::Key::S) {
                    snake.changeDirection(0, 1);
                } else if (keyEvent->code == sf::Keyboard::Key::Left || keyEvent->code == sf::Keyboard::Key::A) {
                    snake.changeDirection(-1, 0);
                } else if (keyEvent->code == sf::Keyboard::Key::Right || keyEvent->code == sf::Keyboard::Key::D) {
                    snake.changeDirection(1, 0);
                }
            } else if (state == GameState::PAUSED) {
                if (keyEvent->code == sf::Keyboard::Key::Space) {
                    state = GameState::PLAYING;
                }
            } else if (state == GameState::GAME_OVER) {
                if (keyEvent->code == sf::Keyboard::Key::Enter) {
                    state = GameState::MENU;
                }
            }
        }
    }
}

void SnakeGame::update() {
    if (state == GameState::PLAYING) {
        snake.update();
        
        // Check if food is eaten
        if (food.isEatenBy(snake.getHead())) {
            score += 10;
            if (score > highScore) {
                highScore = score;
            }
            // Add segment to body - need to get mutable reference
            auto& segments = const_cast<std::deque<SnakeSegment>&>(snake.getSegments());
            segments.push_back(SnakeSegment(0, 0));
            food.spawn(snake.getSegments());
        }
        
        // Check collisions
        if (snake.isSelfColliding()) {
            state = GameState::GAME_OVER;
        }
        
        // Check out of bounds (with wrapping)
        // Actually, we use wrapping, so no game over here
    }
}

void SnakeGame::draw() {
    window.clear(sf::Color::Black);
    
    // Draw grid
    sf::Color gridColor(50, 50, 50);
    for (int i = 0; i <= GRID_WIDTH; ++i) {
        sf::VertexArray line(sf::PrimitiveType::LineStrip, 2);
        line[0].position = sf::Vector2f(i * CELL_SIZE, 0);
        line[1].position = sf::Vector2f(i * CELL_SIZE, GRID_HEIGHT * CELL_SIZE);
        line[0].color = gridColor;
        line[1].color = gridColor;
        window.draw(line);
    }
    
    for (int i = 0; i <= GRID_HEIGHT; ++i) {
        sf::VertexArray line(sf::PrimitiveType::LineStrip, 2);
        line[0].position = sf::Vector2f(0, i * CELL_SIZE);
        line[1].position = sf::Vector2f(GRID_WIDTH * CELL_SIZE, i * CELL_SIZE);
        line[0].color = gridColor;
        line[1].color = gridColor;
        window.draw(line);
    }
    
    if (state == GameState::MENU) {
        drawMenu();
    } else if (state == GameState::PLAYING || state == GameState::PAUSED) {
        snake.draw(window);
        food.draw(window);
        
        // Draw score
        sf::Text scoreText(font, "Score: " + std::to_string(score), 20);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(sf::Vector2f(10, 10));
        window.draw(scoreText);
        
        sf::Text highScoreText(font, "High Score: " + std::to_string(highScore), 20);
        highScoreText.setFillColor(sf::Color::Yellow);
        highScoreText.setPosition(sf::Vector2f(WINDOW_WIDTH - 250, 10));
        window.draw(highScoreText);
        
        if (state == GameState::PAUSED) {
            sf::Text pauseText(font, "PAUSED - Press SPACE to continue", 30);
            pauseText.setFillColor(sf::Color::White);
            pauseText.setPosition(sf::Vector2f(WINDOW_WIDTH / 2 - 300, WINDOW_HEIGHT / 2 - 50));
            window.draw(pauseText);
        }
    } else if (state == GameState::GAME_OVER) {
        drawGameOver();
    }
    
    window.display();
}

void SnakeGame::drawMenu() {
    sf::Text titleText(font, "SNAKE GAME", 60);
    titleText.setFillColor(sf::Color::Green);
    titleText.setPosition(sf::Vector2f(WINDOW_WIDTH / 2 - 250, WINDOW_HEIGHT / 2 - 150));
    window.draw(titleText);
    
    sf::Text instructionsText(font, "Use Arrow Keys or WASD to move\n"
                                     "Space to pause/unpause\n"
                                     "Eat the red food to grow\n"
                                     "\n\n"
                                     "Press ENTER to start", 20);
    instructionsText.setFillColor(sf::Color::White);
    instructionsText.setPosition(sf::Vector2f(WINDOW_WIDTH / 2 - 250, WINDOW_HEIGHT / 2));
    window.draw(instructionsText);
}

void SnakeGame::drawGameOver() {
    sf::Text gameOverText(font, "GAME OVER", 60);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(sf::Vector2f(WINDOW_WIDTH / 2 - 250, WINDOW_HEIGHT / 2 - 150));
    window.draw(gameOverText);
    
    sf::Text scoreText(font, "Score: " + std::to_string(score) + 
                              "\nHigh Score: " + std::to_string(highScore) +
                              "\n\nPress ENTER to return to menu", 25);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(sf::Vector2f(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2));
    window.draw(scoreText);
}

void SnakeGame::resetGame() {
    snake.reset();
    food.spawn(snake.getSegments());
    score = 0;
}
