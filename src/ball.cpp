#include "ball.hpp"
Ball::Ball()
    : speed(Constants::BALL_SPEED), velocity({-speed, speed})
{
    shape.setRadius(Constants::BALL_RADIUS);
    shape.setFillColor(sf::Color::White);
    shape.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f});
}

void Ball::draw(sf::RenderWindow &window)
{
    window.draw(shape);
}

void Ball::update()
{
    // Bounce off top and bottom walls
    if (shape.getPosition().y <= 0 || 
        shape.getPosition().y + shape.getRadius() * 2 >= Constants::WINDOW_HEIGHT)
    {
        velocity.y = -velocity.y;
    }

    shape.move(velocity);
}

void Ball::reverseX()
{
    velocity.x = -velocity.x;
}

void Ball::reset()
{
    shape.setPosition({Constants::WINDOW_WIDTH / 2.f, Constants::WINDOW_HEIGHT / 2.f});
    velocity = {-speed, speed};
}

sf::FloatRect Ball::getBounds()
{
    return shape.getGlobalBounds();
}

sf::Vector2f Ball::getPosition()
{
    return shape.getPosition();
}