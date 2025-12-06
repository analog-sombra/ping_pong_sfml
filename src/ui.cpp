#include "ui.hpp"
#include <string>

UI::UI() : playerScore(0), aiScore(0),
           playerScoreText(font), aiScoreText(font)
{
    // Try to load font - use default if not available
    if (!font.openFromFile("arial.ttf"))
    {
        // Try system font path on Windows
        if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        {
            // Font loading failed, will use default rendering
        }
    }

    // Setup player score text
    playerScoreText.setCharacterSize(48);
    playerScoreText.setFillColor(sf::Color::White);
    playerScoreText.setPosition({Constants::WINDOW_WIDTH / 4.f - 24.f, 20.f});

    // Setup AI score text
    aiScoreText.setCharacterSize(48);
    aiScoreText.setFillColor(sf::Color::White);
    aiScoreText.setPosition({3.f * Constants::WINDOW_WIDTH / 4.f - 24.f, 20.f});

    updateScoreDisplay();
}

void UI::draw(sf::RenderWindow &window)
{
    window.draw(playerScoreText);
    window.draw(aiScoreText);
}

void UI::updatePlayerScore()
{
    playerScore++;
    updateScoreDisplay();
}

void UI::updateAIScore()
{
    aiScore++;
    updateScoreDisplay();
}

void UI::reset()
{
    playerScore = 0;
    aiScore = 0;
    updateScoreDisplay();
}

void UI::updateScoreDisplay()
{
    playerScoreText.setString(std::to_string(playerScore));
    aiScoreText.setString(std::to_string(aiScore));
}