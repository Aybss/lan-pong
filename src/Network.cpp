#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#pragma comment(lib, "ws2_32.lib")
#include "Network.h"
#include <cstring>
#include <stdexcept>
#include <iostream>

// UdpSocket
static bool g_wsaInit = false;

static void ensureWsa()
{
    if (!g_wsaInit)
    {
        WSADATA wsa{};
        if (WSAStartup(MAKEWORD(2,2), &wsa) != 0)
            throw std::runtime_error("WSAStartup failed");
        g_wsaInit = true;
    }
}

UdpSocket::UdpSocket()
{
    ensureWsa();
    m_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_sock == INVALID_SOCKET)
        throw std::runtime_error("socket() failed");

    // Non-blocking
    u_long mode = 1;
    ioctlsocket(m_sock, FIONBIO, &mode);
}

UdpSocket::~UdpSocket()
{
    if (m_sock != INVALID_SOCKET)
        closesocket(m_sock);
}

bool UdpSocket::bind(uint16_t port)
{
    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    return ::bind(m_sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == 0;
}

bool UdpSocket::sendTo(const void* data, int len, const sockaddr_in& addr)
{
    return sendto(m_sock, static_cast<const char*>(data), len, 0,
                  reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) != SOCKET_ERROR;
}

int UdpSocket::recvFrom(void* buf, int maxLen, sockaddr_in& addr)
{
    int addrLen = sizeof(addr);
    int r = recvfrom(m_sock, static_cast<char*>(buf), maxLen, 0,
                     reinterpret_cast<sockaddr*>(&addr), &addrLen);
    if (r == SOCKET_ERROR)
    {
        int err = WSAGetLastError();
        if (err == WSAEWOULDBLOCK) return 0;
        return -1;
    }
    return r;
}

// ServerNet
bool ServerNet::init(uint16_t port)
{
    if (!m_sock.bind(port))
    {
        std::cerr << "[Server] bind failed on port " << port << "\n";
        return false;
    }
    std::cout << "[Server] Listening on UDP port " << port << "\n";
    return true;
}

void ServerNet::poll()
{
    uint8_t buf[256];
    sockaddr_in from{};
    int r;
    while ((r = m_sock.recvFrom(buf, sizeof(buf), from)) > 0)
    {
        if (r < 1) continue;
        PktType t = static_cast<PktType>(buf[0]);

        if (t == PktType::CONNECT && m_clients.size() < 2)
        {
            // Check duplicate
            bool dup = false;
            for (auto& c : m_clients)
                if (c.sin_addr.s_addr == from.sin_addr.s_addr && c.sin_port == from.sin_port)
                { dup = true; break; }

            if (!dup)
            {
                uint8_t pid = m_nextId++;
                m_clients.push_back(from);
                PktConnectAck ack;
                ack.pid = pid;
                m_sock.sendTo(&ack, sizeof(ack), from);
                std::cout << "[Server] Player " << (int)pid << " connected\n";
            }
        }
        else if (t == PktType::INPUT && r >= (int)sizeof(PktInput))
        {
            PktInput inp;
            std::memcpy(&inp, buf, sizeof(inp));
            m_inputQ.push(inp);
        }
        else if (t == PktType::PING)
        {
            PktType pong = PktType::PONG_PKT;
            m_sock.sendTo(&pong, 1, from);
        }
    }
}

void ServerNet::broadcastState(const PktState& pkt)
{
    for (auto& c : m_clients)
        m_sock.sendTo(&pkt, sizeof(pkt), c);
}

void ServerNet::broadcastScore(const PktScore& pkt)
{
    for (auto& c : m_clients)
        m_sock.sendTo(&pkt, sizeof(pkt), c);
}

void ServerNet::broadcastGameOver(const PktGameOver& pkt)
{
    for (auto& c : m_clients)
        m_sock.sendTo(&pkt, sizeof(pkt), c);
}

bool ServerNet::pollInput(PktInput& out)
{
    if (m_inputQ.empty()) return false;
    out = m_inputQ.front();
    m_inputQ.pop();
    return true;
}
s
// ClientNet
bool ClientNet::init(const std::string& serverIp, uint16_t port)
{
    // Bind to any local port
    if (!m_sock.bind(0))
    {
        std::cerr << "[Client] local bind failed\n";
        return false;
    }

    m_server.sin_family = AF_INET;
    m_server.sin_port   = htons(port);
    inet_pton(AF_INET, serverIp.c_str(), &m_server.sin_addr);

    // Send CONNECT
    PktConnect conn;
    m_sock.sendTo(&conn, sizeof(conn), m_server);
    std::cout << "[Client] CONNECT sent to " << serverIp << ":" << port << "\n";
    return true;
}

void ClientNet::poll()
{
    uint8_t buf[256];
    sockaddr_in from{};
    int r;
    while ((r = m_sock.recvFrom(buf, sizeof(buf), from)) > 0)
    {
        if (r < 1) continue;
        PktType t = static_cast<PktType>(buf[0]);

        if (t == PktType::CONNECT_ACK && r >= (int)sizeof(PktConnectAck))
        {
            PktConnectAck ack;
            std::memcpy(&ack, buf, sizeof(ack));
            m_pid       = ack.pid;
            m_connected = true;
            std::cout << "[Client] Connected as player " << (int)m_pid << "\n";
        }
        else if (t == PktType::STATE && r >= (int)sizeof(PktState))
        {
            PktState s;
            std::memcpy(&s, buf, sizeof(s));
            if (!m_latestState || s.seq >= m_latestState->seq)
                m_latestState = s;
        }
        else if (t == PktType::SCORE && r >= (int)sizeof(PktScore))
        {
            PktScore s;
            std::memcpy(&s, buf, sizeof(s));
            m_latestScore = s;
        }
        else if (t == PktType::GAME_OVER && r >= (int)sizeof(PktGameOver))
        {
            PktGameOver g;
            std::memcpy(&g, buf, sizeof(g));
            m_latestGameOver = g;
        }
    }

    // Retry CONNECT if not yet confirmed
    if (!m_connected)
    {
        PktConnect conn;
        m_sock.sendTo(&conn, sizeof(conn), m_server);
    }
}

void ClientNet::sendInput(int8_t dir)
{
    if (!m_connected) return;
    PktInput inp;
    inp.pid = m_pid;
    inp.dir = dir;
    inp.seq = m_seq++;
    m_sock.sendTo(&inp, sizeof(inp), m_server);
}

bool ClientNet::pollState(PktState& out)
{
    if (!m_latestState) return false;
    out = *m_latestState;
    m_latestState.reset();
    return true;
}

bool ClientNet::pollScore(PktScore& out)
{
    if (!m_latestScore) return false;
    out = *m_latestScore;
    m_latestScore.reset();
    return true;
}

bool ClientNet::pollGameOver(PktGameOver& out)
{
    if (!m_latestGameOver) return false;
    out = *m_latestGameOver;
    m_latestGameOver.reset();
    return true;
}
