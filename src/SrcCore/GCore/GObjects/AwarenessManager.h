#ifndef AWARENESSMANAGER_H
#define AWARENESSMANAGER_H

#include "StdDynArray.h"
#include "StdMathVector.h"

class ICharacter;
class TAI;
class TAIGlobalManager;

class TAIAwarenessManager
{
public:
	TAIAwarenessManager(TAI* ai);

	virtual void Tick(float deltaTime);
	virtual bool CharacterExcluded(ICharacter*, bool);
	TAI* m_pAI;
	TArray<unsigned int> m_dCharacters;
	TArray<unsigned int> m_dThreateningCharacters;
	TArray<ICharacter*> m_dCharacterPtrs;
	TArray<unsigned int> m_dEnemies;
	TArray<unsigned int> m_dFriends;
	TArray<unsigned int> m_dThreats;
	TArray<unsigned int> m_dDoorOpeners;
	TArray<int> m_dPathNodes;
	TArray<unsigned int> m_dOldEnemies;
	TVector m_lastPosition;
	float m_awarenessLoadBalanceTimer;
	float m_pathLoadBalanceTimer;
	float m_detailTargetLoadBalanceTimer;
	TVector m_lastPathNodeUpdatePosition;
	float m_ignorePlayerTimer;
	TAIGlobalManager* m_pGlobalManager;
	int m_globalManagerEnemyID;
};

#endif
