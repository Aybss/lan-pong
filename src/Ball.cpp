#include "Ball.h"
#include <cstdlib>
#include <cmath>

Ball::Ball()
{
    reset();
}

void Ball::reset()
{
    m_x  = WIN_W / 2.f;
    m_y  = WIN_H / 2.f;
    // Random horizontal direction
    m_vx = (rand() % 2 == 0 ? 1.f : -1.f) * BALL_SPEED;
    m_vy = ((rand() % 100) / 100.f - 0.5f) * BALL_SPEED;
}

int Ball::update(float dt, float paddle0Y, float paddle1Y)
{
    m_x += m_vx * dt;
    m_y += m_vy * dt;

    //  Top / bottom wall bounce 
    if (m_y - BALL_RADIUS < 0.f)
    {
        m_y  = BALL_RADIUS;
        m_vy = std::abs(m_vy);
    }
    else if (m_y + BALL_RADIUS > WIN_H)
    {
        m_y  = WIN_H - BALL_RADIUS;
        m_vy = -std::abs(m_vy);
    }

    //  Left paddle (player 0) 
    constexpr float P0_X = 20.f;
    if (m_vx < 0.f &&
        m_x - BALL_RADIUS < P0_X + PADDLE_W &&
        m_y > paddle0Y && m_y < paddle0Y + PADDLE_H)
    {
        m_vx = std::abs(m_vx);
        // Add spin based on hit position relative to paddle centre
        float rel = (m_y - (paddle0Y + PADDLE_H / 2.f)) / (PADDLE_H / 2.f);
        m_vy = rel * BALL_SPEED * 1.2f;
    }

    //  Right paddle (player 1) 
    constexpr float P1_X = WIN_W - 20.f - PADDLE_W;
    if (m_vx > 0.f &&
        m_x + BALL_RADIUS > P1_X &&
        m_y > paddle1Y && m_y < paddle1Y + PADDLE_H)
    {
        m_vx = -std::abs(m_vx);
        float rel = (m_y - (paddle1Y + PADDLE_H / 2.f)) / (PADDLE_H / 2.f);
        m_vy = rel * BALL_SPEED * 1.2f;
    }

    //  Scoring 
    if (m_x + BALL_RADIUS < 0.f)  { reset(); return 2; }  // player1 scores
    if (m_x - BALL_RADIUS > WIN_W) { reset(); return 1; }  // player0 scores

    return 0;
}
