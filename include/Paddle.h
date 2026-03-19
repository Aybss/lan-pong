#pragma once
#include "Common.h"

class Paddle
{
public:
    explicit Paddle(float x);

    void update(float dt, int8_t dir);  // dir: -1,0,+1
    void setY(float y)       { m_y = y; }

    float x() const { return m_x; }
    float y() const { return m_y; }

private:
    float m_x, m_y;
};
