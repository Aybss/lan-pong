#pragma once
#include "Common.h"

class Ball
{
public:
    Ball();

    void reset();
    // dt in seconds.  paddle0Y/1Y = top-left Y of each paddle.
    // Returns: 0 = no score, 1 = player0 scored, 2 = player1 scored
    int  update(float dt, float paddle0Y, float paddle1Y);

    float x()  const { return m_x; }
    float y()  const { return m_y; }
    float vx() const { return m_vx; }
    float vy() const { return m_vy; }

    void setState(float x, float y, float vx, float vy)
    { m_x=x; m_y=y; m_vx=vx; m_vy=vy; }

private:
    float m_x, m_y, m_vx, m_vy;
};
