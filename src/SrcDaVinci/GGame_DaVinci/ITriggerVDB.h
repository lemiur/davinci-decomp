#ifndef ITRIGGERVDB_H
#define ITRIGGERVDB_H
#include "ITrigger.h"


class ITriggerVDB : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerVDB, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
};

#endif
