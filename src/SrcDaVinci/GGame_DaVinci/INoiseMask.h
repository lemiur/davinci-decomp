#ifndef INOISEMASK_H
#define INOISEMASK_H
#include "IEntity.h"


















class INoiseMask : public IEntity
{
public:
	ENTITY_RTTI(INoiseMask, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	float m_NoiseRadius; // +0x1e0
	float m_NoiseSeverity; // +0x1e4
	INoiseMask();
};

#endif // INOISEMASK_H
