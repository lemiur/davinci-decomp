#ifndef ITRIGGERHEALTH_H
#define ITRIGGERHEALTH_H
#include "IEntity.h"
class ICharacterDaVinci;


class ITriggerHealth : public IEntity
{
public:
	ENTITY_RTTI(ITriggerHealth, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	bool m_player; // +0x1e0
	ICharacterDaVinci* m_character; // +0x1e4
	float m_amount; // +0x1e8
	ITriggerHealth();
};

#endif
