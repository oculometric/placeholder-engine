#pragma once

#include <json/json.hpp>
#include <glm/glm.hpp>
#include <component.h>
#include <entity.h>

#include <array>
#include <vector>
#include <stack>
#include <cmath>

#include "filesystem.h"
#include "physics_components.h"
#include "logger.h"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 23/3/2026. Last updated 21/4/2026.                                    *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

namespace PEngine
{
namespace AI
{
	/**
	* @brief the base tile used to make the navmesh
	*/
	class NavigationSpatialNode
	{
	public:
		NavigationSpatialNode();
		virtual ~NavigationSpatialNode();

		bool m_walkable = true;
		float m_cost = 0.0f;

		unsigned int m_spatialContainerIndex = 0;
		std::vector<unsigned int> m_spatialContainerNeighbours = std::vector<unsigned int>();

		std::vector<glm::vec3> m_fixures = std::vector<glm::vec3>();

		/**
		* @brief gets the max point of the bounding box
		*
		* @param[extent] extent: extends the bounding box used by this amout but onl in the function;
		* 
		* @return A glm::vec3 vector containg the requested data.
		*/
		glm::vec3 GetMax(float extent = 0);

		/**
		* @brief gets the min point of the bounding box
		*
		* @param[extent] extent: extends the bounding box used by this amout but onl in the function;
		* 
		* @return A glm::vec3 vector containg the requested data.
		*/
		glm::vec3 GetMin(float extent = 0);

		/**
		* @gets the center point of all the fixtures
		*
		* @return A glm::vec3 vector containg the requested data.
		*/
		glm::vec3 GetCenter();

		/**
		* @brief gets then center point of the bounding box
		*
		* @param[extent] extent: extends the bounding box used by this amout but onl in the function;
		* 
		* @return A glm::vec3 vector containg the requested data.
		*/
		glm::vec3 GetMinMaxCenter(float extent = 0);

		/**
		* @brief gets the half extent of the bounding box
		*
		* @param[extent] extent: extends the bounding box used by this amout but onl in the function;
		* 
		* @return A glm::vec3 vector containg the requested data.
		*/
		glm::vec3 GetMinMaxHalfExtent(float extent = 0);

		/**
		* @brief sub didvideds the bounding box and returns the results as spatial nodes with nothing but bounding boxes
		*
		* @param[extent] extent: extends the bounding box used by this amout but onl in the function;
		* 
		* @return A glm::vec3 vector containg the requested data.
		*/
		std::array<NavigationSpatialNode, 8> MinMaxSubdivied(float extent = 0);

	};

	/**
	* @brief cotains all the navmesh data fo the current scene
	*/
	class NavigationSpatialContainer
	{
	public:

		static unsigned int AddNode(NavigationSpatialNode node, float extent = 0.05f);
		static unsigned int AddNodeWithoutNeighbourChecks(NavigationSpatialNode node);

		static void RemoveNodeAtIndex(unsigned int index);
		static void RemoveAllNodes();

		static NavigationSpatialNode* GetNodeSpanningLocation(glm::vec3 vector, float upperYMul = 1, float lowerYMul = 0.25f, float upperYAdd = 2, float lowerYAdd = 0);
		static NavigationSpatialNode* GetNodeByIndex(unsigned int index);

	private:
		static std::vector<NavigationSpatialNode> m_nodes;

		static bool NodeOverlapCheck(glm::vec3 aMin, glm::vec3 aMax, glm::vec3 bMin, glm::vec3 bMax);

		NavigationSpatialContainer();
		~NavigationSpatialContainer();
	};

	/**
	* @brief a component that can calulate paths using NavigationSpatialContainer
	*/
	class NavigationAgent : public virtual Component
	{
	public:
		bool m_noUp = true;
		float m_speed = 10.0f;

		float m_hCostWeight = 1.0f;
		float m_gCostWeight = 1.0f;


		NavigationAgent();
		virtual ~NavigationAgent();
		
		/**
		* @brief finds out if the path is valid.
		*
		* @return If the path is not vaild, meaning the end is not reachable, it will return false otherwise it will return true.
		*/
		bool ReachedEndOfPath();

		/**
		* @brief finds out if the path is valid.
		*
		* @return If the path is not vaild, meaning the end is not reachable, it will return false otherwise it will return true.
		*/
		bool PathIsValid();


		/**
		* @brief gets the path at a moment.
		*
		* @return the path as a stack of indexs which can be used with NavigationSpatialContainer to get the tiles.
		*/
		std::stack<unsigned int> GetPath();

		/**
		* @brief gets the path as a pointer so you can see it being navigated in real time.
		*
		* @return the path as a stack of indexs which can be used with NavigationSpatialContainer to get the tiles.
		*/
		std::stack<unsigned int>* GetPathPtr();

				
		/**
		* @brief gets the location we are currently moving towards.
		*
		* @return a vector containg the location.
		*/
		glm::vec3 GetEndingLocation();

		/**
		* @brief gets the location we are currently moving towards.
		*
		* @return a vector containg the location.
		*/
		glm::vec3 GetCurrentTileTargetLoation();

		/**
		* @brief gets the location we started path genaration from.
		*
		* @return a vector containg the location.
		*/
		glm::vec3 GetStartingLocation();


		/**
		* @brief crates a path that moves us towards a location and then we will begin moving.
		*
		* @param[location] location: The location we are moving to;
		*/
		void MoveTo(glm::vec3 location);

	protected:
		
		/**
		* @brief The update function that runs the movement logic.
		*
		* @param[deltatime] deltatime: The time that passed between frames.
		*/
		virtual void Update(float deltatime) override;

		/**
		* @brief the function gets exacuted when there is no more motion this is useful for breaking
		*/
		virtual void NoMovmentUpdate(float delta);

		/**
		* @brief exacuted in the event pathfinding fails
		* 
		* @param[failureType] failureType: 0 = no findable start node, 1 no findable end node, 2 faild to connect start to end
		* @param[failureType] path: allows you to modify the path
		* @param[currentNode] currentNode: allows you to modify the location of the current node
		* @param[startNode] startNode: allows you to modify the location of the start node
		* @param[endNode] endNode: allows you to modify the location of the end node
		*/
		virtual void MovementFailure(unsigned int failureType, std::stack<unsigned int>* path, glm::vec3* currentNode, glm::vec3* startNode, glm::vec3* endNode);

		/**
		* @brief the function that handles moving the manager towards a location.
		*
		* @param[currentTile] currentTile: The tile we are moving towards;
		* 
		* @return the location we are moving towards.
		*/
		virtual glm::vec3 MoveTowardsTile(unsigned int currentTile, float delta);

		/**
		* @brief if we are at the part of the current tile we need to be at then this needs to return true.
		*
		* @param[currentTile] currentTile: The title we are checking if we are at;
		*
		* @return have we reached the tile.
		*/
		virtual bool IsAtTile(unsigned int currentTile);

		/**
		* @brief halds the hurstics logic can be override to change the functionality.
		*
		* @param[currentTile] node: The first node used in the hurstics distance calulations;
		* @param[currentTile] othernode: The second node used hurstics distance calulations;
		*
		* @return the hurstics distance between the nodes.
		*/
		virtual float Heuristic(unsigned int node, unsigned int othernode);

	private:
		std::stack<unsigned int> m_currentPath = std::stack<unsigned int>();
		glm::vec3 m_currentTileTargetLoation = glm::vec3();
		glm::vec3 m_endTargetLocation = glm::vec3();
		glm::vec3 m_startTargetLocation = glm::vec3();

		bool m_finishedMakingPath = false;
	};
	
	/**
	* @brief parses a file or string of json data into a navmesh (do note for files the whole file has to be loaded and stored in memory first which can be demanding)
	*/
	class NavigationSpatialParser
	{
	public:
		static bool LoadFile(const std::string& file);
		static bool LoadString(const std::string& string);

		static bool m_s_ClearContainerBeforeAddingToIt;
		static bool m_s_forceNeighbourChecks;


	private:
		static bool ParseString(const std::string& text, nlohmann::json* out);
		static bool ParseJson(const nlohmann::json& rootObject);

		static bool ValidateObject(const nlohmann::json& subObject);
	};
}
}