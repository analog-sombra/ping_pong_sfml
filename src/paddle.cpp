#include "paddle.hpp"
Paddle::Paddle(sf::Vector2f pos) : position(pos), speed(Constants::PADDLE_SPEED)
{
    paddleShape.setSize({Constants::PADDLE_WIDTH, Constants::PADDLE_HEIGHT});
    paddleShape.setFillColor(sf::Color::White);
    paddleShape.setPosition(position);
}

void Paddle::draw(sf::RenderWindow &window)
{
    window.draw(paddleShape);
}

void Paddle::move(Direction dir, float speedMultiplier)
{
    float moveSpeed = speed * speedMultiplier;
    
    if (dir == Direction::Up)
    {
        if (position.y - moveSpeed < 0)
            position.y = 0;
        else
            position.y -= moveSpeed;
    }
    else if (dir == Direction::Down)
    {
        if (position.y + moveSpeed + paddleShape.getSize().y > Constants::WINDOW_HEIGHT)
            position.y = Constants::WINDOW_HEIGHT - paddleShape.getSize().y;
        else
            position.y += moveSpeed;
    }
    paddleShape.setPosition(position);
}

sf::FloatRect Paddle::getBounds()
{
    return paddleShape.getGlobalBounds();
}
