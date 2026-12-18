#ifndef IFILTERORDERCOUNTER_H
#define IFILTERORDERCOUNTER_H
#include "ITrigger.h"



class IFilterOrderCounter : public ITrigger
{
public:
	ENTITY_RTTI(IFilterOrderCounter, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	virtual void UnTrigger();
	int m_Counter; // +0x250
	IFilterOrderCounter();
};

#endif // IFILTERORDERCOUNTER_H
