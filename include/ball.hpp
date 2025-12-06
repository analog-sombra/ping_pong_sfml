#ifndef __BALL_HPP__
#define __BALL_HPP__

#include <SFML/Graphics.hpp>
#include "constants.hpp"

class Ball
{
public:
    Ball();

    void draw(sf::RenderWindow &window);
    void update();
    void reverseX();
    void reset();
    sf::FloatRect getBounds();
    sf::Vector2f getPosition();

private:
    sf::CircleShape shape;
    float speed;
    sf::Vector2f velocity;
};

#endif // __BALL_HPP__