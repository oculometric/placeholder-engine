#pragma once
#include <iostream>
#include <net.h>
#include <unordered_map>

enum class CustomMsgTypes : uint32_t
{
    ServerAccept,
    ServerDeny,
    ServerPing,
    MessageAll,
    ServerMessage,
    Position,
    AssignID,
};

struct PlayerData
{
    uint32_t ID;

    float Xpos = 0;
    float Ypos = 0;
};

class CustomServer : public net::server_interface<CustomMsgTypes>
{
public:
    CustomServer(uint16_t nPort) : net::server_interface<CustomMsgTypes>(nPort) {}

    std::unordered_map<uint32_t, PlayerData> m_players;
    std::vector<uint32_t> m_garbageIDs;

protected:
    virtual bool OnClientConnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) override
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::ServerAccept;
        client->Send(msg);
        return true;
        //Change to register with server.
    }

    virtual void OnClientDisconnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) override
    {
        std::cout << "Removing client [" << client->GetID() << "]\n";
    }

    virtual void OnMessage(std::shared_ptr<net::connection<CustomMsgTypes>> client, net::message<CustomMsgTypes>& msg) override
    {
        switch (msg.header.id)
        {
        case CustomMsgTypes::ServerPing:
        {
            client->Send(msg);
        }
        break;

        case CustomMsgTypes::MessageAll:
        {
            net::message<CustomMsgTypes> msgBroadcast;
            msgBroadcast.header.id = CustomMsgTypes::ServerMessage;
            msgBroadcast << client->GetID();
            MessageAllClients(msgBroadcast, client);
        }
        break;

        case CustomMsgTypes::Position:
        {
            MessageAllClients(msg, client);
            std::cout << "Updating pos\n";
        }
        break;
        }

    }
};

class CustomClient : public net::client_interface<CustomMsgTypes>
{
public:

    PlayerData pData;

    void PingServer()
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::ServerPing;
        std::chrono::system_clock::time_point timeNow = std::chrono::system_clock::now();
        msg << timeNow;
        Send(msg);
    }

    void MessageAll()
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::MessageAll;
        Send(msg);
    }

    void SendPlayerPos(float x, float y)//Change to transform
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::Position;
        pData.Xpos = x;
        pData.Ypos = y;
        msg << pData;
        Send(msg);
    }
        

};


class ClientServerTest
{

public:

    std::unique_ptr<CustomServer> server;
    CustomClient client;
    bool bHost = false;

    void DisconnectAndStopServer()
    {
        client.Disconnect();
        if (bHost && server)
        {
            server->Stop();
            server.reset();
        }
    }

    void Start()
    {
        constexpr uint16_t port = 60000;

        std::cout << "host or join? : ";
        char c; std::cin >> c;

        bHost = (c == 'H' || c == 'h');

        if (bHost)
        {
            //starts server and prints error if cannot start
            server = std::make_unique<CustomServer>(port);
            if (!server->Start())
            {
                std::cerr << "Failed to start server\n";
            }

            //Instantly connect this client to their server they started
            if (!client.Connect("127.0.0.1", port))
            {
                std::cerr << "Failed to connect local client to host\n";
                server->Stop();
            }

            std::cout << "Hosting on port " << port << "\n";
        }
        else
        {
            //if not starting server join a server by entering ip
            std::string hostIp;
            std::cout << "Enter host IP: ";
            std::cin >> hostIp;

            if (!client.Connect(hostIp, port))
            {
                std::cerr << "Failed to connect to host\n";
            }

            std::cout << "Connected to " << hostIp << ":" << port << "\n";
        }
    }

    void Update()
    {

        bool key[3] = { false, false, false };
        bool old_key[3] = { false, false, false };
        bool bQuit = false;

        if (!bQuit)
        {
            if (GetForegroundWindow() == GetConsoleWindow())
            {
                key[0] = GetAsyncKeyState('1') & 0x8000;
                key[1] = GetAsyncKeyState('2') & 0x8000;
                key[2] = GetAsyncKeyState('3') & 0x8000;
            }

            if (key[0] && !old_key[0]) client.PingServer();
            if (key[1] && !old_key[1]) client.MessageAll();
            if (key[2] && !old_key[2]) bQuit = true;

            for (int i = 0; i < 3; ++i) old_key[i] = key[i];

            //Checks if the player is the host and server is running
            if (bHost && server)
            {
                server->Update(-1, false);
            }

            //Package enums going to change to packet class and IDs for better expansion
            if (client.IsConnected())
            {
                if (!client.Incoming().empty())
                {
                    auto ownedMsg = client.Incoming().pop_front();
                    auto& msg = ownedMsg.msg;

                    switch (msg.header.id)
                    {
                    case CustomMsgTypes::ServerAccept:
                        std::cout << "Server accepted connection\n";
                        break;

                    case CustomMsgTypes::ServerPing:
                    {
                        std::chrono::system_clock::time_point timeNow = std::chrono::system_clock::now();
                        std::chrono::system_clock::time_point timeThen;
                        msg >> timeThen;
                        std::cout << "Ping: " << std::chrono::duration<double>(timeNow - timeThen).count() << "\n";
                    }
                    break;

                    case CustomMsgTypes::ServerMessage:
                    {
                        uint32_t clientID;
                        msg >> clientID;
                        std::cout << "Hello from [" << clientID << "]\n";
                    }
                    break;
                    case CustomMsgTypes::Position:
                    {
                        PlayerData temppdata;
                        
                        msg >> temppdata;
                    
                        client.pData = temppdata;
                    }
                    break;
                    }
                }
            }
            else
            {
                std::cout << "Disconnected from server\n";
                bQuit = true;
            }

            //This reduces cpu load as server is constantly listening. Can be changed for better application, but works for now.
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        //if Bquit is true then run this
        if (bQuit)
        {
            DisconnectAndStopServer();
        }

    }
};