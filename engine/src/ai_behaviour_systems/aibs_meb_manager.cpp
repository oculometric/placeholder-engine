
#include <ai_behaviour_system.h>

PEngine::AI::MEBManagerNode::MEBManagerNode()
{
}

PEngine::AI::MEBManagerNode::~MEBManagerNode()
{
    OnUninitialized();
}


bool PEngine::AI::MEBManagerAgent::IsManagerUnderAgent(std::shared_ptr<MEBManagerNode> manager)
{
    for (size_t i = 0; i < m_managers.size(); i++)
    {
        if (m_managers[i].get() == manager.get())
        {
            return true;
        }
    }

    return false;
}

std::shared_ptr<PEngine::AI::MEBManagerNode> PEngine::AI::MEBManagerAgent::GetManagerByIndex(unsigned int index)
{
    if (index < m_managers.size()) { return nullptr; }
    return m_managers[index];
}

unsigned int PEngine::AI::MEBManagerAgent::GetIndexOfManager(std::shared_ptr<MEBManagerNode> manager)
{
    for (size_t i = 0; i < m_managers.size(); i++)
    {
        if (m_managers[i].get() == manager.get())
        {
            return (unsigned int)i;
        }
    }

    return -1;
}

unsigned int PEngine::AI::MEBManagerAgent::GetManagerCount()
{
    return (unsigned int)m_managers.size();
}


int PEngine::AI::MEBManagerAgent::AddChainScopeStart()
{
    m_startedChainScope = true;
    m_endedChainScope = false;

    m_chainScopeIndex = m_chainScopeIndex + 1;
    return m_chainScopeIndex;
}

int PEngine::AI::MEBManagerAgent::AddChainScopeEnd()
{
    m_startedChainScope = false;
    m_endedChainScope = true;

    m_chainScopeIndex = m_chainScopeIndex - 1;
    return m_chainScopeIndex;
}

int PEngine::AI::MEBManagerAgent::AddEvaluationScopeStart()
{
    m_evalScopeStartPoint = (unsigned int)m_managers.size();

    m_chainScopeIndex = m_chainScopeIndex +1;
    return m_chainScopeIndex;
}

int PEngine::AI::MEBManagerAgent::AddEvaluationScopeEnd()
{
    m_evalScopeEndPoint = (unsigned int)m_managers.size();

    m_chainScopeIndex = m_chainScopeIndex -1;
    return m_chainScopeIndex;
}

int PEngine::AI::MEBManagerAgent::AddEvaluationSubSectionScopeStart(unsigned int subSecId)
{
    if (m_evalSubSectionScopes.count(subSecId) == 0)
    {
        m_evalSubSectionScopes[subSecId] = std::vector<unsigned int>();
        m_evalSubSectionScopes[subSecId].resize(2);
    }

    m_evalSubSectionScopes[subSecId][0] = (unsigned int)m_managers.size();

    return m_chainScopeIndex + 1;
}

int PEngine::AI::MEBManagerAgent::AddEvaluationSubSectionScopeEnd(unsigned int subSecId)
{
    if (m_evalSubSectionScopes.count(subSecId) == 0)
    {
        m_evalSubSectionScopes[subSecId] = std::vector<unsigned int>();
        m_evalSubSectionScopes[subSecId].resize(2);
    }

    m_evalSubSectionScopes[subSecId][1] = (unsigned int)m_managers.size();

    return m_chainScopeIndex;
}


unsigned int PEngine::AI::MEBManagerAgent::AddManager(std::shared_ptr<MEBManagerNode> node)
{
    if (m_chainScopeIndex > 0) { node->m_chainState = MEBManagerNodeChainState::MEBMNCSChainMiddle; }
    if (m_startedChainScope == true) { node->m_chainState = MEBManagerNodeChainState::MEBMNCSChainStart; }
    if (m_endedChainScope == true && m_managers[m_managers.size() -1]->m_chainState != MEBManagerNodeChainState::MEBMNCSNone) { node->m_chainState = MEBManagerNodeChainState::MEBMNCSChainEnd; }

    node->InitLoad(this);
    m_managers.push_back(node);

    return (unsigned int)(m_managers.size() - 1);
}

unsigned int PEngine::AI::MEBManagerAgent::AddEvalManager(std::shared_ptr<MEBManagerNode> node)
{
    AddManager(node);

    node->SetEvaluationScope(m_evalScopeStartPoint, m_evalScopeEndPoint);

    return (unsigned int)(m_managers.size() - 1);
}

unsigned int PEngine::AI::MEBManagerAgent::AddEvalManagerWintSubSec(std::shared_ptr<MEBManagerNode> node, unsigned int subSecId)
{
    AddManager(node);

    node->SetEvaluationScope(m_evalSubSectionScopes[subSecId][0], m_evalSubSectionScopes[subSecId][1]);

    return (unsigned int)(m_managers.size() - 1);
}


void PEngine::AI::MEBManagerAgent::Evaluate(unsigned int index, float delta)
{
    if (m_canEval == false) { return; }

    m_managers[index]->ResetMoveState();

    m_managers[index]->EvaluationStart(index, delta);
    m_managers[index]->EvaluationEnd(index, delta);
}

void PEngine::AI::MEBManagerAgent::Execute(int index, float delta)
{
    if (m_canExec == false) { return; }

    m_managers[index]->AssessMoveResponce();

    if (m_managers[index]->IsAllowedToExecute() == true)
    {
        m_managers[index]->OnUpdate(delta, index);
    }
}


void PEngine::AI::MEBManagerAgent::Update(float deltatime)
{
    for (int i = 0; i < m_managers.size(); i++)
    {
        Evaluate(i, deltatime);
    }

    for (int i = 0; i < m_managers.size(); i++)
    {
        Execute(i, deltatime);
    }
}



void PEngine::AI::MEBManagerNode::InitLoad(MEBManagerAgent* agent)
{
	m_agent = agent;
    OnInitialized();
}


void PEngine::AI::MEBManagerNode::BlockMoveToExecutionForCycle()
{
	m_runInExecutionStage = false;
}

void PEngine::AI::MEBManagerNode::ResetMoveState()
{
	m_runInExecutionStage = true;
}


void PEngine::AI::MEBManagerNode::AssessMoveResponce()
{
    if (m_runInExecutionStage == true && m_lastAssessmentOfActiveness == false)
    {
        OnStart();
    }

    if (m_runInExecutionStage == false && m_lastAssessmentOfActiveness == true)
    {
        OnEnd();
    }

    m_lastAssessmentOfActiveness = m_runInExecutionStage;
}

bool PEngine::AI::MEBManagerNode::IsAllowedToExecute()
{
    return m_runInExecutionStage;
}


void PEngine::AI::MEBManagerNode::SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys)
{
}


void PEngine::AI::MEBManagerNode::EvaluationStart(unsigned int index, float delta)
{
}

void PEngine::AI::MEBManagerNode::EvaluationEnd(unsigned int index, float delta)
{
}

void PEngine::AI::MEBManagerNode::SetEvaluationScope(unsigned int start, unsigned int end)
{
}


void PEngine::AI::MEBManagerNode::OnUpdate(float delta, unsigned int index)
{
}

void PEngine::AI::MEBManagerNode::OnInitialized()
{
}

inline void PEngine::AI::MEBManagerNode::OnUninitialized()
{
}


void PEngine::AI::MEBManagerNode::OnStart()
{
}

void PEngine::AI::MEBManagerNode::OnEnd()
{
}
