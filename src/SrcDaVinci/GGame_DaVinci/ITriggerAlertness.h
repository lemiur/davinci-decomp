#ifndef ITRIGGERALERTNESS_H
#define ITRIGGERALERTNESS_H
#include "IEntity.h"


class ITriggerAlertness : public IEntity
{
public:
	ENTITY_RTTI(ITriggerAlertness, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITriggerAlertness();
	virtual void Trigger();
	virtual void UnTrigger();
	unsigned int m_DesiredAlertness; // +0x1e0
	TArray<ICharacter*> m_TargetCharacters; // +0x1e4
	ITriggerAlertness();
};

#endif
