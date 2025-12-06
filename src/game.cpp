#include "game.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

Game::Game()
    : window(sf::VideoMode({Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT}), Constants::WINDOW_TITLE),
      player({Constants::PADDLE_OFFSET_FROM_EDGE, Constants::WINDOW_HEIGHT / 2.f}),
      ai({Constants::WINDOW_WIDTH - Constants::PADDLE_OFFSET_FROM_EDGE - Constants::PADDLE_WIDTH, Constants::WINDOW_HEIGHT / 2.f}),
      ball(),
      ui(),
      currentState(GameState::MainMenu),
      playerWon(false)
{
    window.setFramerateLimit(Constants::FRAMERATE_LIMIT);
    
    // Load font for menus
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        // Font loading failed
    }
}

void Game::run()
{
    // run the program as long as the window is open
    while (window.isOpen())
    {
        handleInput();
        
        // Update based on current state
        switch (currentState)
        {
        case GameState::MainMenu:
            updateMainMenu();
            break;
        case GameState::Playing:
            updatePlaying();
            break;
        case GameState::Paused:
            updatePaused();
            break;
        case GameState::GameOver:
            updateGameOver();
            break;
        }

        // clear the window with black color
        window.clear(sf::Color::Black);

        // Draw based on current state
        switch (currentState)
        {
        case GameState::MainMenu:
            drawMainMenu();
            break;
        case GameState::Playing:
            drawPlaying();
            break;
        case GameState::Paused:
            drawPaused();
            break;
        case GameState::GameOver:
            drawGameOver();
            break;
        }

        // end the current frame
        window.display();
    }
}

void Game::handleInput()
{
    // check all the window's events that were triggered since the last iteration of the loop
    while (const std::optional event = window.pollEvent())
    {
        // "close requested" event: we close the window
        if (event->is<sf::Event::Closed>())
            window.close();
            
        if (event->is<sf::Event::KeyPressed>())
        {
            const auto& keyEvent = event->getIf<sf::Event::KeyPressed>();
            
            // Handle state transitions
            if (keyEvent->code == sf::Keyboard::Key::Space)
            {
                if (currentState == GameState::MainMenu)
                {
                    currentState = GameState::Playing;
                    ui.reset();
                    resetBall();
                }
                else if (currentState == GameState::Playing)
                {
                    currentState = GameState::Paused;
                }
                else if (currentState == GameState::Paused)
                {
                    currentState = GameState::Playing;
                }
                else if (currentState == GameState::GameOver)
                {
                    // Restart game
                    currentState = GameState::Playing;
                    ui.reset();
                    resetBall();
                }
            }
            else if (keyEvent->code == sf::Keyboard::Key::Escape)
            {
                if (currentState == GameState::Playing || currentState == GameState::Paused || currentState == GameState::GameOver)
                {
                    currentState = GameState::MainMenu;
                }
            }
        }
    }

    // Only handle gameplay input when playing
    if (currentState == GameState::Playing)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        {
            player.move(Direction::Up);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        {
            player.move(Direction::Down);
        }
    }
}

void Game::drawBG()
{
    // gray color for dashed line and circle
    sf::Color grayColor(128, 128, 128);

    int line_spacing = Constants::WINDOW_HEIGHT / Constants::CENTER_LINE_COUNT;
    for (int i = 0; i < Constants::CENTER_LINE_COUNT; ++i)
    {
        sf::RectangleShape line;
        line.setSize({Constants::CENTER_LINE_WIDTH, line_spacing / 2.f});
        line.setFillColor(grayColor);
        line.setPosition({(Constants::WINDOW_WIDTH / 2.f) - (Constants::CENTER_LINE_WIDTH / 2.f), 
                         static_cast<float>(i * line_spacing)});
        window.draw(line);
    }
    // hollow center circle
    sf::CircleShape circle;
    circle.setRadius(Constants::CENTER_CIRCLE_RADIUS);
    circle.setFillColor(sf::Color::Black);
    circle.setOutlineThickness(Constants::CENTER_CIRCLE_THICKNESS);
    circle.setOutlineColor(grayColor);
    circle.setPosition({(Constants::WINDOW_WIDTH / 2.f) - Constants::CENTER_CIRCLE_RADIUS, 
                       (Constants::WINDOW_HEIGHT / 2.f) - Constants::CENTER_CIRCLE_RADIUS});
    window.draw(circle);

    // inner filled circle
    sf::CircleShape innerCircle;
    innerCircle.setRadius(Constants::CENTER_DOT_RADIUS);
    innerCircle.setFillColor(sf::Color::White);
    innerCircle.setPosition({(Constants::WINDOW_WIDTH / 2.f) - Constants::CENTER_DOT_RADIUS, 
                            (Constants::WINDOW_HEIGHT / 2.f) - Constants::CENTER_DOT_RADIUS});
    window.draw(innerCircle);
}

void Game::checkCollisions()
{
    // Check collision with player paddle
    if (ball.getBounds().findIntersection(player.getBounds()).has_value())
    {
        ball.reverseX();
    }

    // Check collision with AI paddle
    if (ball.getBounds().findIntersection(ai.getBounds()).has_value())
    {
        ball.reverseX();
    }
}

void Game::updateAI()
{
    // Only react when ball is on AI's side (right half of screen)
    float ballX = ball.getPosition().x;
    if (ballX < Constants::WINDOW_WIDTH / 2.f)
    {
        return; // Ball is on player's side, don't move
    }
    
    // Get ball and AI paddle positions
    float ballY = ball.getPosition().y;
    sf::FloatRect aiBounds = ai.getBounds();
    float aiY = aiBounds.position.y + aiBounds.size.y / 2.f;

    // Move AI paddle towards ball at reduced speed
    if (ballY < aiY - Constants::AI_DEAD_ZONE)
    {
        ai.move(Direction::Up, Constants::AI_SPEED_MULTIPLIER);
    }
    else if (ballY > aiY + Constants::AI_DEAD_ZONE)
    {
        ai.move(Direction::Down, Constants::AI_SPEED_MULTIPLIER);
    }
}

void Game::checkBallOutOfBounds()
{
    float ballX = ball.getPosition().x;
    
    // Check if ball went past player paddle (left side)
    if (ballX < 0)
    {
        ui.updateAIScore();
        resetBall();
    }
    // Check if ball went past AI paddle (right side)
    else if (ballX > Constants::WINDOW_WIDTH)
    {
        ui.updatePlayerScore();
        resetBall();
    }
}

void Game::resetBall()
{
    ball.reset();
}

void Game::updateMainMenu()
{
    // No updates needed for main menu
}

void Game::updatePlaying()
{
    updateAI();
    ball.update();
    checkCollisions();
    checkBallOutOfBounds();
    checkWinCondition();
}

void Game::updatePaused()
{
    // No updates when paused
}

void Game::drawMainMenu()
{
    sf::Text title(font);
    title.setString("PING PONG");
    title.setCharacterSize(64);
    title.setFillColor(sf::Color::White);
    title.setPosition({Constants::WINDOW_WIDTH / 2.f - 150.f, Constants::WINDOW_HEIGHT / 3.f});
    
    sf::Text instruction(font);
    instruction.setString("Press SPACE to Start");
    instruction.setCharacterSize(32);
    instruction.setFillColor(sf::Color::White);
    instruction.setPosition({Constants::WINDOW_WIDTH / 2.f - 170.f, Constants::WINDOW_HEIGHT / 2.f});
    
    window.draw(title);
    window.draw(instruction);
}

void Game::drawPlaying()
{
    drawBG();
    player.draw(window);
    ai.draw(window);
    ball.draw(window);
    ui.draw(window);
}

void Game::drawPaused()
{
    // Draw game elements in background
    drawBG();
    player.draw(window);
    ai.draw(window);
    ball.draw(window);
    ui.draw(window);
    
    // Draw pause overlay
    sf::RectangleShape overlay;
    overlay.setSize({static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)});
    overlay.setFillColor(sf::Color(0, 0, 0, 128)); // Semi-transparent black
    
    sf::Text pausedText(font);
    pausedText.setString("PAUSED");
    pausedText.setCharacterSize(64);
    pausedText.setFillColor(sf::Color::White);
    pausedText.setPosition({Constants::WINDOW_WIDTH / 2.f - 120.f, Constants::WINDOW_HEIGHT / 3.f});
    
    sf::Text instruction(font);
    instruction.setString("SPACE - Resume\nESC - Main Menu");
    instruction.setCharacterSize(24);
    instruction.setFillColor(sf::Color::White);
    instruction.setPosition({Constants::WINDOW_WIDTH / 2.f - 120.f, Constants::WINDOW_HEIGHT / 2.f});
    
    window.draw(overlay);
    window.draw(pausedText);
    window.draw(instruction);
}

void Game::checkWinCondition()
{
    if (ui.getPlayerScore() >= Constants::WIN_SCORE)
    {
        playerWon = true;
        currentState = GameState::GameOver;
    }
    else if (ui.getAIScore() >= Constants::WIN_SCORE)
    {
        playerWon = false;
        currentState = GameState::GameOver;
    }
}

void Game::updateGameOver()
{
    // No updates needed for game over screen
}

void Game::drawGameOver()
{
    // Draw game elements in background
    drawBG();
    player.draw(window);
    ai.draw(window);
    ball.draw(window);
    ui.draw(window);
    
    // Draw game over overlay
    sf::RectangleShape overlay;
    overlay.setSize({static_cast<float>(Constants::WINDOW_WIDTH), static_cast<float>(Constants::WINDOW_HEIGHT)});
    overlay.setFillColor(sf::Color(0, 0, 0, 180)); // Semi-transparent black
    
    // Game Over title
    sf::Text gameOverText(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(64);
    gameOverText.setFillColor(sf::Color::White);
    gameOverText.setPosition({Constants::WINDOW_WIDTH / 2.f - 180.f, Constants::WINDOW_HEIGHT / 3.f - 50.f});
    
    // Winner text
    sf::Text winnerText(font);
    if (playerWon)
    {
        winnerText.setString("YOU WIN!");
        winnerText.setFillColor(sf::Color::Green);
    }
    else
    {
        winnerText.setString("AI WINS!");
        winnerText.setFillColor(sf::Color::Red);
    }
    winnerText.setCharacterSize(48);
    winnerText.setPosition({Constants::WINDOW_WIDTH / 2.f - 120.f, Constants::WINDOW_HEIGHT / 2.f - 30.f});
    
    // Final score
    sf::Text scoreText(font);
    scoreText.setString("Score: " + std::to_string(ui.getPlayerScore()) + " - " + std::to_string(ui.getAIScore()));
    scoreText.setCharacterSize(32);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({Constants::WINDOW_WIDTH / 2.f - 100.f, Constants::WINDOW_HEIGHT / 2.f + 40.f});
    
    // Instructions
    sf::Text instruction(font);
    instruction.setString("SPACE - Play Again\nESC - Main Menu");
    instruction.setCharacterSize(24);
    instruction.setFillColor(sf::Color::White);
    instruction.setPosition({Constants::WINDOW_WIDTH / 2.f - 120.f, Constants::WINDOW_HEIGHT / 2.f + 100.f});
    
    window.draw(overlay);
    window.draw(gameOverText);
    window.draw(winnerText);
    window.draw(scoreText);
    window.draw(instruction);
}