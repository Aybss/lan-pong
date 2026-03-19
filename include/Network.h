#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <vector>
#include <optional>
#include <functional>
#include <atomic>
#include <thread>
#include <mutex>
#include <queue>
#include "Common.h"

//  Simple non-blocking UDP socket wrapper 
class UdpSocket
{
public:
    UdpSocket();
    ~UdpSocket();

    bool bind(uint16_t port);
    // Send raw bytes to addr
    bool sendTo(const void* data, int len, const sockaddr_in& addr);
    // Returns bytes received, or -1.  addr is filled with sender.
    int  recvFrom(void* buf, int maxLen, sockaddr_in& addr);

    SOCKET handle() const { return m_sock; }

private:
    SOCKET m_sock = INVALID_SOCKET;
};

//  Inbound packet envelope 
struct Envelope
{
    std::vector<uint8_t> data;
    sockaddr_in          from{};
};

//  Server-side network manager 
class ServerNet
{
public:
    bool  init(uint16_t port);
    void  poll();   // call each frame – pumps recv queue

    // Returns player id assigned, or -1 if not yet two players
    int   playerCount() const { return (int)m_clients.size(); }
    bool  ready()       const { return m_clients.size() == 2; }

    void  broadcastState (const PktState&    pkt);
    void  broadcastScore (const PktScore&    pkt);
    void  broadcastGameOver(const PktGameOver& pkt);

    // Drain one input packet; returns false if queue empty
    bool  pollInput(PktInput& out);

private:
    UdpSocket               m_sock;
    std::vector<sockaddr_in> m_clients;   // index = player id
    std::queue<PktInput>    m_inputQ;
    uint8_t                 m_nextId = 0;
};

//  Client-side network manager 
class ClientNet
{
public:
    bool  init(const std::string& serverIp, uint16_t port);
    void  poll();   // call each frame

    bool  connected()     const { return m_connected; }
    uint8_t playerId()    const { return m_pid; }

    void  sendInput(int8_t dir);

    // Drain latest state (we keep only the newest seq)
    bool  pollState    (PktState&    out);
    bool  pollScore    (PktScore&    out);
    bool  pollGameOver (PktGameOver& out);

private:
    UdpSocket   m_sock;
    sockaddr_in m_server{};
    bool        m_connected = false;
    uint8_t     m_pid       = 0;
    uint32_t    m_seq       = 0;

    std::optional<PktState>    m_latestState;
    std::optional<PktScore>    m_latestScore;
    std::optional<PktGameOver> m_latestGameOver;
};
