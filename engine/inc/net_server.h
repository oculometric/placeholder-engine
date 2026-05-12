#pragma once
#include "net.h"

namespace net
{
	template<typename t>
	class server_interface
	{
	public:

		/*
		* @brief Server constructor that binds the adress the server is listening for, as well as the port the server is on.
		* for example setting this address to "0.0.0.0" will accept any connection, as long as the port matches.
		*/
		server_interface(const std::string& address, uint16_t port) : m_asioAcceptor(m_asioContext)
		{
			asio::ip::tcp::endpoint endpoint(asio::ip::make_address(address), port);

			m_asioAcceptor.open(endpoint.protocol());
			m_asioAcceptor.set_option(asio::socket_base::reuse_address(false));
			m_asioAcceptor.bind(endpoint);
			m_asioAcceptor.listen();
		}
		/*
		*@brief assgins the listening connections to "0.0.0.0", so only the port needs to be assigned.
		*/
		server_interface(uint16_t port) : server_interface("0.0.0.0", port)
		{

		}

		/*
		* @brief starts a thread for the server.
		*/
		bool Start()
		{
			try
			{
				WaitForClientConnection();

				m_threadContext = std::thread([this]() { m_asioContext.run(); });
			}
			catch (std::exception& e)
			{
				std::cerr << "[SERVER] Exception: " << e.what() << "\n";
				return false;
			}
		
			std::cout << "[SERVER] Started!\n";
			return true;
		}

		/*
		* @brief Stops server and joins the thread
		*/
		void Stop()
		{
			m_asioContext.stop();
			if (m_threadContext.joinable())
				m_threadContext.join();

			std::cout << "[SERVER] Stopped!\n";
		}
	
		/*
		*@brief async intruct asio to waot for connection
		*/ 
		void WaitForClientConnection()
		{
			m_asioAcceptor.async_accept(
				[this](std::error_code ec, asio::ip::tcp::socket socket)
				{
					if (!ec)
					{
						std::cout << "[server] new connection: " << socket.remote_endpoint() << "\n";
						std::shared_ptr<connection<t>> newconn = std::make_shared<connection<t>>(connection<t>::owner::server, m_asioContext, std::move(socket), m_qMessagesIn);

						if (OnClientConnect(newconn))
						{
							//connection allowed so its added to the container of connections
							m_deqConnections.push_back(std::move(newconn));

							m_deqConnections.back()->ConnectToClient(this, nIDCounter++);

							std::cout << "[" << m_deqConnections.back()->GetID() << "] connection approved\n";
						}
						else
						{
							std::cout << "[----] connection denied \n";
						}
					}
					else
					{
						std::cout << "[server] new connection error: " << ec.message() << "\n";
					}
			
					WaitForClientConnection();
				});
		
		}
		/*
		* @brief messages all clients
		*/
		void MessageClient(std::shared_ptr<connection<t>> client, const message<t>& msg)
		{
			if (client && client->IsConnected())
			{
				client->Send(msg);
			}
			else
			{
				OnClientDisconnect(client);
				client.reset();
				m_deqConnections.erase(std::remove(m_deqConnections.begin(), m_deqConnections.end(), client), m_deqConnections.end());
			}
		}


		/*
		* @brief takes in a message to send to all clients, and can ignore certain clients, such as player updates can ignore the sending player
		* so that information being sent from the client is not send back to the same client.
		*/
		void MessageAllClients(const message<t>& msg, std::shared_ptr<connection<t>> pIgnoreClient = nullptr)
		{
			bool bInvalidClientExists = false;

			for (auto& client : m_deqConnections)
			{
				if (client && client->IsConnected())
				{
					if (client != pIgnoreClient)
						client->Send(msg);
				}
				else
				{
					OnClientDisconnect(client);
					client.reset();
					bInvalidClientExists = true;
				}
			}
		
			if (bInvalidClientExists)
				m_deqConnections.erase(std::remove(m_deqConnections.begin(), m_deqConnections.end(), nullptr), m_deqConnections.end());
		}

		/*
		* @brief Server updates, such as listening to packets sent to the server
		* 
		* @param assign maximum messages that the server can hold at once -1 will allow maximum messages.
		* Can also be assigned true or false. False will change nothing, but true will reduce the amount of messages the server
		* can recieve at once, to help prevent the server from being floaded with packets.
		*/
		void Update(size_t nMaxMessages = -1, bool bWait = false)
		{
			if (bWait)
			{
				m_qMessagesIn.wait();
			}

			size_t nMessageCount = 0;
			while (nMessageCount < nMaxMessages && !m_qMessagesIn.empty())
			{
				auto msg = m_qMessagesIn.pop_front();

				OnMessage(msg.remote, msg.msg);

				nMessageCount++;
			}
		}

		//These are not permanent
		void AssignServerID()
		{
			ServerID = 1;
		}
		
		int GetServerID()
		{
			return ServerID;
		}

	protected:
		
		/*
		* @brief Handles client connection, such as assigning a client id
		* 
		*/
		virtual bool OnClientConnect(std::shared_ptr<connection<t>> client)
		{
			return false;
		}
		
		/*
		* @brief Handles client disconnecting from the server
		* 
		*/
		virtual void OnClientDisconnect(std::shared_ptr<connection<t>> client)
		{
			
		}
		
		/*
		* @brief Responsible for handling packets recieved by the server and handles each packet differently
		* depending on the type.
		*/
		virtual void OnMessage(std::shared_ptr<connection<t>> client, message<t>& msg)
		{

		}

	public:
		
		/*
		* @brief Handles the clients validation mostly used to inform client their connection was validated.
		*/
		virtual void OnClientValidated(std::shared_ptr<connection<t>> client)
		{

		}
	
	protected:
		tsQueue<owned_message<t>> m_qMessagesIn;

		std::deque<std::shared_ptr<connection<t>>> m_deqConnections;

		asio::io_context m_asioContext;
		std::thread m_threadContext;
		
		asio::ip::tcp::acceptor m_asioAcceptor;

		uint32_t nIDCounter = 10000;

		int ServerID = 0;
	};
};