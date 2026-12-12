#ifndef IGROUPENTITY_H
#define IGROUPENTITY_H

#include "IEntity.h"
class IGroupEntity : public IEntity
{
public:
	PROPERTY_RTTI(IGroupEntity, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IGroupEntity();
	virtual void Tick_PreProcess();
	virtual void Tick_PostProcess();
	virtual void UpdateLastPosition();
	TMatrix4 m_tmLastPosition;
	TVector m_vMovement;
	TVector m_vMovementNorm;
	bool m_bPositionDirty;
	IGroupEntity();
};

#endif
