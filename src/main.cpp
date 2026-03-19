#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "Game.h"
#include "Common.h"

//  Parse server.cfg 
static void loadConfig(std::string& ip, uint16_t& port)
{
    ip   = "127.0.0.1";
    port = NET_PORT;

    std::ifstream f("server.cfg");
    if (!f.is_open()) return;

    std::string line;
    while (std::getline(f, line))
    {
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);

        if (key == "SERVER_IP")   ip   = val;
        else if (key == "PORT")   port = static_cast<uint16_t>(std::stoi(val));
    }
}

//  Usage 
// NetworkPong.exe server - start as server
// NetworkPong.exe client - connect using server.cfg
// NetworkPong.exe client - override IP

int main(int argc, char* argv[])
{
    std::string ip;
    uint16_t    port;
    loadConfig(ip, port);

    Role role = Role::CLIENT;

    if (argc >= 2)
    {
        std::string mode = argv[1];
        if (mode == "server")
        {
            role = Role::SERVER;
        }
        else if (mode == "client")
        {
            role = Role::CLIENT;
            if (argc >= 3) ip = argv[2];
        }
        else
        {
            std::cerr << "Usage: NetworkPong.exe [server|client] [server_ip]\n";
            return 1;
        }
    }
    else
    {
        // Interactive selection
        std::cout << "Run as [s]erver or [c]lient? ";
        char choice;
        std::cin >> choice;
        if (choice == 's' || choice == 'S')
        {
            role = Role::SERVER;
        }
        else
        {
            role = Role::CLIENT;
            std::cout << "Server IP [" << ip << "]: ";
            std::string input;
            std::cin.ignore();
            std::getline(std::cin, input);
            if (!input.empty()) ip = input;
        }
    }

    std::cout << (role == Role::SERVER ? "[MODE] Server\n"
                                       : "[MODE] Client → " + ip + "\n");

    try
    {
        Game game(role, ip, port);
        game.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
