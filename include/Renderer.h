#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Common.h"

class Renderer
{
public:
    Renderer();

    void drawBackground (sf::RenderWindow& w);
    void drawPaddle     (sf::RenderWindow& w, float x, float y);
    void drawBall       (sf::RenderWindow& w, float x, float y);
    void drawScore      (sf::RenderWindow& w, int s0, int s1);
    void drawWaiting    (sf::RenderWindow& w, const std::string& msg);
    void drawGameOver   (sf::RenderWindow& w, int winner, int s0, int s1);

private:
    sf::RectangleShape  m_paddleShape;
    sf::CircleShape     m_ballShape;
    sf::Font            m_font;
    bool                m_fontLoaded = false;
};
