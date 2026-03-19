#include "Renderer.h"

Renderer::Renderer()
{
    m_paddleShape.setSize({ PADDLE_W, PADDLE_H });
    m_paddleShape.setFillColor(sf::Color::White);

    m_ballShape.setRadius(BALL_RADIUS);
    // SFML 3: setOrigin takes sf::Vector2f
    m_ballShape.setOrigin({ BALL_RADIUS, BALL_RADIUS });
    m_ballShape.setFillColor(sf::Color::White);

    // Try common Windows font paths
    const char* fonts[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/cour.ttf"
    };
    for (auto& f : fonts)
        if (m_font.openFromFile(f)) { m_fontLoaded = true; break; }
}

void Renderer::drawBackground(sf::RenderWindow& w)
{
    w.clear(sf::Color(20, 20, 20));
    for (int y = 0; y < WIN_H; y += 30)
    {
        sf::RectangleShape dash({ 4.f, 18.f });
        dash.setPosition({ WIN_W / 2.f - 2.f, static_cast<float>(y) });
        dash.setFillColor(sf::Color(80, 80, 80));
        w.draw(dash);
    }
}

void Renderer::drawPaddle(sf::RenderWindow& w, float x, float y)
{
    m_paddleShape.setPosition({ x, y });
    w.draw(m_paddleShape);
}

void Renderer::drawBall(sf::RenderWindow& w, float x, float y)
{
    m_ballShape.setPosition({ x, y });
    w.draw(m_ballShape);
}

void Renderer::drawScore(sf::RenderWindow& w, int s0, int s1)
{
    if (!m_fontLoaded) return;

    // SFML 3: sf::Text(font, string, characterSize)
    sf::Text t0(m_font, std::to_string(s0), 48);
    t0.setFillColor(sf::Color(200, 200, 200));
    t0.setPosition({ WIN_W / 2.f - 70.f, 10.f });
    w.draw(t0);

    sf::Text t1(m_font, std::to_string(s1), 48);
    t1.setFillColor(sf::Color(200, 200, 200));
    t1.setPosition({ WIN_W / 2.f + 30.f, 10.f });
    w.draw(t1);
}

void Renderer::drawWaiting(sf::RenderWindow& w, const std::string& msg)
{
    if (!m_fontLoaded) return;
    sf::Text t(m_font, msg, 28);
    t.setFillColor(sf::Color::White);
    auto bounds = t.getLocalBounds();
    t.setOrigin({ bounds.size.x / 2.f, bounds.size.y / 2.f });
    t.setPosition({ WIN_W / 2.f, WIN_H / 2.f });
    w.draw(t);
}

void Renderer::drawGameOver(sf::RenderWindow& w, int winner, int s0, int s1)
{
    if (!m_fontLoaded) return;
    std::string msg = "Player " + std::to_string(winner + 1) + " wins!   "
                    + std::to_string(s0) + " - " + std::to_string(s1)
                    + "   (ESC to quit)";
    sf::Text t(m_font, msg, 30);
    t.setFillColor(sf::Color::Yellow);
    auto bounds = t.getLocalBounds();
    t.setOrigin({ bounds.size.x / 2.f, bounds.size.y / 2.f });
    t.setPosition({ WIN_W / 2.f, WIN_H / 2.f });
    w.draw(t);
}
