#pragma once
#include "net.h"

namespace net
{
	template<typename t>
	class server_interface
	{
	public:
		// Bind to a specific address (e.g. "0.0.0.0" or "192.168.1.50") and port
		server_interface(const std::string& address, uint16_t port)
			: m_asioAcceptor(m_asioContext)
		{
			asio::ip::tcp::endpoint endpoint(asio::ip::make_address(address), port);

			// Open, allow address reuse, bind and listen
			m_asioAcceptor.open(endpoint.protocol());
			m_asioAcceptor.set_option(asio::socket_base::reuse_address(true));
			m_asioAcceptor.bind(endpoint);
			m_asioAcceptor.listen();
		}

		// Convenience ctor: bind to all IPv4 interfaces (0.0.0.0)
		server_interface(uint16_t port)
			: server_interface("0.0.0.0", port)
		{
		}

		bool Start()
		{
			try
			{
				WaitForClientConnection();

				m_threadContext = std::thread([this]() { m_asioContext.run(); });
			}
			catch (std::exception& e)
			{
				std::cerr << "[SERVER] Expetion: " << e.what() << "\n";
				return false;
			}
		
			std::cout << "[SERVER] Started!\n";
			return true;
		}

		void Stop()
		{
			m_asioContext.stop();
			if (m_threadContext.joinable())
				m_threadContext.join();

			std::cout << "[SERVER] Stopped!\n";
		}
	
		//async intruct asio to waot for connection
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

		void AssignServerID()
		{
			ServerID = 1;
		}
		
		int GetServerID()
		{
			return ServerID;
		}

	protected:
		//Called when a client connects can veto connction by returning false
		//Can be any connection 
		virtual bool OnClientConnect(std::shared_ptr<connection<t>> client)
		{
			return false;
		}
		//called when a client disconnects
		virtual void OnClientDisconnect(std::shared_ptr<connection<t>> client)
		{
			
		}
		//Callefd when a message arrives
		virtual void OnMessage(std::shared_ptr<connection<t>> client, message<t>& msg)
		{

		}

	public:
		//called when client validated
		// Can only be validated connections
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