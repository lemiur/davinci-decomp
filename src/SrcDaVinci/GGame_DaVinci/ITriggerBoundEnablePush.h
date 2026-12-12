#ifndef ITRIGGERBOUNDENABLEPUSH_H
#define ITRIGGERBOUNDENABLEPUSH_H
#include "ITrigger.h"


class ITriggerBoundEnablePush : public ITriggerBound
{
public:
	ENTITY_RTTI(ITriggerBoundEnablePush, ITriggerBound) // NONMATCHING: IsTypeOf inlines the parent chain beyond the recorded two levels
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	bool m_bEnablePushOnEnter; // +0x290
	bool m_bEnablePushOnExit; // +0x291
	ITriggerBoundEnablePush();
};

#endif
