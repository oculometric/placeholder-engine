#pragma once

#include <glm/glm.hpp>
#include <component.h>
#include <entity.h>

#include <array>
#include <vector>
#include <stack>
#include <cmath>

#include "physics_components.h"
#include "logger.h"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 23/3/2026. Last updated 23/3/2026.                                    *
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

		//no copy
		NavigationSpatialNode& operator=(const NavigationSpatialNode& t) = delete;

		bool m_walkable = true;
		float m_cost = 0.0f;

		unsigned int m_currentIndex = false;
		std::vector<unsigned int> m_neighbours = std::vector<unsigned int>();

		std::vector<glm::vec3> m_fixures = std::vector<glm::vec3>();

		glm::vec3 GetMax();
		glm::vec3 GetMin();
		glm::vec3 GetCenter();
		glm::vec3 GetMinMaxCenter();

		std::array<NavigationSpatialNode, 8> CubedSubdivied();

	};

	/**
	* @brief cotains all the navmesh data fo the current scene
	*/
	class NavigationSpatialContainer
	{
	public:

		static unsigned int AddNode(NavigationSpatialNode node);
		static unsigned int AddNodeWithoutNeighbourChecks(NavigationSpatialNode node);

		static unsigned int RemoveNodeAtIndex();

		static NavigationSpatialNode* GetNodeSpanningLocation(glm::vec3 vector);
		static NavigationSpatialNode* GetNodeByIndex(unsigned int index);

	private:
		static std::vector<NavigationSpatialNode> m_nodes;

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
		* @brief the function that handles moving the manager towards a location.
		*
		* @param[currentTile] currentTile: The tile we are moving towards;
		* 
		* @return the location we are moving towards.
		*/
		virtual glm::vec3 MoveTowardsTile(unsigned int currentTile);

		/**
		* @brief if we are at the part of the current tile we need to be at then this needs to return true.
		*
		* @param[currentTile] currentTile: The title we are checking if we are at;
		*
		* @return have we reached the tile.
		*/
		virtual bool IsAtTile(unsigned int currentTile);

		virtual float Heuristic(unsigned int node, unsigned int othernode);

	private:
		std::stack<unsigned int> m_currentPath = std::stack<unsigned int>();
		glm::vec3 m_currentTileTargetLoation = glm::vec3();
		glm::vec3 m_endTargetLocation = glm::vec3();
		glm::vec3 m_startTargetLocation = glm::vec3();

		bool m_finishedMakingPath = false;
	};
}
}