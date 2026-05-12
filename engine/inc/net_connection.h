#pragma once
#include "net_common.h"
#include "tsQueue.h"
#include "net_message.h"

namespace net
{

	//forward declare
	template<typename t>
	class server_interface;

	template <typename t>
	class connection : public std::enable_shared_from_this<connection<t>>
	{
	public:

		enum class owner
		{
			server,
			client
		};
	public:

		connection(owner parent, asio::io_context& asioContext, asio::ip::tcp::socket socket, tsQueue<owned_message<t>>& qIn)
			: m_asioContext(asioContext), m_socket(std::move(socket)), m_qMessagesIn(qIn)
		{
			m_nOwnerType = parent;

			// Validation checks
			if (m_nOwnerType == owner::server)
			{
				// Server to client connection so construct random data for client.
				m_nHandshakeOut = uint64_t(std::chrono::system_clock::now().time_since_epoch().count());

				m_nHandshakeCheck = Scramble(m_nHandshakeOut);
			}
			else
			{
				// Client to server so nothing to define.
				m_nHandshakeIn = 0;
				m_nHandshakeOut = 0;
			}
		}

		virtual ~connection()
		{

		}

		uint32_t GetID() const
		{
			return id;
		}

	public:

		/*
		* @brief connects serve to client with handshake data
		*/
		void ConnectToClient(net::server_interface<t>* server, uint32_t uid = 0)
		{
			if (m_nOwnerType == owner::server)
			{
				if (m_socket.is_open())
				{
					id = uid;

					//Validate client connecting with handshake data.
					WriteValidation();


					//Task to wait for validation.
					ReadValidation(server);
				}
			}
		}

		/*
		* @brief connects client to server and read handshake data to allow connection
		*/
		void ConnectToServer(const asio::ip::tcp::resolver::results_type& endpoints)
		{
			if (m_nOwnerType == owner::client)
			{
				asio::async_connect(m_socket, endpoints,
					[this](std::error_code ec, asio::ip::tcp::endpoint endpoint)
					{
						if (!ec)
						{
							//Server will send packet to be validated, so this will wait for it and then respond
							ReadValidation();
						}
						else
						{
							// Log failure so caller can diagnose reachability / firewall / resolver issues.
							std::cout << "[CONNECTION] Failed to connect to " << endpoint << " : " << ec.message() << "\n";
							// ensure socket closed to keep state consistent
							std::error_code ignore_ec;
							m_socket.close(ignore_ec);
						}
					});
			}
		}
		
		void Disconnect()
		{
			if (IsConnected())
			{
				asio::post(m_asioContext, [this]() {m_socket.close(); });
			}
		}
		
		bool IsConnected() const
		{
			return m_socket.is_open();
		}
	
		void StartListening()
		{

		}
	public:
		void Send(const message<t>& msg)
		{
			asio::post(m_asioContext,
				[this, msg]()
				{
					bool bWritingMessage = !m_qMessagesOut.empty();
					m_qMessagesOut.push_back(msg);
					if (!bWritingMessage)
					{
						WriteHeader();
					}
				});
		}

	private:

		/*
		* @brief prime context ready to read a message header
		*/ 
		void ReadHeader()
		{
			asio::async_read(m_socket, asio::buffer(&m_msgTemporaryIn.header, sizeof(message_header<t>)),
				[this](std::error_code ec, std::size_t length)
				{
					if (!ec)
					{
						if (m_msgTemporaryIn.header.size > 0)
						{
							m_msgTemporaryIn.body.resize(m_msgTemporaryIn.header.size);
							ReadBody();
						}
						else
						{
							AddToIncomingMessageQueue();
						}
					}
					else
					{
						std::cout << "{" << id << "} Read Header Fail.\n";
						m_socket.close();
					}
				});
		}

		/*
		* @brief prime context ready to read a message body
		*/
		void ReadBody()
		{
			asio::async_read(m_socket, asio::buffer(m_msgTemporaryIn.body.data(), m_msgTemporaryIn.body.size()),
				[this](std::error_code ec, std::size_t length)
				{
					if (!ec)
					{
						AddToIncomingMessageQueue();
					}
					else
					{
						std::cout << "[" << id << "] Read Body Fail.\n";
						m_socket.close();
					}
				});
		}

		/*
		* @brief writes header of message
		*/
		void WriteHeader()
		{
			asio::async_write(m_socket, asio::buffer(&m_qMessagesOut.front().header, sizeof(message_header<t>)),
				[this](std::error_code ec, std::size_t length)
				{
					if (!ec)
					{
						if (m_qMessagesOut.front().body.size() > 0)
						{
							WriteBody();
						}
						else
						{
							m_qMessagesOut.pop_front();
							if (!m_qMessagesOut.empty())
							{
								WriteHeader();
							}
						}
					}
					else
					{
						std::cout << "[" << id << "] Write Header Fail\n";
						m_socket.close();
					}
				});
		}

		/*
		* @brief writes body of message
		*/
		void WriteBody()
		{
			asio::async_write(m_socket, asio::buffer(m_qMessagesOut.front().body.data(), m_qMessagesOut.front().body.size()),
				[this](std::error_code ec, std::size_t length)
				{
					if (!ec)
					{
						m_qMessagesOut.pop_front();

						if (!m_qMessagesOut.empty())
						{
							WriteHeader();
						}
					}
					else
					{
						std::cout << "[" << id << "] Write Body Failure\n";
						m_socket.close();
					}
				});
		}	

		/*
		* @brief adds messages to incoming queue
		*/
		void AddToIncomingMessageQueue()
		{
			if (m_nOwnerType == owner::server)
			{
				m_qMessagesIn.push_back({ this->shared_from_this(), m_msgTemporaryIn });
			}
			else
			{
				m_qMessagesIn.push_back({ nullptr, m_msgTemporaryIn });
			}

			ReadHeader();
		}

		//Encrypt / scramble data
		// Simple encryption not completely safe if someone tries hard enough they can get in.
		uint64_t Scramble(uint64_t nInput)
		{
			uint64_t out = nInput ^ 0xDEADBEEFC0DECAFE;
			out = (out & 0XF0F0F0F0F0F0F0) >> 4 | (out & 0XF0F0F0F0F0F0F0) << 4;
			return out ^ 0xC0DEFACE12345678;
		}
		
		void WriteValidation()
		{
			asio::async_write(m_socket, asio::buffer(&m_nHandshakeOut, sizeof(uint64_t)),
				[this](std::error_code ec, std::size_t length)
				{
					if (!ec)
					{
						//Validation data sent, clients should sit and wait
						// for a response (or a closure)
						if (m_nOwnerType == owner::client)
							ReadHeader();
					}
					else
					{
						m_socket.close();
					}
				});
		}

		void ReadValidation(net::server_interface<t>* server = nullptr)
		{
			asio::async_read(m_socket, asio::buffer(&m_nHandshakeIn, sizeof(uint64_t)),
				[this, server](std::error_code ec, std::size_t length)
				{
					if (!ec)
					{
						if (m_nOwnerType == owner::server)
						{
							if (m_nHandshakeIn == m_nHandshakeCheck)
							{
								//Client had provided a valid solutuion so allow it to connect properly.
								std::cout << "client validated" << std::endl;
								server->OnClientValidated(this->shared_from_this());

								//sit waiting to receive data now
								ReadHeader();
							}
							else
							{
								// can edit to blacklist client.
								std::cout << "Client Disonnected (Fail Validation)" << std::endl;
								m_socket.close();
							}
						}
						else
						{
							//connection is a client, so solve puzzle
							m_nHandshakeOut = Scramble(m_nHandshakeIn);

							//write result
							WriteValidation();
						}
					}
					else
					{
						//failure occured
						std::cout << "Client disconnected (ReadValidation)" << std::endl;
						m_socket.close();
					}
				});
		}

	protected:
		// Unique socket for each connection
		asio::ip::tcp::socket m_socket;

		// context to be shared with asio instance
		asio::io_context& m_asioContext;

		// holds all messages to be send to the remote side of this connection
		tsQueue<message<t>> m_qMessagesOut;

		// hold all messages recieved from the remote side of this connection
		tsQueue<owned_message<t>>& m_qMessagesIn;

		message<t> m_msgTemporaryIn;

		owner m_nOwnerType = owner::server;
		uint32_t id = 0;

		//Handshake Validation
		uint64_t m_nHandshakeOut = 0;
		uint64_t m_nHandshakeIn = 0;
		uint64_t m_nHandshakeCheck = 0;

	};
}
