#ifndef IWALLSPLATTRIGGERBOUND_H
#define IWALLSPLATTRIGGERBOUND_H
#include "ITrigger.h"



class IWallsplatTriggerBound : public ITriggerBound
{
public:
	ENTITY_RTTI(IWallsplatTriggerBound, ITriggerBound) // NONMATCHING: IsTypeOf inlines the parent chain beyond the recorded two levels
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	void Event_WallSplat();
	IWallsplatTriggerBound();
};

#endif
