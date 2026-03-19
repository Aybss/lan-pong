#pragma once
#include <cstdint>
#include <string>

// Window / gameplay constants
constexpr int   WIN_W        = 800;
constexpr int   WIN_H        = 600;
constexpr float PADDLE_W     = 15.f;
constexpr float PADDLE_H     = 90.f;
constexpr float BALL_RADIUS  = 8.f;
constexpr float PADDLE_SPEED = 350.f;
constexpr float BALL_SPEED   = 300.f;
constexpr int   WIN_SCORE    = 5;      // first to this many wins
constexpr int   NET_PORT     = 54000;

// Packet types
enum class PktType : uint8_t
{
    CONNECT     = 0,  // client - server: "I'm here"
    CONNECT_ACK = 1,  // server - client: assigns player id
    STATE       = 2,  // server - both  : authoritative game state
    INPUT       = 3,  // client - server: paddle direction
    SCORE       = 4,  // server - both  : current score
    GAME_OVER   = 5,  // server - both  : game ended, include winner
    ACK         = 6,  // generic ack
    PING        = 7,
    PONG_PKT    = 8,
};

//  Player input (sent every frame from client) 
#pragma pack(push, 1)
struct PktInput
{
    PktType type  = PktType::INPUT;
    uint8_t pid   = 0;    // player id (0 or 1)
    int8_t  dir   = 0;    // -1 up, 0 still, +1 down
    uint32_t seq  = 0;    // sequence number for ordering
};

//  Full authoritative state (server - clients, ~60 Hz) 
struct PktState
{
    PktType type    = PktType::STATE;
    uint32_t seq    = 0;
    float ballX     = 0.f;
    float ballY     = 0.f;
    float ballVX    = 0.f;
    float ballVY    = 0.f;
    float paddle0Y  = 0.f;  // left paddle
    float paddle1Y  = 0.f;  // right paddle
};

//  Score update 
struct PktScore
{
    PktType type   = PktType::SCORE;
    uint8_t score0 = 0;
    uint8_t score1 = 0;
};

//  Game over 
struct PktGameOver
{
    PktType type   = PktType::GAME_OVER;
    uint8_t winner = 0;   // 0 or 1
    uint8_t score0 = 0;
    uint8_t score1 = 0;
};

//  Connect / ack 
struct PktConnect
{
    PktType type = PktType::CONNECT;
};

struct PktConnectAck
{
    PktType type = PktType::CONNECT_ACK;
    uint8_t pid  = 0;    // assigned player id
};

struct PktAck
{
    PktType type = PktType::ACK;
    uint32_t seq = 0;
};
#pragma pack(pop)
