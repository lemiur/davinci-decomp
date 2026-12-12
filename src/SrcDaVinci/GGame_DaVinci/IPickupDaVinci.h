#ifndef IPICKUPDAVINCI_H
#define IPICKUPDAVINCI_H
#include "ITriggerACtivateDVC.h"
class TFXHandle;
class IPickupDaVinci; // Needs IMesh.h for its definition.

#define DVC_SCRIPT_METHODS \
	virtual TScriptDef* GetScriptDef(); \
	virtual unsigned int GetScriptSize(); \
	virtual const char* GetScriptName() const;














































































































class IPickupRespawnManager : public IEntity
{
public:
	INSTANCE_RTTI(IPickupRespawnManager, IEntity) DVC_SCRIPT_METHODS
	virtual void Tick(const TGTickParams& params);
	class TEntry
	{
	public:
		int m_pickupId;
		float m_respawnTimer;
	};
	TArray<TEntry> m_entries; // +0x1e0
	IPickupRespawnManager();
};

class IPickupCombinationListener : public IEntity
{
public:
	DVC_TRIGGER_SCRIPT(IPickupCombinationListener, IEntity)
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TPickupSelectionHelper m_pickup1; // +0x1e0
	TPickupSelectionHelper m_pickup2; // +0x1e8
	TArray<IObject*> m_triggerList; // +0x1f0
	IPickupCombinationListener();
};



class IPickupUseListener : public ITrigger
{
public:
	DVC_TRIGGER_SCRIPT(IPickupUseListener, ITrigger)
	virtual void Prop_Serialize();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TPickupSelectionHelper m_pickup; // +0x250
	bool m_destroyItemWhenUsed; // +0x258
	IPickupUseListener();
};





class IGlintManager : public IObject
{
public:
	INSTANCE_RTTI(IGlintManager, IObject) DVC_SCRIPT_METHODS
	virtual void Tick(const TGTickParams& params);
	class TGlint
	{
	public:
		float m_delay;
		TIDString m_fxId;
		TFXHandle* m_fx;
		TArray<IPickupDaVinci*> m_pickups;
		TArray<IPickupDaVinci*> m_renderables;
	};

	TArray<TGlint> m_glints; // +0x1d0
	void AddGlint(IPickupDaVinci* pickup, const TIDString& glintId);
	IGlintManager();
};
#undef DVC_SCRIPT_METHODS
#endif
