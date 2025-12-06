#ifndef __CONSTANTS_HPP__
#define __CONSTANTS_HPP__

namespace Constants
{
    // Window settings
    constexpr unsigned int WINDOW_WIDTH = 800;
    constexpr unsigned int WINDOW_HEIGHT = 600;
    constexpr unsigned int FRAMERATE_LIMIT = 60;
    constexpr char WINDOW_TITLE[] = "Ping Pong SFML";

    // Paddle settings
    constexpr float PADDLE_WIDTH = 25.f;
    constexpr float PADDLE_HEIGHT = 100.f;
    constexpr float PADDLE_SPEED = 6.f;
    constexpr float PADDLE_OFFSET_FROM_EDGE = 10.f;

    // Ball settings
    constexpr float BALL_RADIUS = 10.f;
    constexpr float BALL_SPEED = 5.f;

    // AI settings
    constexpr float AI_DEAD_ZONE = 10.f;
    constexpr float AI_SPEED_MULTIPLIER = 0.5f; // AI moves at 75% of paddle speed

    // Game settings
    constexpr int WIN_SCORE = 3;

    // Background settings
    constexpr int CENTER_LINE_COUNT = 10;
    constexpr float CENTER_LINE_WIDTH = 5.f;
    constexpr float CENTER_CIRCLE_RADIUS = 50.f;
    constexpr float CENTER_CIRCLE_THICKNESS = 5.f;
    constexpr float CENTER_DOT_RADIUS = 25.f;
}

#endif // __CONSTANTS_HPP__
