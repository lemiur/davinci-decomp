#ifndef ITRIGGERCHARACTERSWITCH_H
#define ITRIGGERCHARACTERSWITCH_H
#include "ITrigger.h"



class ITriggerCharacterSwitch : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerCharacterSwitch, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	virtual void UnTrigger();
	ITriggerCharacterSwitch();
};

#endif
