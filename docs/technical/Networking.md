
# namespace: [PEngine] [net]; Headers: [net_server] [net_message] [net_connection] [net_client] [net_common] [net]

## Overview
All networking behaviours that can be used to create clients and servers for a game using the engine. Clients are servers are virtual classes, so that users can easily create their own server and client fitting their own needs. These also contain helper functions that are not overidable that are important for clean up, or for the networking to function correctly so access to changing these functions on the user side is removed to avoid issues. 


<br>

## Types<br>
All types should be in PEngine, aswell as net


| Types | meaning |
|-----------------------------------------------|---------------------------------------------|
|template class server_interface| Class for creating servers.|
|template struct message_header | holds the packet type and the packet size|
|template struct message |contains the message_header|
|template class connection| handles the connection for the client to server, as well as server to client|
|template struct owned_message ||
|template class client_interface| Class for creating clients|
|temaplate class tsQueue| Thread safe queue for holding packets to then be read by the server or client|
|||
|||

## Definitions<br>

| public server_interface definitions  | Job                           
|-----------------------------------------------|---------------------------------------------|
| server_interface(std::string& adress, uint16_t port)   | constructor used to assign the listening adress for the server, for example the project defaults to 0.0.0.0 to listen for all connection, but an adress such as "192.0.0.1" can be assigned to only listen for local connections from the same machine. A port is also assign to the server to help direct packets to the right place, for example a server on port 60000 will only listen to connections on port 60000. When selecting a port for a server, ensure that a less commonly used port is being used, as this will reduce any traffic that might try and connect to the server.
| bool start()  | Start up the server on a thread and then listen for any connections by calling WaitForClientConnections()
| void stop()   | stops the server and joins the thread
| void WaitForClientConnections() | recursive function that waits for any clients to connect to the server. Any connection that is made is stored on the server and the client is assigned an ID.
| void MessageClient(std::shared_ptr<connection<t>> client, const message<t>& msg) | Sends a message to the passed in client with the passed in message, used to sending messages to a specific client, such as telling a client they have connected|
| void MessageAllClients(const message<t>& msg, std::shared_ptr<connection<t>> pIgnoreClient = nullptr) | Sends a message to all clients, used to sending updates in games such as player positions or messages to all clients. Defaults to nullptr if a client is not entered. This allows for a server to message all clients as a client doesn't need to be entered, as well as allowing clients to send their movement updates to other clients without the server sending the same data back to the client.|
| void Update(size_t = -1, bool wait = false) | Tells  the server to wait and listen for any messages that are being sent to it and it will then store any messages recieved and resolve them depending on the packet type TODO: FINISH THIS PART!!!!!!!!!!!!!!!|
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

<br>

# net_message:

## class:

|template <typename t> class connection| 

### struct:

|template <typename t> struct owner_message|


### Variables <>


## struct:

## Functions:

 public component class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void Awake()   | First thing called and acts as the entites constructor, should be used to assign variables or call functions.
| void Start()   | Legacy, same function as Awake().
| void Update()  | Updates this code every frame.
| Template<typename T> std::shared_ptr<T> AddComponent   | Add a component to the component, as long as it inherits the component class.
| Template<typename T> T* GetComponent   | Returns the given component if the component it on the entity.


## Variables<br>

| private entity class definitions | what is does | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::vector<std::shared_ptr<Component>> components | Stores all components on this entity | empty


<br>

# net_connection:

## Functions:

 public component class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void Awake()   | First thing called and acts as the entites constructor, should be used to assign variables or call functions.
| void Start()   | Legacy, same function as Awake().
| void Update()  | Updates this code every frame.
| Template<typename T> std::shared_ptr<T> AddComponent   | Add a component to the component, as long as it inherits the component class.
| Template<typename T> T* GetComponent   | Returns the given component if the component it on the entity.


## Variables<br>

| private entity class definitions | what is does | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::vector<std::shared_ptr<Component>> components | Stores all components on this entity | empty


<br>

# net_client:

## Functions:

 public component class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void Awake()   | First thing called and acts as the entites constructor, should be used to assign variables or call functions.
| void Start()   | Legacy, same function as Awake().
| void Update()  | Updates this code every frame.
| Template<typename T> std::shared_ptr<T> AddComponent   | Add a component to the component, as long as it inherits the component class.
| Template<typename T> T* GetComponent   | Returns the given component if the component it on the entity.


## Variables<br>

| private entity class definitions | what is does | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::vector<std::shared_ptr<Component>> components | Stores all components on this entity | empty


<br>
## Usage examples: <br>

## Creating a component <br>
```

```
<br>

## Creating an entity and adding a component <br>
```
main.cpp

int main()
{
    auto scene = std::make_shared<Scene>();

    entity = scene->AddEntity();

    entity->AddComponent<Transform>();

    entity->Start();
}

```
<br>

## Revisions/Updates

| Revision								  | Description 		              |
|-----------------------------------------------|---------------------------------------------|
| [06/03/2026] Version 1.0.0              | ECS implemented with base function calls to allow for adding and getting components                                 |
| [07/03/2026] Version 1.1.0              |  Entities now start with a Transform component and components can be enabled/ disabled                    |
| [09/03/2026] Version 1.2.0 |Documentation updated and entities now private. Added function call to get components entity  |
| [10/03/2026] Version 1.3.0 |Entities are now created in scenes, similar to how components are created in entities.  |
| [12/03/2026] Version 1.3.1 |Documentation updated to match all current systems |
<br>


>Class and document done by: [Reece Maclachlan], [m016475n@student.staffs.ac.uk]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: [07/05/2026]&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: [10/05/2026].