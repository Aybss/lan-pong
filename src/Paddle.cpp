#include "Paddle.h"
#include <algorithm>

Paddle::Paddle(float x)
    : m_x(x), m_y(WIN_H / 2.f - PADDLE_H / 2.f)
{}

void Paddle::update(float dt, int8_t dir)
{
    m_y += dir * PADDLE_SPEED * dt;
    m_y  = std::max(0.f, std::min(m_y, WIN_H - PADDLE_H));
}
