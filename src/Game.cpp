#include "Game.h"
#include "Renderer.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>

static constexpr float PADDLE0_X             = 20.f;
static constexpr float PADDLE1_X             = WIN_W - 20.f - PADDLE_W;
static constexpr float STATE_BROADCAST_RATE  = 1.f / 60.f;

Game::Game(Role role, const std::string& serverIp, uint16_t port)
    : m_role(role), m_ball(), m_p0(PADDLE0_X), m_p1(PADDLE1_X)
{
    if (role == Role::SERVER)
        m_serverNet.init(port);
    else
        m_clientNet.init(serverIp, port);
}

void Game::run()
{
    // SFML 3: VideoMode takes sf::Vector2u
    sf::RenderWindow window(
        sf::VideoMode({ static_cast<unsigned>(WIN_W), static_cast<unsigned>(WIN_H) }),
        m_role == Role::SERVER ? "Pong - Server" : "Pong - Client"
    );
    window.setFramerateLimit(120);

    Renderer renderer;
    sf::Clock clock;
    float broadcastTimer = 0.f;

    while (window.isOpen())
    {
        // SFML 3 event API: pollEvent() returns std::optional<sf::Event>
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto* kp = event->getIf<sf::Event::KeyPressed>())
                if (kp->code == sf::Keyboard::Key::Escape)
                    window.close();
        }

        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 0.05f);

        if (m_role == Role::SERVER)
        {
            m_serverNet.poll();
            if (!m_serverNet.ready())
            {
                renderer.drawBackground(window);
                renderer.drawWaiting(window,
                    "Waiting for players (" + std::to_string(m_serverNet.playerCount()) + "/2)");
                window.display();
                continue;
            }
            if (!m_gameOver)
            {
                serverUpdate(dt);
                broadcastTimer += dt;
                if (broadcastTimer >= STATE_BROADCAST_RATE)
                {
                    serverBroadcastState();
                    broadcastTimer = 0.f;
                }
            }
        }
        else
        {
            m_clientNet.poll();
            if (!m_clientNet.connected())
            {
                renderer.drawBackground(window);
                renderer.drawWaiting(window, "Connecting to server...");
                window.display();
                continue;
            }
            clientUpdate(dt);
        }

        renderer.drawBackground(window);
        renderer.drawPaddle(window, m_p0.x(), m_p0.y());
        renderer.drawPaddle(window, m_p1.x(), m_p1.y());
        renderer.drawBall(window, m_ball.x(), m_ball.y());
        renderer.drawScore(window, m_score[0], m_score[1]);
        if (m_gameOver)
            renderer.drawGameOver(window, m_winner, m_score[0], m_score[1]);
        window.display();
    }
}

//  Server 
void Game::serverUpdate(float dt)
{
    PktInput inp;
    while (m_serverNet.pollInput(inp))
        if (inp.pid < 2) m_inputDir[inp.pid] = inp.dir;

    m_p0.update(dt, m_inputDir[0]);
    m_p1.update(dt, m_inputDir[1]);

    int scorer = m_ball.update(dt, m_p0.y(), m_p1.y());
    if (scorer == 1) { m_score[0]++; broadcastScore(); }
    if (scorer == 2) { m_score[1]++; broadcastScore(); }

    if (m_score[0] >= WIN_SCORE || m_score[1] >= WIN_SCORE)
    {
        m_gameOver = true;
        m_winner   = (m_score[0] >= WIN_SCORE) ? 0 : 1;
        PktGameOver go;
        go.winner = m_winner; go.score0 = m_score[0]; go.score1 = m_score[1];
        m_serverNet.broadcastGameOver(go);
    }
}

void Game::serverBroadcastState()
{
    static uint32_t seq = 0;
    PktState s;
    s.seq = seq++; s.ballX = m_ball.x(); s.ballY = m_ball.y();
    s.ballVX = m_ball.vx(); s.ballVY = m_ball.vy();
    s.paddle0Y = m_p0.y(); s.paddle1Y = m_p1.y();
    m_serverNet.broadcastState(s);
}

void Game::broadcastScore()
{
    PktScore ps; ps.score0 = m_score[0]; ps.score1 = m_score[1];
    m_serverNet.broadcastScore(ps);
}

//  Client 
void Game::clientUpdate(float dt)
{
    int8_t dir = 0;
    // SFML 3: sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X)
    if (m_clientNet.playerId() == 0)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) dir = -1;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) dir =  1;
    }
    else
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))   dir = -1;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) dir =  1;
    }
    m_clientNet.sendInput(dir);

    PktState s;
    if (m_clientNet.pollState(s))
    {
        m_ball.setState(s.ballX, s.ballY, s.ballVX, s.ballVY);
        m_p0.setY(s.paddle0Y); m_p1.setY(s.paddle1Y);
    }
    else
    {
        m_ball.update(dt, m_p0.y(), m_p1.y());
        m_p0.update(dt, (m_clientNet.playerId() == 0) ? dir : (int8_t)0);
        m_p1.update(dt, (m_clientNet.playerId() == 1) ? dir : (int8_t)0);
    }

    PktScore sc;
    if (m_clientNet.pollScore(sc)) { m_score[0] = sc.score0; m_score[1] = sc.score1; }

    PktGameOver go;
    if (m_clientNet.pollGameOver(go))
    {
        m_gameOver = true; m_winner = go.winner;
        m_score[0] = go.score0; m_score[1] = go.score1;
    }
}
