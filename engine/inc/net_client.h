#pragma once
#include "net_common.h"
#include "net_message.h"
#include "tsQueue.h"
#include "net_connection.h"

namespace net
{
	template <typename t>
	class client_interface
	{
	public:

		client_interface() : m_context(), m_thrContext(), m_socket(m_context)
		{
		}

		virtual ~client_interface()
		{
			//if client is destroyed always try and disconnect form the server
			Disconnect();
		}

	public:

		/*
		* @brief Connects the client to the server with the IP and port.
		*/
		bool Connect(const std::string& host, const uint16_t port)
		{
			try
			{
				asio::ip::tcp::resolver resolver(m_context);
				asio::ip::tcp::resolver::results_type endpoints = resolver.resolve(host, std::to_string(port));

				//asio::ip::udp::resolver::results_type a = endpoints;

				// Log resolved endpoints for diagnostics
				for (auto& ep : endpoints)
				{
					std::cout << "[CLIENT] Resolver result: " << ep.endpoint() << "\n";
				}

				m_connection = std::make_unique<connection<t>>(connection<t>::owner::client, m_context, asio::ip::tcp::socket(m_context), m_qMessagesIn);

				m_connection->ConnectToServer(endpoints);

				std::cout << "[CLIENT] Async connection started to " << host << ":" << port << "\n";

				m_thrContext = std::thread([this]() {m_context.run(); });
			}
			catch (std::exception& e)
			{
				std::cerr << "Client Exeption " << e.what() << "\n";
				return false;
			}
			return true;
		}
	
		/*
		* @brief disconencts the client
		*/
		void Disconnect()
		{
			if (IsConnected())
			{
				m_connection->Disconnect();
			}
		
			m_context.stop();
			if (m_thrContext.joinable())
				m_thrContext.join();

			m_connection.reset();
		}

		/*
		* @brief Checks if the client is connected
		*/
		bool IsConnected()
		{
			if (m_connection)
				return m_connection->IsConnected();
			else
				return false;
		}

		/*
		* returns incoming messages
		*/
		tsQueue<owned_message<t>>& Incoming()
		{
			return m_qMessagesIn;
		}

	public:

		/*
		* @brief Sends a message to the server
		*/
		void Send(const message<t>& msg)
		{
			if (IsConnected())
			{
				m_connection->Send(msg);
			}
		}


	protected:
		//asio context handles the data transfer, but client needs a thread to execute its work commands
		asio::io_context m_context;
		std::thread m_thrContext;
		//this is the hardware socket that is connected to the server
		asio::ip::tcp::socket m_socket;
		// the client has a single instance of the "connection" object, which handles the data transfer
		std::unique_ptr<connection<t>> m_connection;

	private:
		tsQueue<owned_message<t>> m_qMessagesIn;
	};
}