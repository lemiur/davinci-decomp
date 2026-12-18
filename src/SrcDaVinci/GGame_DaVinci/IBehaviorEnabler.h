#ifndef IBEHAVIORENABLER_H
#define IBEHAVIORENABLER_H
#include "ITrigger.h"
















class IBehaviorEnabler : public ITriggerBound
{
public:
	ENTITY_RTTI(IBehaviorEnabler, ITriggerBound)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	unsigned int m_behaviorFlags; // +0x290
	unsigned char m_behaviorOptions[7]; // +0x294
	IBehaviorEnabler();
};

#endif // IBEHAVIORENABLER_H
