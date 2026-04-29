# namespace: PEngine::AI; classes: NavigationSpatialNode, NavigationSpatialContainer, NavigationAgent, NavigationSpatialParser

## Overview
| class objects | AI | copyable and moveable | instantiable | agent component |
|---------------|----|-----------------------|--------------|-----------------|


<br>

## Types
All types should be in PEngine::AI

| Types                                              | Meaning                                                                                         |
|----------------------------------------------------|-------------------------------------------------------------------------------------------------|
| class NavigationSpatialNode                        | Contains the data for a navmesh node.                                                           |
| class NavigationSpatialContainer                   | A child capable behaviour tree node.                                                            |
| class NavigationAgent : public virtual Component   | Can exacute and process a behaviour tree and it can also be added as a Component to the entity. |


<br>

## Variables
| public NavigationSpatialNode Variables                   | Meaning                                                                                                                                                  | defaul value                  |
|----------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------|-------------------------------|
| bool m_walkable                                          | If set to false the npcs can no longer walk in this area.                                                                                                | true                          |
| float m_cost                                             | Incressing the value will discorage npcs from walking in this area.                                                                                      | 0.0f                          |
| unsigned int m_spatialContainerIndex                     | The index of the node in NavigationSpatialContainer, you do not need to set this but if you want to you can just dont make a mistake.                    | 0                             |
| std::vector\<unsigned int\> m_spatialContainerNeighbours | The links to the neighbours around the node. Note this list is not in any order. and the actual nodes can be accessed thougth NavigationSpatialContainer | std::vector\<unsigned int\>() |
| std::vector\<glm::vec3\> m_fixures                       | Defines the walkable area this space repasents.                                                                                                          | std::vector\<glm::vec3\>()    |

<br>

## Functions

| public NavigationSpatialNode Functions                                 | Job                                                                                       |
|------------------------------------------------------------------------|-------------------------------------------------------------------------------------------|
| glm::vec3 GetMax(float extent = 0)                                     | Returns a vector with the highest X, Y, Z values out of all the fxtures plus extent.      |
| glm::vec3 GetMin(float extent = 0)                                     | Returns a vector with the lowest X, Y, Z values out of all the fxtures takeaway extent.   |
| glm::vec3 GetCenter()                                                  | Returns the average of all the fixtures.                                                  |
| glm::vec3 GetMinMaxCenter(float extent = 0)                            | Returns the average of GetMin(extent) and GetMax(extent).                                 |
| glm::vec3 GetMinMaxHalfExtent(float extent = 0)                        | If this node was a box this would return the half extent of that box.                     |
| std::array<NavigationSpatialNode, 8> MinMaxSubdivied(float extent = 0) | If this node was a box this would return a sub divided mesh of that box.                  |

<br>

| public NavigationSpatialContainer Functions                                                                                                                      | Job                                                                                                                                                                                                                                                                                  |
|------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| static unsigned int AddNode(NavigationSpatialNode node, float extent = 0.05f)                                                                                    | Adds a node to the container which means it can not be used by NPCs for navigation it will also take care of setting the m_spatialContainerIndex, and nighbours of the node.                                                                                                         |
| static unsigned int AddNodeWithoutNeighbourChecks(NavigationSpatialNode node)                                                                                    | Adds a node to the cotainer allowing it to be used for navigation but you need to set the nighbour links. most likely not best to use.                                                                                                                                               |
| static void RemoveNodeAtIndex(unsigned int index)                                                                                                                | Removes a node and all nebigour links refrencing it.                                                                                                                                                                                                                                 |
| static void RemoveAllNodes(unsigned int index)                                                                                                                   | Removes all the nodes.                                                                                                                                                                                                                                 |
| static NavigationSpatialNode* GetNodeSpanningLocation(glm::vec3 vector, float upperYMul = 1, float lowerYMul = 0.25f, float upperYAdd = 2, float lowerYAdd = 0)  | Gets the closest node covering a location and it will also treet the nodes as if they have a 3D hight which you can modify the scale and minmal bounds of. will return nullptr if no node can be found and result can also be corupted by add or remove nodes so be careful of that. |
| static NavigationSpatialNode* GetNodeByIndex(unsigned int index);                                                                                                | Gets the node by index and if it fails the program will go unstable and the result can also be corupted by add or remove nodes as well.                                                                                                                                              |

<br>

| public NavigationAgent Functions        | Job                                                                                                                                  |
|-----------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------|
| bool ReachedEndOfPath()                 | Returns true if there are no more nodes in the path.                                                                                 |
| bool PathIsValid()                      | Returns true if path calulation didnt fail.                                                                                          |
| std::stack<unsigned int> GetPath()      | Gets the path as a stack object with indexs to the nodes that must be visited along the path. nodes already visited will be removed. |
| std::stack<unsigned int>* GetPathPtr()  | Gets a real time updating vesion of the path as a stack.                                                                             |
| glm::vec3 GetEndingLocation()           | Gets the destanation of the path the AI is following or of the last path the AI followed if it isn't moving.                         |
| glm::vec3 GetCurrentTileTargetLoation() | Gets the location we are currently tavling towards in the current tile.                                                              |
| glm::vec3 GetStartingLocation()         | Gets the location we started path genaration from.                                                                                   |
| void MoveTo(glm::vec3 location)         | Calulates a path towards location and then makes the AI follow that path.                                                            |

| protected NavigationAgent Functions                                      | Job                                                                                                                                  |
|--------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------|
| virtual void Update(float deltatime) override                            | DONT override this methord handles the path following logic.                                                                         |
| virtual glm::vec3 MoveTowardsTile(unsigned int currentTile, float delta) | Makes us move towards a location in currentTile and it must return the location the AI is moving towards.                            |
| virtual bool IsAtTile(unsigned int currentTile)                          | If it returns true we start moving to the next tile.                                                                                 |
| virtual float Heuristic(unsigned int node, unsigned int othernode)       | By default this is manhatten but it can be overrided to be replace with other huristics.                                             |

<br>

| public NavigationSpatialParser Functions                               | Job                                                                                                |
|------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------|
| static bool LoadFile(const std::string& file)                          | If provided with a resource path to a navmesh it will load it into the NavigationSpatialContainer. |
| static bool LoadString(const std::string& string)                      | If provided with the data of a navmesh it will load it into the NavigationSpatialContainer.        |

<br>


## Usage examples
### how to load in a navmesh


### how to control AI movement


## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
|-----------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 1.0.0                           | created base system for navigation apart from the navmesh genarator which wasnt made because it requires a collision system which currently isnt implmented to extent it needs to be. This issue has been raised with the physics person so im just waiting on that and as for why I would start work on this without that it was my understanding collision would be done by now and I didnt realise it wasnt unitll I was half way thougth and at that point It was easier to just finish them off for now. Next time I will make sure to check to avoid doing work that can not even be used or tested. |
| version 1.1.0                           | Made it so the first node in navigation gets skiped unless its the last node and also made it so that on the last node it just gose streight to the end. ans change the names of m_neighbours and m_currentIndex to be more clear. Still waiting on collision.                                                                                                                                                                                                                                                                                                                                             |
| version 2.1.0                           | Made NavigationSpatialParser in such a manner thet we are no longer reliante on a full collision system being in place for namesh genaration because it currently dosent seem like one will be made in time that also has ray checking.                                                                                                                                                                                                                                                                                                                                                                    |


<br>

## Reflective writings <br>
### Reflection 1.0.0 <br>
#### What was developed <br>
Made a lot of the base features required for AI navigation such as naviagation tiles, a class to hold all the tiles and a class which can navigate between the tiles. A navmesh genarator was not made because I am currently waithing on the collision system to be completed which is required inored to make sure the tiles dont clip thougth the floor. 

<br>


#### How I feel about this <br>
I do like the progress I have made today but I am a little elated that I couldnt make a navmesh genarator at the current moment. Apart form that althougth I do believe everything works I do want to go thougth it at some point just to double check it all.

<br>


#### Evaluration of work <br>
A lot of the navigation system is simple to use as well as simple to access which is convenient. The navagation agent is also well designed and a lot of its movment logic can be overriden to better met the needs of other potential devloperes using the engie. 

<br>


#### Conclusion <br>
A lot of work towards the navigation system was acomplished but there is more to be done to actually make the navmeshes and also store them as asset files.

<br>


#### Next steps <br>
Look for issues with naviagation system so far and then finsh off the rest of it when there is a proper full colision system in place.

<br>


### Reflection 2.1.0 <br>
#### What was developed <br>
In this update a navagation data paser was made witch allows hand made navmeshes to be loaded into the program and used as a means of npc navigation. Navmeshes in questiuon now have to be done by hand as well.

<br>


#### How I feel about this <br>
I don't nessisarily like how the paser can not work with a genarator and I also dont like that there is no genarator, but the plan is for the next four weeks to be used to make the game and there is not enougth time left to implment a navmesh gemarator with the collision system, which still isnt done, so this is regretably the course of action, moving on without a navmesh genarator, I had to take.

<br>


#### Evaluration of work <br>
The parser has some soild error checking systems in place to handle every edge case the can be provided by the json format, which is the fomat uch to layout the navmesh, it also autmates a lot of steps for you so you just have to fread it the data and it dose the rest which is a nice conveniance and it can also be made to pase the data at faster speads with nebigor checking disable which is good for big maps.

It dose however not provide much details on what is currently being done so it will be hard to make it work with something like a loading screen.

<br>


#### Conclusion <br>
A navigation parser was created which can parse in navigation data from an extenral json file, I dont like how I wasnt able to wite a navmesh genarator and that we now have to resort to messing around with json to create a navmesh insted. The paser however dose work well and makes a lot of this as easy as it can be.

<br>


#### Next steps <br>
I have not got more work at the moment so I will supose I will ask for some or I will try my hand at intergrating my rtuts system by myself. There is also no more work that needs to be done to navigation at the moment.

<br>


## Relevant Sources
- [Stanford Theory Group - Introduction to A*](https://theory.stanford.edu/~amitp/GameProgramming/AStarComparison.html)
- [A* Search Algorithm](https://www.geeksforgeeks.org/dsa/a-search-algorithm/)
- [Artificial Intelligence for Games, 2nd Edition](https://learning.oreilly.com/library/view/artificial-intelligence-for/9780123747310/K16171_C004.xhtml#sec4-3)
- [AI for Game Developers](https://learning.oreilly.com/library/view/ai-for-game/0596005555/ch07.html#ch07_sect1_001)

<br>

>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First Created: 24/3/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last Updated: 23/4/2026.