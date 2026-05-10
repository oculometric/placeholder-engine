
# namespace: [PEngine] [net]; Headers: [net_server] [net_message] [net_connection] [net_client] [net_common] [net]

## Overview
All networking behaviours that can be used to create clients and servers for a game using the engine. Clients are servers are virtual classes, so that users can easily create their own server and client fitting their own needs. These also contain helper functions that are not overidable that are important for clean up, or for the networking to function correctly so access to changing these functions on the user side is removed to avoid issues. 


<br>

## Types<br>
All types should be in PEngine.

# net_server:

## Functions<br>

| public   | Function                           
|-----------------------------------------------|---------------------------------------------|
| server_interface(std::string& adress, uint16_t port)   | constructor used to assign the listening adress for the server, for example the project defaults to 0.0.0.0 to listen for all connection, but an adress such as "192.0.0.1" can be assigned to only listen for local connections from the same machine. A port is also assign to the server to help direct packets to the right place, for example a server on port 60000 will only listen to connections on port 60000. When selecting a port for a server, ensure that a less commonly used port is being used, as this will reduce any traffic that might try and connect to the server.
| bool start()  | Start up the server on a thread and then listen for any connections by calling WaitForClientConnections()
| void stop()   | stops the server and joins the thread
| void WaitForClientConnections() | recursive function that waits for any clients to connect to the server. Any connection that is made is stored on the server and the client is assigned an ID.
| void MessageClient(std::shared_ptr<connection<t>> client, const message<t>& msg) | Sends a message to the passed in client with the passed in message, used to sending messages to a specific client, such as telling a client they have connected|
| void MessageAllClients(const message<t>& msg, std::shared_ptr<connection<t>> pIgnoreClient = nullptr) | Sends a message to all clients, used to sending updates in games such as player positions or messages to all clients. Defaults to nullptr if a client is not entered. This allows for a server to message all clients as a client doesn't need to be entered, as well as allowing clients to send their movement updates to other clients without the server sending the same data back to the client.|
| void Update(size_t = -1, bool wait = false) | Tells  the server to wait and listen for any messages that are being sent to it and it will then store any messages recieved and resolve them depending on the packet type TODO: FINISH THIS PART!!!!!!!!!!!!!!!|
| virtual void OnClientValidated(std::shared_ptr<connection<t>> client) |Virtual function that the user can overide if they want to do anything when the clients connection to the server is validated. In most cases OnClientConnect() can be used instead of this. |
| void MessageClient() | Returns false if the component is disabled or returns true if the component is enabled.|

| Protected   | Function   
|-----------------------------------------------|---------------------------------------------|   
| virtual void OnClientConnect(std::shared_ptr<connection<t>> client) | Returns false if the component is disabled or returns true if the component is enabled.|
| void OnClientConnect() | Returns false if the component is disabled or returns true if the component is enabled.|
<br>

## Variables<br>

| private component class definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| Entity entity                       | Stores the entity that the component is attached to.         | nullptr             |
| Bool enabled      | Tracks if the component is enabled or disabled | true |

<br>

# net_message:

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