
#include "logger.h"
#include "AIBehaviourSystem.h"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 2/3/2026. Last updated 16/3/2026.                                     *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

namespace PEngine
{
namespace AI
{


class IntEvalInteface
{
public:
    IntEvalInteface() {}
    virtual ~IntEvalInteface() = 0;

    virtual int ReturnIntForEvaluration() = 0;
};

IntEvalInteface::~IntEvalInteface() {}

/**
* @brief blocks all managers apart from the one that returned the highest value thougth IntEvalInteface.ReturnIntForEvaluration
*/
class MEB_MN_HighestEvalurator : public virtual MEBManagerNode
{
protected:
    virtual void SetEvaluationScope(unsigned int start, unsigned int end) override
    {
        m_startPointOfScope = start;
        m_endPointOfScope = end;
    }

    virtual void EvaluationStart(unsigned int index, float delta) override
    {
        unsigned int arrayLength = (m_endPointOfScope - m_startPointOfScope);


        int indexOfHighestRatedManagerSoFar = -1;
        int highestValueSoFar = INT_MIN;

        for (unsigned int i = 0; i < arrayLength; i++)  //loop thougth all mangagers in evaluration
        {
            try
            {
                std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);
                int testValue = ((IntEvalInteface*)otherManager.get())->ReturnIntForEvaluration();

                if (manager.IsAllowedToExecute() == true && testValue > highestValueSoFar) //finds one that returns the highest value
                {
                    highestValueSoFar = testValue;
                    indexOfHighestRatedManagerSoFar = i;
                }
            }
            catch (...)
            {
                LOG_ERROR("ERROR: HE_ES_TC==F: HighestEvalurator failed to eval item ("+ i +") for unkonw reasons possible because it is not using IntEvalInteface")
            }
        }

        for (unsigned int i = 0; i < arrayLength; i++) //blocks every manager that didnt return the highest value 
        {
            std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);

            if (i != indexOfHighestRatedManagerSoFar)
            {
                otherManager->BlockMoveToExecutionForCycle();
            }
        }
    }

    virtual void EvaluationEnd(unsigned int index, float delta) override
    {
        BlockMoveToExecutionForCycle()
    }

private:
    unsigned int m_startPointOfScope = 0;
    unsigned int m_endPointOfScope = 0;
};

/**
* @briefblocks all managers apart from the one that returned the lowest value thougth IntEvalInteface.ReturnIntForEvaluration
*/
class MEB_MN_LowestEvalurator : public virtual MEBManagerNode
{
protected:
    virtual void SetEvaluationScope(unsigned int start, unsigned int end) override
    {
        m_startPointOfScope = start;
        m_endPointOfScope = end;
    }

    virtual void EvaluationStart(unsigned int index, float delta) override
    {
        unsigned int arrayLength = (m_endPointOfScope - m_startPointOfScope);


        int indexOfLowestRatedManagerSoFar = -1;
        int lowestValueSoFar = INT_MIN;

        for (unsigned int i = 0; i < arrayLength; i++)  //loop thougth all mangagers in evaluration
        {
            try
            {
                std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);
                int testValue = ((IntEvalInteface*)otherManager.get())->ReturnIntForEvaluration();

                if (manager.IsAllowedToExecute() == true && testValue < lowestValueSoFar) //finds one that returns the highest value
                {
                    lowestValueSoFar = testValue;
                    indexOfLowestRatedManagerSoFar = i;
                }
            }
            catch (...)
            {
                LOG_ERROR("ERROR: LE_ES_TC==F: LowestEvalurator failed to eval item (" + i + ") for unkonw reasons possible because it is not using IntEvalInteface")
            }
        }

        for (unsigned int i = 0; i < arrayLength; i++) //blocks every manager that didnt return the highest value 
        {
            std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);

            if (i != indexOfHighestRatedManagerSoFar)
            {
                otherManager->BlockMoveToExecutionForCycle();
            }
        }
    }

    virtual void EvaluationEnd(unsigned int index, float delta) override
    {
        BlockMoveToExecutionForCycle()
    }

private:
    unsigned int m_startPointOfScope = 0;
    unsigned int m_endPointOfScope = 0;
};

/**
* @brief Only allows the first unblocked manager to pass evaluration
*/
class MEB_MN_FirstUnblocked : public virtual MEBManagerNode
{
protected:
    virtual void SetEvaluationScope(unsigned int start, unsigned int end) override
    {
        m_startPointOfScope = start;
        m_endPointOfScope = end;
    }

    virtual void EvaluationStart(unsigned int index, float delta) override
    {
        unsigned int arrayLength = (m_endPointOfScope - m_startPointOfScope);
        bool beginBlockingNow = false;

        for (unsigned int i = 0; i < arrayLength; i++)  //loop thougth all mangagers in evaluration
        {
            std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);

            if (beginBlockingNow == true)
            {
                otherManager->BlockMoveToExecutionForCycle();
            }
            else if (otherManager->IsAllowedToExecute() == true)
            {
                beginBlockingNow = true;
            }
        }
    }

    virtual void EvaluationEnd(unsigned int index, float delta) override
    {
        BlockMoveToExecutionForCycle()
    }

private:
    unsigned int m_startPointOfScope = 0;
    unsigned int m_endPointOfScope = 0;
};

/**
* @brief Only allows the last unblocked manager to pass evaluration
*/
class MEB_MN_LastUnblocked : public virtual MEBManagerNode
{
protected:
    virtual void SetEvaluationScope(unsigned int start, unsigned int end) override
    {
        m_startPointOfScope = start;
        m_endPointOfScope = end;
    }

    virtual void EvaluationStart(unsigned int index, float delta) override
    {
        unsigned int arrayLength = (m_endPointOfScope - m_startPointOfScope);
        bool beginBlockingNow = false;

        for (unsigned int i = arrayLength -1; i > 0; i--)  //loop thougth all mangagers in evaluration
        {
            std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);

            if (beginBlockingNow == true)
            {
                otherManager->BlockMoveToExecutionForCycle();
            }
            else if (otherManager->IsAllowedToExecute() == true)
            {
                beginBlockingNow = true;
            }
        }

    }

    virtual void EvaluationEnd(unsigned int index, float delta) override
    {
        BlockMoveToExecutionForCycle()
    }

private:
    unsigned int m_startPointOfScope = 0;
    unsigned int m_endPointOfScope = 0;
};

/**
* @brief stops a section of managers from being exacutable if any of the blackboard conditions passed to it are false
*/
class MEB_MN_BlackboardCondBlock : public virtual MEBManagerNode
{
protected:
    virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
    {
        for (const auto& pair : inputKeysAndBlackboardKeys)
        {
            m_blackboardIndexes.push_back(pair.second);
        }
    }

    virtual void SetEvaluationScope(unsigned int start, unsigned int end) override
    {
        m_startPointOfScope = start;
        m_endPointOfScope = end;
    }

    virtual void EvaluationStart(unsigned int index, float delta) override
    {
        BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<BlackbordBase>();
        bool blackboardChecksPassed = true;

        for (size_t i = 0; i < m_blackboardIndexes.size(); i++)
        {
            if ((bool)blackboard->GetVar(m_blackboardIndexes[i]) == false)
            {
                blackboardChecksPassed = false;
            }
        }

        if (blackboardChecksPassed == false)
        {
            unsigned int arrayLength = (m_endPointOfScope - m_startPointOfScope);
            for (unsigned int i = 0; i < arrayLength; i++)  //loop thougth all mangagers in evaluration
            {
                std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);
                otherManager->BlockMoveToExecutionForCycle();
            }
        }
    }

    virtual void EvaluationEnd(unsigned int index, float delta) override
    {
        BlockMoveToExecutionForCycle()
    }

private:
    unsigned int m_startPointOfScope = 0;
    unsigned int m_endPointOfScope = 0;

    std::vector<unsigned int> m_blackboardIndexes = std::vector<unsigned int>();
}

/**
* @brief stops a section of managers from being exacutable if any of the blackboard conditions passed to it are false
*/
class MEB_MN_Alternate : public virtual MEBManagerNode
{
protected:
    virtual void SetEvaluationScope(unsigned int start, unsigned int end) override
    {
        m_startPointOfScope = start;
        m_endPointOfScope = end;
    }

    virtual void EvaluationStart(unsigned int index, float delta) override
    {
        unsigned int arrayLength = (m_endPointOfScope - m_startPointOfScope);

        for (unsigned int i = 0; i < arrayLength; i++) //blocks every manager that didnt return the highest value 
        {
            std::shared_ptr<MEBManagerNode> otherManager = m_agent->GetManagerByIndex(m_startPointOfScope + i);

            if (i == m_exacutionIndex && otherManager->IsAllowedToExecute() == false)
            {
                m_exacutionIndex++;
            }

            if (i != m_exacutionIndex)
            {
                otherManager->BlockMoveToExecutionForCycle();
            }
        }

        m_exacutionIndex++;
    }

    virtual void EvaluationEnd(unsigned int index, float delta) override
    {
        BlockMoveToExecutionForCycle()
    }

private:
    unsigned int m_startPointOfScope = 0;
    unsigned int m_endPointOfScope = 0;

    unsigned int m_exacutionIndex = 0;
}

}
}