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
    uint32_t m_UniqueID = 0;

    float Xpos = 0;
    float Ypos = 0;
};

class CustomServer : public net::server_interface<CustomMsgTypes>
{

public:
    CustomServer(uint16_t nPort) : net::server_interface<CustomMsgTypes>(nPort) {}


protected:
    virtual bool OnClientConnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) override
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::ServerAccept;
        client->Send(msg);
        msg.header.id = CustomMsgTypes::AssignID;
        msg << IDsToAssign;
        IDsToAssign++;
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

    int IDsToAssign = 1;
};

class CustomClient : public net::client_interface<CustomMsgTypes>
{
public:

    PlayerData pData;


    /*
    * @brief Client function to ping the server.
    */
    void PingServer()
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::ServerPing;
        std::chrono::system_clock::time_point timeNow = std::chrono::system_clock::now();
        msg << timeNow;
        Send(msg);
    }
    /*
    * @brief Client function to message all other clients.
    */
    void MessageAll()
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::MessageAll;
        Send(msg);
    }


    /*
    * @brief placeholder function to test networking. Sends players postion to the server.
    */
    void SendPlayerPos(float x, float y)//Change to transform
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::Position;
        pData.Xpos = x;
        pData.Ypos = y;
        msg << pData;
        Send(msg);
    }


    bool ClientUpdate()
    {
        SendPlayerPos(pData.Xpos, pData.Ypos);
    }

private:
    std::unordered_map<uint32_t, PlayerData> m_players;
    uint32_t m_playerID = 0;

};


class ClientServer
{
public:
    std::unique_ptr<CustomServer> server;
    CustomClient client;
    bool bHost = false;

    /*
    * @brief Disconnects client from the server. If the client is the host the server closes as well.
    */
    void DisconnectAndStopServer();

    /*
    * @brief Starts up the networking for the project and will intsruct the player to enter host or join. Host will
    * start up a server and join will ask for an ip to connect to a server.
    * 
    * @param The port the server will be hosted on, as well as the port clients will try and connect to.
    */
    void Start(uint16_t port);

    /*
    * @brief Runs the update for the server, without this the server will close instantly.
    * Handles packets recieved and sends packets to other clients
    */
    void Update();
};