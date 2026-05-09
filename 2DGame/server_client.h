#pragma once
#include <net.h>
#include <unordered_map>
#include <common.h>

enum class CustomMsgTypes : uint32_t
{
    ServerAccept,
    ServerDeny,
    ServerPing,
    MessageAll,
    ServerMessage,
    Position,
    AssignID,
    PlayerJoined,
    SyncPlayers,
    UpdateBall,
};

struct PlayerData
{
    uint32_t m_UniqueID = 0;

    float Xpos = 0;
    float Ypos = 0;
    float Zpos = 0;
    glm::vec3 vel = {0,0,0};
};

struct BallData
{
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
        //Create player ID and store player.
        uint32_t newID = IDsToAssign++;
        m_players[newID] = PlayerData{ newID };

        //Send server accept packet to player.
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::ServerAccept;
        client->Send(msg);
        
        //Assign player ID with assignID packet.
        msg.header.id = CustomMsgTypes::AssignID;
        msg << newID;
        client->Send(msg);

        //Sends all clients data to this client
        msg.header.id = CustomMsgTypes::SyncPlayers;
        msg << static_cast<uint32_t>(m_players.size());
        for (auto& [id, playerData] : m_players)
        {
            msg << playerData;
        }
        client->Send(msg);

        //Updates other clients with new players data
        msg.header.id = CustomMsgTypes::PlayerJoined;
        msg << m_players[newID];
        MessageAllClients(msg);

        return true;
    }

    virtual void OnClientDisconnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) override
    {
        //Remove client
        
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
            PlayerData recievedData;
            msg >> recievedData;
            
            m_players[recievedData.m_UniqueID] = recievedData;
            net::message<CustomMsgTypes> posMsg;
            posMsg.header.id = CustomMsgTypes::Position;
            posMsg << recievedData;
            MessageAllClients(posMsg, client);
            std::cout << "Updating pos for :" << recievedData.m_UniqueID << "\n";
        }
        break;
        case CustomMsgTypes::UpdateBall:
        {
            BallData balldata;
            msg >> balldata;
            net::message<CustomMsgTypes> ballmsg;
            ballmsg.header.id = CustomMsgTypes::UpdateBall;
            ballmsg << balldata;
            MessageAllClients(ballmsg, client);
        }
        break;
        }

    }
public:

    int  GetPlayerCount()
    {
        return IDsToAssign;
    }
private:
    std::unordered_map<uint32_t, PlayerData> m_players;
    int IDsToAssign = 0;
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
    void SendPlayerPos(float x, float y, float z, glm::vec3 vel)//Change to transform
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::Position;
        pData.Xpos = x;
        pData.Ypos = y;
        pData.Zpos = z;
        pData.vel = vel;
        msg << pData;
        Send(msg);
    }

    void UpdateBall(float x, float y)
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::UpdateBall;
        BallData balldata;
        balldata.Xpos = x;
        balldata.Ypos = y;
        msg << balldata;
        Send(msg);
    }

    std::unordered_map<uint32_t, PlayerData>& GetAllPlayers()
    {
        return m_players;
    }

    void UpdatePlayerData(uint32_t playerID, const PlayerData& data)
    {
        m_players[playerID] = data;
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