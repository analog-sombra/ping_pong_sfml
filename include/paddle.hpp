#ifndef __PADDLE_HPP__
#define __PADDLE_HPP__

#include <SFML/Graphics.hpp>
#include "constants.hpp"

enum Direction
{
    Up,
    Down
};

class Paddle
{
public:
    Paddle(sf::Vector2f pos);
    void draw(sf::RenderWindow &window);
    void move(Direction dir, float speedMultiplier = 1.0f);
    sf::FloatRect getBounds();

private:
    sf::RectangleShape paddleShape;
    sf::Vector2f position;
    float speed;
};

#endif // __PADDLE_HPP__