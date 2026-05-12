
# namespace: [PEngine] [net]; Headers: [net_server] [net_message] [net_connection] [net_client] [net_common] [net]

## Overview

All networking behaviours that can be used to create clients and servers in the engine. Clients and servers are virtual classes, so that users can easily create their own server and client fitting their own needs. These also contain helper functions that are not overridable that are important for clean up, or for the networking to function correctly so access to changing these functions on the user side is removed to avoid issues. 

This document talks through the different features in the net code, as well as giving an example on how to set up a server and a client for the user to use as a base and can expand on. A diagram is also produced to give a better understanding on how clients and the server talk to eachother, showing the cycle of communication the takes place. 


<br>

## Types<br>


| Types | meaning |
|-----------------------------------------------|---------------------------------------------|
|template class server_interface| Class for creating servers.|
|template struct message_header | holds the packet type and the packet size|
|template struct message |contains the message_header|
|template class connection| handles the connection for the client to server, as well as server to client|
|template struct owned_message |Helps the server know who sent the message|
|template class client_interface| Class for creating clients|
|temaplate class tsQueue| Thread safe queue for holding packets to then be read by the server or client|

## Definitions<br>

| public server_interface definitions  | Job                           
|-----------------------------------------------|---------------------------------------------|
| server_interface(std::string& adress, uint16_t port)   | constructor used to assign the listening adress for the server, for example the project defaults to 0.0.0.0 to listen for all connection, but an adress such as "192.0.0.1" can be assigned to only listen for local connections from the same machine. A port is also assign to the server to help direct packets to the right place, for example a server on port 60000 will only listen to connections on port 60000. When selecting a port for a server, ensure that a less commonly used port is being used, as this will reduce any traffic that might try and connect to the server.
| bool start()  | Start up the server on a thread and then listen for any connections by calling WaitForClientConnections()
| void stop()   | stops the server and joins the thread
| void WaitForClientConnections() | recursive function that waits for any clients to connect to the server. Any connection that is made is stored on the server and the client is assigned an ID.
| void MessageClient(std::shared_ptr<connection<t>> client, const message<t>& msg) | Sends a message to the passed in client with the passed in message, used to sending messages to a specific client, such as telling a client they have connected|
| void MessageAllClients(const message<t>& msg, std::shared_ptr<connection<t>> pIgnoreClient = nullptr) | Sends a message to all clients, used to sending updates in games such as player positions or messages to all clients. Defaults to nullptr if a client is not entered. This allows for a server to message all clients as a client doesn't need to be entered, as well as allowing clients to send their movement updates to other clients without the server sending the same data back to the client.|
| void Update(size_t = -1, bool wait = false) | Tells  the server to wait and listen for any messages that are being sent to it and it will then store any messages recieved and resolve them depending on the packet type.|
| virtual void OnClientValidated(std::shared_ptr<connection<t>> client) |Virtual function that the user can overide if they want to do anything when the clients connection to the server is validated. In most cases OnClientConnect() can be used instead of this. |

| Protected server_interface defintions   | Job   
|-----------------------------------------------|---------------------------------------------|   
| virtual void OnClientConnect(std::shared_ptr<connection<t>> client) | virtual function to perform certain actions when a client connects, such as assinging a client ID and sending the client a message informing that a connection has been made. 
| virtual void OnClientDisconnect(std::shared_ptr<connection<t>> client) | virtual function that is used to perform tasks when a client disconnects, such as removing a client from the server, as well as removing the client from the game world.
| virtual void OnMessage(std::shared_ptr<connection<t>> client, message<t>& msg) | virtual function that should be running in the servers updates loop and should be responsible for handling any packets sent over the network. This function should have methods for detecting the packet type to handle it accordingly. This can be done through enums to easily define the packet type, which should be stored on the packet.
| tsQueue<owned_message<t>> m_qMessagesIn                       | Creates a queue from the tsQueue class, which will store all packets sent to the server      | 
| asio::io_context m_asioContext     |Stores the asio context, which is required for asio to function | 
| std::thread m_threadContext     |The thread that the server is running on| 
| asio::ip::tcp::acceptor m_asioAcceptor     |This is asio's tcp socket acceptor that will isten to tcp packets being sent to the server | 
| uint32_t nIDCounter     |This is value is for the IDs that will be assign to clients on connection. Defualt value is 10000 | 


| message_header definitions  | Job                           
|-----------------------------------------------|---------------------------------------------|
|t id{}| Stores the packet type|
|uint32_t size = 0| the size of the message header|

| message definitions  | Job   
|-----------------------------------------------|---------------------------------------------|
|message_header<t> header {}| creates a message header|
|std::vector<uint8_t> body| the size of the message without header|
|size_t size() const | returns the body + the size of the message_header|
|friend std::ostream& operator << (std::ostream& os, const message<t> & msg)|overrides std::cout to output better packet information|
|template DataType friend message<t>& operator << (message<t>& msg, const DataType& data)| allows packets to store different data types, some types may be to complex, should handle most cases. Error is sent if the data is too complex to send. This is for message being sent over the network|
|template DataType friend message<t>& operator >> (message<t>& msg, DataType& data)| allows packets of different types to be read when recieved. Warning will be send if the data is too complex|

|owned_message definitions | job
|-----------------------------------------------|---------------------------------------------|
|std::shared_ptr<connection<t>> remote = nullptr| The owner of the message|
|message<t> msg|The message being sent|
|friend std::ostream& operator << (std::ostream& os, const owned_message<t>& msg)|Override to easily insert data into a message|

|public connection definitions | job
|-----------------------------------------------|---------------------------------------------|
|enum owner {server, client}| defines the owner of the connection, if it's either the server or the client|
|connection(owner parent, asio::io_context& asioContext, asio::ip::tcp::socket socket, tsQueue<owned_message<t>>& qIn):m_asioContext(asioContext), m_socket(std::move(socket)), m_qMessagesIn(qIn) | constructor to assign the asio context and the connection socket. if this is a server it will create random data to send to clients, and only clients that know how to solve the data will be able to connect. Adds security to prevent random connections|
|uint32_t GetID() const| returns the clients id|
|void ConnectToClient (net::server_interface<t>* server, uint32_t uid = 0)| checks to see if this is a server and if so it sends the client the random data it has constructed and is then given a idle task to do, while it waits for the client to validate itself.|
|void ConnectToServer(const asio::ip::tcp::resolver::results_type& endpoints)|Will read and solve the random data sent by the server and then connect to the server. If it cannot solve the data, or another issue happens when trying to connect to the server and message is sent to the console to notity the client that the conection has failed|
|void disconnect()|Disconnects the client from the server |
|bool IsConnected() const| returns the state of the socket to find out if there is a connection|
|void Send(const message<t>& msg)|Reponsible for sending packets over the network |

|private connection definitions | job
|-----------------------------------------------|---------------------------------------------|
|void ReadHeader()|Reads message header from the socket|
|void ReadBody()|Reads the message body|
|void WriteHeader()|writes and sends the header of the outgoing message|
|void WriteBody()|writes the body of the outgoing message|
|void AddToIncomingMessageQueue()|pushes the recieved message into the incoming message queue|
|uint64_t Scramble(uint64_t nInput)| Scrambles entered data that will be send to client|
|void ReadValidation(net::server_interface<t>* server = nullptr)|Reads and checks the handshake validation data|
|void WriteValidation()|Sends handshake validation data|

|protected connection definitions | job
|-----------------------------------------------|---------------------------------------------|
|asio::ip::tcp::socket m_socket|Socket to store the connection socket|
|asio::io_context& m_asioContext|stores the asio context, as one is needed for asio to function|
|tsQueue<message<t>> m_qMessagesOut|holds all messages to be sent to the remote side of this connection|
|tsQueue<owned_message<t>>& m_qMessagesIn|holds all messages recieved from the remote side of this connection|
|message<t> m_msgTemporaryIn|temporary incoming message containter|
|owner n_OwnerType = owner::server|stores the owner of the connection, if its the client or server|
|uint32_t id = 0| stores the ID|
|uint64_t m_nHandshakeOut = 0|stores relevant handshake information|
|uint64_t m_nHandshakeIn = 0|stores relevant handshake information|
|uint64_t m_nHandshakeCheck = 0|stores relevant handshake information|

|public client_interface definitions | job
|-----------------------------------------------|---------------------------------------------|
|client_interface() : m_context, m_thrContext(), m_socket(m_context)| Constructor stores the context and starts thread|
|virtual ~client_interface()| if the client is destoyed cleanly disconnects from the server|
|bool Connect (const std::string& host, const uint16_t port)| attempts to connect the client to the entered ip address and port number. The tcp connection is then stored on the client. Returns true if a connection is made|
|void Disconnect|Cleanly disconnects the client from the server|
|bool IsConnected()| returns true of false depending on if there is a connection or not|
|tsQueue<owned_message<t>>& Incoming()| returns the messages recieved by the client|
|void Send(const message<t>& msg)| sends a message to the server|

|protected client_interface definitions | job
|-----------------------------------------------|---------------------------------------------|
|asio::io_context m_context|Asio context holder, as one is needed in every asio instance|
|std::thread m_thrContext|Thread for the client|
|asio::ip::tcp::socket m_socket|socket that is connected to the server|
|std::unique_ptr<connection<t>> m_connection|connection object to handle data transfer|

|private client_interface definitions | job
|-----------------------------------------------|---------------------------------------------|
|tsQueue<owned_message<t>> m_qMessagesIn|Contains recieved messages|

|public tsQueue definitions | job
|-----------------------------------------------|---------------------------------------------|
|tsQueue() = default|Constructor to create the queue|
|tsQueue(const tsQueue<t>&) = delete|disables copying the queue|
|virtual ~tsQueue() {clear()}|Clears the queue|
|const t& front()|returns the item at the front of the queue|
|const t& back()|returns the item at the back of the queue|
|bool empty()|check to see if the queue is empty|
|size_t count()|returns the number of elements in the queue|
|void clear() |removes all elements from queue|
|t pop_front()|removes and returns the front item of the queue|
|t pop_back()|removed and returns the last item in the queue|
|void push_back(const t& item)| pushes an item to the back of the queue|
|void push front(const t& item)|pushes and item to the front of the queue|
|void wait()|blocks the current thread until data is in the queue|

|protected tsQueue definitions | job
|-----------------------------------------------|---------------------------------------------|
|std::mutex muxQueue|stops multiple threads from midifying the data, meaning that it is protected|
|std::dequeue<t> deqQueue|stores queue data|
|std::condition_variable cvBlocking|enables the thread to be slept until data arrives|
|std::mutex muxBlocking|Stop the thread from wasting resources and allows it to sleep and wake when needed.|

<br>

<br>

## Usage examples: <br>

# Creating a server <br>
```

#include <iostream>
#include <net.h>

enum class CustomMsgTypes : uint32_t
{
    ServerAccept,
    ServerDeny,
    ServerPing,
    MessageAll,
    ServerMessage,
};

class CustomServer : public net::server_interface<CustomMsgTypes>
{
public:
    CustomServer(uint16_t nPort) : net::server_interface<CustomMsgTypes>(nPort) { }

protected:
    virtual bool OnClientConnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) override
    {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::ServerAccept;
        client->Send(msg);
        return true;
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
        }
    }
};


```
<br>

# Creating a client <br>
```

#include <iostream>
#include <net.h>

enum class CustomMsgTypes : uint32_t
{
	ServerAccept,
	ServerDeny,
	ServerPing,
	MessageAll,
	ServerMessage,
};

class CustomClient : public net::client_interface<CustomMsgTypes>
{
public:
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

};


```
# Using Server 
```

int main()
{
    uint16_t port = 60000;

    CustomServer server(port);

    server.Start();

    std::cout << "Server Started on port: " << port << "\n";

    while (1)
    {
       server.Update(-1, false);
    }
}


```


# Using Client
```

int main()
{
	CustomClient c;
	//Connect to local host
	c.Connect("192.0.0.1", 60000);


    bool bQuit = false;
	
    while (!bQuit)
	{
		if (c.IsConnected())
		{
			if (!c.Incoming().empty())
			{
				auto msg = c.Incoming().pop_front().msg;

				switch (msg.header.id)
				{

				case CustomMsgTypes::ServerAccept:
				{
					std::cout << "Server Accepted Connection\n";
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
				}
			}
		}
		else
		{
			std::cout << "Server Down\n";
			bQuit = true;
		}
	}

}


```


## Reflective report

The networking for the project started in another project to help understand the ASIO library better and to build a simple client and server framework in a simpler environment that would become the base of the net code that would be implemented into the project. This project was created with the aid of a tutorial on youtube [^3], as this helped with understanding the complexity of the ASIO library, as well as how net code could be structured in games. Implementing the net code from the project into the main game engine, wasn't trivial, but there were a few hurdles with using CMAKE, in which the library had to be included into the CMAKE files, but that wasn't too difficult with following the CMAKE structure. Through experiments on this testing project it helped me gain a better understanding of ports and ips that are used for connecting to different connections over the network. Looking at ports from [^6] I learnt that its typically better to use higher port numbers, as these are typically not as busy and will avoid unwanted connections. Although this may not always be true it is always best to experiment with port numbers to find ones with the least traffic. 

From transfering the net code from the testing project a functioning networking framework has been produced in the project, which allows for user of the engine to create their own custom server and client classes to structure any kind of networking architecture. The networking consists of TCP packets to send data over the network from the server to client, as well as client to server.TPC packets are the most important to implement first into a networking project, as TCP packets are connection-oriented [^7]meaning that they need an established connection to work and will ensure that there is a connection between the server and the client, where as UDP packets a connectionless and will not attempt to resend lost data. This leads to a loss of data being send, which typically isn't a problem in games with lost of data being sent, as missing one or a few packets should't affect gameplay, but due to how fast UDP packets are it would make games synchronize better as more packets are able to be sent at faster rates.Packets that clients want to send to other clients are first sent to the server, in which the server will then depending on the packet perform a specific function, such as messaging all other clients with position updates from the sent client. This system works well in allowing the user of the engine to synchronize their players easily, as long as they are sending and handling the right data. 

The use of templates [^2] and virtual classes throughout the project give the user a lot of access to managing their clients and servers however they want, as well as if they want, they could pass in a different datatype to the message class instead of an enum, which could be another expansion into the net code as there is no inherit packet or networked component class, which would further expand the networking and give the user easier access to managing their packets and sending data, as the current system has scalability issues if the user decides to use the same enum format used in the 2DGame demo. this system could become a very large switch case of different packets depending on the number of different enum cases of packet types there could be. This means that the inclusion of a packet class could reduce this, as this could be a templated class that can handle most of the net code itself, but may still require some work on the user end depending on the implementation.

The 2DGame uses a client and server both merged into one class allowing for the user to easily host a server and join a server [^4], depending on what the user wants to do. This displays the different functions that the server and client classes can perform. The class uses the console for the player desciision to join or host a server, but this can be changed to use the ui system with buttons, and could use the text system to enter the ip that the client wants to connect to. This system simply displays the flexibilty of the networking in the project, showing the user that can merge both classes together.

Unities GDC talk on their multiplayer programming [^8] talks about how to structure a networked environment. In this talk they talk about how certain aspects of a game would be server or client authoritive, which I tried to implement into the project. For example clients are responsible for their own movements and updates and the server relays the information to other players. This architecure was important to understand with implementation of the ball object into the project as this ball wouldn't be able to function correctly if all clients were to update the ball position, wich means that either the server or a client would have to take ownership of this object. In this case the host of the server would be assigned as the owner of the ball and would update the ball position and other clients would not update the ball position. This enabled the ball to be synchronized across all clients.

Although there are TCP packets included into the project, the next step in the project would be to include UPD packets, as these packets are quicker at sending data and should be used for sending player updates in games, as UDP packets may be lost, due to them being connectionless [^7], but due to how quick they are this loss of data doesn't matter, as many are sent with player movement updates. This in turn would speed up the networking as UDP packets do not need to have a reliable connection and will not resend any lost data, whereas TCP packets will resend any lost data as this packet type is a garuntee that as long as there is a connection the receipiant will recieve this packet. UPD would be included into the project by adding a new socket for UDP packets for both the server and the client to handle the UDP data as these are seperate connection types. A different port number could be used [^1], as the server would need a UDP socket, as well as the client, but both can operate on the same port. Another port may be used incase traffic gets too large when using one port. The user is already able to define the port number they want to use so adding UPD packets will also allow the user the choice to have different ports for both. The Send function would be changed to SendTCP and will also introduce a SendUDP function to easily send the different packets.  

Another improvement that could be made to the networking is the better handling of client disconnection, as currently sending data such as removing a client from the game world is very difficult for the user to create, as Client can be disconnected if there is a function to disconnect them while the game is open, but if the client is to close the game window the connection is immediatly severed and clients cannot send data to notify the server. This means that the user will have to set up a container of all connections in the server class and then check to see if any have disconnected to then remove the player from the game world. Overall this is more complex that it should be for the user and better disconnection handling should be implemented into the project to allow the user to easily detect if a client has disconnected and then handle it properly such as removing the clients player from the game world of all players.

<br>

## Server and Client Structure Diagram

![Server and Client Structure](ServerClient.png)

This diagram represents how the clients and servers talk to eachother. The server acts as a middleman for the clients and is responsible for sending all data to clients, as clients are not able to talk to eachother, due to there being no connection between them. This means that all data a client wants to send to another client needs to be sent to the server first and then from the server to the other client. This architecture helps add a layer of security for clients, due to the fact that there is no inherit connection between clients, meaning that any attackers cannot try and hijack the connection from their client to another. Not only does this model keep clients safe it is also effective for creating synchronized clients, as there is only one central server for the messages between clients. Without this if clients where all free to message eachother it could easily create a messy system due to clients needing to have multiple different connections to each different client in order to message them, and due to the difference in connection speeds it could lead to unexpected outcomes such as clients losing their synchronization.

## Revisions/Updates

| Revision								  | Description 		              |
|-----------------------------------------------|---------------------------------------------|
| [13/04/2026] Version 1.0.0              | started implementation on another project                              |
| [15/04/2026] Version 1.1.0              |  continued implementation on another project and created the server class, so now the server can host and accept connections from the same port                    |
| [16/04/2026] Version 1.2.0 |Created a client that can now connect to the server with the ability to ping the server and the server can reply back with the speed it took to receive the message |
| [18/04/2026] Version 1.3.0 |Clients can now message all other clients that are connected to the server with a message all function, this can be used to send data, such as player movement data from one client to other clients. This function can also ignore the sending client so that it doesn't recieve the same data its already send out|
| [20/04/2026] Version 1.3.1 |Some security was added to the networking project so that only selected connections can connect to the server. This was done by sending the connecting client a puzzle and will it will give the client time time to solve the puzzle. If the puzzle isn't solved the server assumes that the client is not a valid connection and will restrict the connection. The client will also recieve a message if they fail to connect to the server|
| [25/04/2026] Version 2.0.0              | Started to port the testing project into the main project                             |
| [27/04/2026] Version 2.1.0              | Finished implementing the testing project into the main project                             |
| [30/04/2026] Version 2.2.0              | Client_Server class created that mixes the client and server together so that client can choose to host or join a server                      |
|[12/05/2026]| Version 3.0.0|             | Documentation completed for networking


<br>

>Class and document done by: [Reece Maclachlan], [m016475n@student.staffs.ac.uk]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: [01/05/2026]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: [12/05/2026].

## Refernces

[^1]: https://stackoverflow.com/questions/6437383/can-tcp-and-udp-sockets-use-the-same-port
[^2]: https://learn.microsoft.com/en-us/cpp/cpp/templates-cpp?view=msvc-170
[^3]: https://youtu.be/2hNdkYInj4g
[^4]: https://www.theknowledgeacademy.com/blog/client-server-architecture/
[^5]: https://think-async.com/Asio/
[^6]: https://www.iana.org/assignments/service-names-port-numbers/service-names-port-numbers.xhtml 
[^7]: https://networklessons.com/network-fundamentals/introduction-to-tcp-and-udp
[^8]: https://gdcvault.com/play/1029390/
