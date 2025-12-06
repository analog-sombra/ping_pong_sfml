#ifndef __UI_HPP__
#define __UI_HPP__

#include <SFML/Graphics.hpp>
#include "constants.hpp"

class UI
{
public:
    UI();
    void draw(sf::RenderWindow &window);
    void updatePlayerScore();
    void updateAIScore();
    void reset();
    int getPlayerScore() const { return playerScore; }
    int getAIScore() const { return aiScore; }

private:
    int playerScore;
    int aiScore;
    sf::Font font;
    sf::Text playerScoreText;
    sf::Text aiScoreText;
    void updateScoreDisplay();
};

#endif // __UI_HPP__