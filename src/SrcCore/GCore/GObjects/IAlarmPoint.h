#ifndef IALARMPOINT_H
#define IALARMPOINT_H
#include "IPoint.h"
#include "ITrigger.h"
class ICoverPoint;





























































































class IAITargetPoint : public IPoint
{
public:
	ENTITY_RTTI(IAITargetPoint, IPoint)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	unsigned int m_targetedByTeamFlags; // +0x1f0
	IAITargetPoint();
};





























class IAITrigger : public ITrigger
{
public:
	ENTITY_RTTI(IAITrigger, ITrigger)
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	ICharacter* m_pCharacter; // +0x250
	bool m_bToggleIgnoredByAI; // +0x254
	bool m_bToggleAIEnabled; // +0x255
	int m_setFavoriteCoverPointID; // +0x258
	ICoverPoint* m_pSetFavoriteCoverPoint; // +0x25c
	ICharacter* m_pAttackThisCharacter; // +0x260
	float m_LockOnTarget; // +0x264
	IAITrigger();
};

#endif
