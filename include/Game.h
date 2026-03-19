#pragma once
#include <string>
#include "Common.h"
#include "Ball.h"
#include "Paddle.h"
#include "Network.h"

namespace sf { class RenderWindow; }

enum class Role { SERVER, CLIENT };

class Game
{
public:
    Game(Role role, const std::string& serverIp, uint16_t port);
    ~Game() = default;

    void run();

private:
    void serverUpdate(float dt);
    void serverBroadcastState();
    void broadcastScore();

    void clientUpdate(float dt);

    Role        m_role;
    Ball        m_ball;
    Paddle      m_p0;
    Paddle      m_p1;
    uint8_t     m_score[2]  = {0, 0};
    bool        m_gameOver  = false;
    uint8_t     m_winner    = 0;

    ServerNet   m_serverNet;
    ClientNet   m_clientNet;

    int8_t      m_inputDir[2] = {0, 0};
};
