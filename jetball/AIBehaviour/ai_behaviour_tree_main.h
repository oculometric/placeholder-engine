
#pragma once

#include <ai_behaviour_system.h>
#include <ai_base_behaviourtree_controlflow_nodes.h>

#include "ai_cond_entnearent.h"
#include "ai_cond_playerattacking.h"

#include "ai_leaf_dodge.h"
#include "ai_leaf_movetoent.h"


namespace game
{
namespace AI	
{
	std::shared_ptr<PEngine::AI::BehaviourTreeNode> GetMainBehaviourTree(unsigned int blackboardBallId, unsigned int blackboardPlayerId, unsigned int blackboardGoalEntId)
	{
		std::shared_ptr<PEngine::AI::BTN_BehaviourTreeNodeChildBearing> rootNode = std::make_shared<PEngine::AI::BTN_BehaviourTreeNodeChildBearing>(); //root
		{
			std::shared_ptr<PEngine::AI::BTN_BTNCB_Sequance> mainSequance = std::make_shared<PEngine::AI::BTN_BTNCB_Sequance>(); //root -> sequance
			rootNode->AddChild(mainSequance);
			{
				std::shared_ptr<PEngine::AI::BTN_BTNCB_DecoratorAlwaysSuccess> alwaysReturnGoodFromIf = std::make_shared<PEngine::AI::BTN_BTNCB_DecoratorAlwaysSuccess>(); //sequance -> Decorator:rAlwaysSuccess[c if]
				mainSequance->AddChild(alwaysReturnGoodFromIf);
				{
					std::shared_ptr<PEngine::AI::BTN_BTNCB_ChildConditional> targetNearBallIf = std::make_shared<PEngine::AI::BTN_BTNCB_ChildConditional>(); //Decorator -> c if
					alwaysReturnGoodFromIf->AddChild(targetNearBallIf);
					{
						std::shared_ptr<game::AI::BTN_cond_EntNearEnt> targetNearBallCondition = std::make_shared<game::AI::BTN_cond_EntNearEnt>(); //c if -> is target near ball (condition)
						targetNearBallCondition->m_successDistance = 3.0f;
						targetNearBallCondition->SetBlackboardData({ {"firstEnt", blackboardBallId}, {"secondEnt", blackboardPlayerId} });
						targetNearBallIf->AddChild(targetNearBallCondition);


						std::shared_ptr<game::AI::BTN_leaf_MoveToEnt> goToTrue = std::make_shared<game::AI::BTN_leaf_MoveToEnt>();  //c if -> crash into player at ball (true branch)
						goToTrue->SetBlackboardData({ {"ent", blackboardPlayerId } });
						targetNearBallIf->AddChild(goToTrue);
					}
				}


				std::shared_ptr<PEngine::AI::BTN_BTNCB_ChildConditional> targetComingInForAnAttackIf = std::make_shared<PEngine::AI::BTN_BTNCB_ChildConditional>(); //sequance -> c if
				mainSequance->AddChild(targetComingInForAnAttackIf);
				{
					std::shared_ptr<game::AI::BTN_cond_playerAttacking> targetNearUsCondition = std::make_shared<game::AI::BTN_cond_playerAttacking>(); //c if -> target near us (condition)
					targetNearUsCondition->m_successDistance = 3.0f;
					targetNearUsCondition->m_successAttackAngle = 0.1f;
					targetNearUsCondition->SetBlackboardData({ {"ent", blackboardPlayerId} });

					targetComingInForAnAttackIf->AddChild(targetNearUsCondition);


					std::shared_ptr<game::AI::BTN_leaf_Dodge> dodgeTrue = std::make_shared<game::AI::BTN_leaf_Dodge>(); //c if -> dodge (true branch)
					targetComingInForAnAttackIf->AddChild(dodgeTrue);

					std::shared_ptr<PEngine::AI::BTN_BTNCB_ChildConditional> isNearGoalIfFalse = std::make_shared<PEngine::AI::BTN_BTNCB_ChildConditional>(); //c if -> c if (false branch)
					targetComingInForAnAttackIf->AddChild(isNearGoalIfFalse);
					{
						std::shared_ptr<game::AI::BTN_cond_EntNearEnt> usNearGoalCondition = std::make_shared<game::AI::BTN_cond_EntNearEnt>(); //c if -> near goal (condition)
						usNearGoalCondition->m_successDistance = 3.0f;
						usNearGoalCondition->SetBlackboardData({ { "secondEnt", blackboardBallId} });
						isNearGoalIfFalse->AddChild(usNearGoalCondition);



						std::shared_ptr<game::AI::BTN_leaf_MoveToEnt> goToGoalTrue = std::make_shared<game::AI::BTN_leaf_MoveToEnt>();  //c if -> ranom move to goal (false branch)
						goToGoalTrue->SetBlackboardData({ {"ent", blackboardGoalEntId} });
						isNearGoalIfFalse->AddChild(goToGoalTrue);

						std::shared_ptr<game::AI::BTN_leaf_MoveToEnt> goToBallFlase = std::make_shared<game::AI::BTN_leaf_MoveToEnt>();  //c if -> ranom move to goal (false branch)
						goToBallFlase->SetBlackboardData({ {"ent", blackboardBallId} });
						isNearGoalIfFalse->AddChild(goToBallFlase);

					}
				}
			}
		}


		return rootNode;
	}
}
}