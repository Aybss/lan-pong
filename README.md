# NetworkPong

Multiplayer Pong over UDP (LAN), built with C++17, SFML 2.6 and Winsock2.  
Build system: CMake 3.20 + vcpkg.  Compatible with Visual Studio 2022.

---

## Prerequisites

| Tool | Install |
|---|---|
| Visual Studio 2022 | Already installed (make sure "Desktop development with C++" workload is checked) |
| CMake 3.20+ | `winget install Kitware.CMake` or https://cmake.org |
| vcpkg | See below |

---

## 1 – Install vcpkg (one time)

```powershell
git clone https://github.com/microsoft/vcpkg C:\vcpkg
cd C:\vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install
```

## 2 – Install SFML

```powershell
C:\vcpkg\vcpkg install sfml:x64-windows
```

---

## 3 – Configure & Build

```powershell
cd <project root>
cmake --preset windows-x64-release
cmake --build build --preset release
```

The exe lands in `build/Release/NetworkPong.exe`.  
SFML DLLs are copied automatically next to the exe.

---

## 4 – Running the game

### Machine A (Server)
```
NetworkPong.exe server
```

### Machine B (Client)
Edit `server.cfg` and set `SERVER_IP` to Machine A's LAN IP, then:
```
NetworkPong.exe client
```
Or pass the IP directly:
```
NetworkPong.exe client 192.168.1.42
```

Both machines must be on the same LAN. UDP port 54000 must not be blocked by firewall.

---

## Controls

| Player | Up | Down |
|---|---|---|
| Player 1 (left) | W | S |
| Player 2 (right) | ↑ | ↓ |

First to **5 points** wins. Press **ESC** to exit.

---

## Network Architecture

- **UDP only** (Winsock2, non-blocking).
- **Client-Server**: the server owns all game logic (ball, collision, scoring). Clients send input; server broadcasts authoritative state ~60 Hz.
- **Dead-reckoning**: clients simulate locally between server updates so motion stays smooth even with small packet loss.
- Packet types: CONNECT / CONNECT_ACK / INPUT / STATE / SCORE / GAME_OVER / ACK / PING / PONG.

---

## Project Structure

```
NetworkPong/
├ CMakeLists.txt
├ CMakePresets.json
├ server.cfg
├ README.md
├ include/
│   ├ Common.h       # constants, packet structs
│   ├ Network.h      # UdpSocket, ServerNet, ClientNet
│   ├ Ball.h
│   ├ Paddle.h
│   ├ Game.h
│   └ Renderer.h
└ src/
    ├ main.cpp
    ├ Game.cpp
    ├ Ball.cpp
    ├ Paddle.cpp
    ├ Network.cpp
    └ Renderer.cpp
```
