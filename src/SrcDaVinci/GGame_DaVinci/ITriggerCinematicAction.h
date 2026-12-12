#ifndef ITRIGGERCINEMATICACTION_H
#define ITRIGGERCINEMATICACTION_H
#include "IEntity.h"
#include "InstanceManager.h"
class IDirector;
class TLightDescriptor;












class ITriggerCinematicAction : public IEntity
{
public:
	ENTITY_RTTI(ITriggerCinematicAction, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	float m_posOffsetX; // +0x1e0
	float m_posOffsetY; // +0x1e4
	float m_posOffsetZ; // +0x1e8
	float m_rotOffsetX; // +0x1ec
	float m_rotOffsetY; // +0x1f0
	float m_rotOffsetZ; // +0x1f4
	IDirector* m_pCine; // +0x1f8
	ITriggerCinematicAction();
};
class ICinematicAction : public IEntity
{
public:
	INSTANCE_RTTI(ICinematicAction, IEntity)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void Trigger(ITriggerCinematicAction* trigger);
	float m_timer; // +0x1e0
	bool m_bTriggered; // +0x1e4
	ITriggerCinematicAction* m_pAction; // +0x1e8
	TLightDescriptor* m_pLight1; // +0x1ec
	TLightDescriptor* m_pLight2; // +0x1f0
	TObjectLightingState* m_pLightState; // +0x1f4
	static inline IInstance* GetSingleton();
	ICinematicAction();
};

extern TScriptDefTemplate<ICinematicAction> __s_ICinematicActionScriptDef;

inline IInstance* ICinematicAction::GetSingleton()
{
	IInstance* pReturn = __s_ICinematicActionScriptDef.m_pInstanceDefault;
	return pReturn && (pReturn->managerFlags & MANAGER_SINGLETON) ? pReturn : 0;
}

#endif
