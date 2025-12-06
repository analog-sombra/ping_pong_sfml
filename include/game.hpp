#ifndef __GAME_HPP__
#define __GAME_HPP__

#include <SFML/Graphics.hpp>
#include "paddle.hpp"
#include "ball.hpp"
#include "constants.hpp"
#include "ui.hpp"
#include "gamestate.hpp"

class Game
{
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
    Paddle player;
    Paddle ai;
    Ball ball;
    UI ui;
    GameState currentState;
    sf::Font font;
    bool playerWon;
    
    void handleInput();
    void drawBG();
    void checkCollisions();
    void updateAI();
    void checkBallOutOfBounds();
    void resetBall();
    void checkWinCondition();
    
    // State-specific methods
    void updateMainMenu();
    void updatePlaying();
    void updatePaused();
    void updateGameOver();
    void drawMainMenu();
    void drawPlaying();
    void drawPaused();
    void drawGameOver();
};

#endif // __GAME_HPP__