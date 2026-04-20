# namespace: PEngine::AI; classes: NavigationSpatialNode, NavigationSpatialContainer, NavigationAgent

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
| static NavigationSpatialNode* GetNodeSpanningLocation(glm::vec3 vector, float upperYMul = 1, float lowerYMul = 0.25f, float upperYAdd = 2, float lowerYAdd = 0)  | Gets the closest node covering a location and it will also treet the nodes as if they have a 3D hight which you can modify the scale and minmal bounds of. will return nullptr if no node can be found and result can also be corupted by add or remove nodes so be careful of that. |
| static NavigationSpatialNode* GetNodeByIndex(unsigned int index);                                                                                                | Gets the node by index and if it fails the program will go unstable and the result can also be corupted by add or remove nodes as well.                                                                                                                                              |

<br>

| public NavigationSpatialNode Functions  | Job                                                                                                                                  |
|-----------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------|
| bool ReachedEndOfPath()                 | Returns true if there are no more nodes in the path.                                                                                 |
| bool PathIsValid()                      | Returns true if path calulation didnt fail.                                                                                          |
| std::stack<unsigned int> GetPath()      | Gets the path as a stack object with indexs to the nodes that must be visited along the path. nodes already visited will be removed. |
| std::stack<unsigned int>* GetPathPtr()  | Gets a real time updating vesion of the path as a stack.                                                                             |
| glm::vec3 GetEndingLocation()           | Gets the destanation of the path the AI is following or of the last path the AI followed if it isn't moving.                         |
| glm::vec3 GetCurrentTileTargetLoation() | Gets the location we are currently tavling towards in the current tile.                                                              |
| glm::vec3 GetStartingLocation()         | Gets the location we started path genaration from.                                                                                   |
| void MoveTo(glm::vec3 location)         | Calulates a path towards location and then makes the AI follow that path.                                                            |

| protected NavigationSpatialNode Functions                                | Job                                                                                                                                  |
|--------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------|
| virtual void Update(float deltatime) override                            | DONT override this methord handles the path following logic.                                                                         |
| virtual glm::vec3 MoveTowardsTile(unsigned int currentTile, float delta) | Makes us move towards a location in currentTile and it must return the location the AI is moving towards.                            |
| virtual bool IsAtTile(unsigned int currentTile)                          | If it returns true we start moving to the next tile.                                                                                 |
| virtual float Heuristic(unsigned int node, unsigned int othernode)       | By default this is manhatten but it can be overrided to be replace with other huristics.                                             |

<br>


## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
|-----------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 0.0.1                           | created base system for navigation apart from the navmesh genarator which wasnt made because it requires a collision system which currently isnt implmented to extent it needs to be. This issue has been raised with the physics person so im just waiting on that and as for why I would start work on this without that it was my understanding collision would be done by now and I didnt realise it wasnt unitll I was half way thougth and at that point It was easier to just finish them off for now. Next time I will make sure to check to avoid doing work that can not even be used or tested. |
| version 0.0.2                           | Made it so the first node in navigation gets skiped unless its the last node and also made it so that on the last node it just gose streight to the end. ans change the names of m_neighbours and m_currentIndex to be more clear. Still waiting on collision.                                                                                                                                                                                                                                                                                                                                             |

<br>

## Relevant Sources
- [Stanford Theory Group - Introduction to A*](https://theory.stanford.edu/~amitp/GameProgramming/AStarComparison.html)
- [A* Search Algorithm](https://www.geeksforgeeks.org/dsa/a-search-algorithm/)
- [Artificial Intelligence for Games, 2nd Edition](https://learning.oreilly.com/library/view/artificial-intelligence-for/9780123747310/K16171_C004.xhtml#sec4-3)
- [AI for Game Developers](https://learning.oreilly.com/library/view/ai-for-game/0596005555/ch07.html#ch07_sect1_001)

<br>

>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First Created: 24/3/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last Updated: 20/4/2026.