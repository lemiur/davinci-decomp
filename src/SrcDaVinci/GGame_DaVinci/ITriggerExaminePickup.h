#ifndef ITRIGGEREXAMINEPICKUP_H
#define ITRIGGEREXAMINEPICKUP_H
#include "ITrigger.h"
#include "TGCoreInterface.h"

class ITriggerExaminePickup : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerExaminePickup, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	unsigned int m_pickupId; // +0x250
	bool m_triggerOnOpen; // +0x254
	ITriggerExaminePickup();
	static TScriptDef* GetClassScriptDef();
};

#endif
