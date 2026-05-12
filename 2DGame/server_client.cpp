#include "server_client.h"
#include <physics_components.h>
#include <input.h>
#include <component.h>
#include "game2D.h"

//Server and client
void ClientServer::Start(uint16_t port)
{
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
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
        std::cin >> hostIp;

        if (!client.Connect(hostIp, port))
        {
            std::cerr << "Failed to connect to host\n";
        }
    //assing game world
        std::cout << "Connected to " << hostIp << ":" << port << "\n";
    }
}

void ClientServer::Update()
{
   static bool bQuit = false;

    if (!bQuit)
    {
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
                case CustomMsgTypes::ServerAccept: // i love big steamy men
                    std::cout << "Server accepted connection\n";
                    break;

                case CustomMsgTypes::AssignID:
                {
                    int id;
                    msg >> id;
                    client.pData.m_UniqueID = id;
                    std::cout << "Assigned player game ID: " << client.pData.m_UniqueID << "\n";

                    auto Players = Game2D::GetGame()->m_scene->m_allEntities;


                    auto temp = Game2D::GetGame()->CreatePlayer(client.pData.m_UniqueID);
                    Game2D::GetGame()->SetPlayerEntity(temp);

                }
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

                    Game2D::GetGame()->UpdatePlayerPosition(temppdata.m_UniqueID, temppdata.Xpos, temppdata.Ypos, temppdata.vel);
                }
                break;
                case CustomMsgTypes::PlayerJoined:
                {
                    PlayerData newPlayer;
                    msg >> newPlayer;
                    client.UpdatePlayerData(newPlayer.m_UniqueID, newPlayer);
                    if (newPlayer.m_UniqueID != client.pData.m_UniqueID)
                    {
                        Game2D::GetGame()->CreatePlayer(newPlayer.m_UniqueID);
                    }
                }
                break;
                case CustomMsgTypes::SyncPlayers:
                {

                    std::cout << "Syncing " << client.pData.m_UniqueID + 1 << " players\n";

                    for (uint32_t i = 0; i < client.pData.m_UniqueID + 1; ++i)
                    {
                        PlayerData playerData;
                        msg >> playerData;

                        client.UpdatePlayerData(playerData.m_UniqueID, playerData);

                        if (playerData.m_UniqueID != client.pData.m_UniqueID)
                        {
                            std::cout << "Creating synced player " << playerData.m_UniqueID << "\n";
                            Game2D::GetGame()->CreatePlayer(playerData.m_UniqueID);
                        }
                    }
                }
                break;
                case CustomMsgTypes::UpdateBall:
                {
                    BallData balldata;
                    msg >> balldata;
                    Game2D::GetGame()->UpdateBall(balldata.Xpos, balldata.Ypos);
                }
                break;
                case CustomMsgTypes::RemovePlayer:
                {
                    int playerID;
                    msg >> playerID;

                    std::shared_ptr<Entity> player = Game2D::GetGame()->m_playerMap[playerID]->m_root;

                    Game2D::GetGame()->m_scene->DeleteEntity(player);
                    Game2D::GetGame()->m_entities.erase(std::remove(Game2D::GetGame()->m_entities.begin(), Game2D::GetGame()->m_entities.end(), player), Game2D::GetGame()->m_entities.end());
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

        //This reduces cpu load as server is constantly listening. Can be changed for a better solution, but works for now.
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    //if Bquit is true then stop the server (if hosting server) and client
    if (bQuit)
    {
        DisconnectAndStopServer();
    }
}

void ClientServer::DisconnectAndStopServer()
{

        client.Disconnect();
        if (bHost && server)
        {
            server->Stop();
            server.reset();
        }
        

}

void CustomServer::OnClientDisconnect(std::shared_ptr<net::connection<CustomMsgTypes>> client)
{
    std::cout << "Removing client [" << client->GetID() << "]\n";
}

