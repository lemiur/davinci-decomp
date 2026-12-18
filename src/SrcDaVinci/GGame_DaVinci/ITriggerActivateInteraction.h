#ifndef ITRIGGERACTIVATEINTERACTION_H
#define ITRIGGERACTIVATEINTERACTION_H
#include "ITriggerACtivateDVC.h"
class IInteractionComponent;
class TMeshProperties;
class IDirectorInteractive;


class ITriggerActivateInteraction : public ITriggerActivateDVC
{
public:
	DVC_TRIGGER_SCRIPT(ITriggerActivateInteraction, ITriggerActivateDVC) // NONMATCHING: IsTypeOf inlines the parent chain beyond the recorded two levels
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Ghost();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual void InitInLevel();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void Start(ICharacter* instigator);
	virtual bool CanApplyTo(ICharacter* character);
	virtual TString GetSequenceName();
	virtual void Execute(ICharacter* character);
	virtual void OnItemUsed(IPickupDaVinci* pickup);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	int m_scriptCounter; // +0x470
	bool m_disableEnemyAI; // +0x474
	bool m_rewinding; // +0x475
	bool m_ghostAfterComplete; // +0x476
	bool m_radialAlign; // +0x477
	int m_lastStoppedFrame; // +0x478
	TVector m_boundOffset; // +0x480
	TMatrix4 m_originalTM; // +0x490
	ICharacterDaVinci* m_rootRelActor; // +0x4d0
	class TActor
	{
	public:
		IObject* m_object;
		TString m_cineObjectName;
		void Prop_Serialize(TScriptDef* scriptDef);














		TActor() : m_object(0) { }
	};

	TArray<TActor> m_actors; // +0x4d4
	IMesh* m_interactionObject; // +0x4e0
	IObject* m_triggerWhenComplete; // +0x4e4
	IObject* m_triggerWhenExited; // +0x4e8
	TMeshProperties* m_meshProps; // +0x4ec
	TMatrix4 m_originalMeshTM; // +0x4f0
	IDirectorInteractive* m_interactionCine; // +0x530
	TArray<IInteractionComponent*> m_components; // +0x534
	bool m_locked; // +0x540
	TMatrix4 m_lockPosition; // +0x550
	void ScriptUpdate(int tick);
	void StartInteraction();
	void LockCinematicMeshOrigin();
	void OnStopped();
	void CompleteInteraction();
	void StopInteraction();
	void CancelInteraction(bool rewind);
	void UnlockPosition();
	void LockPosition();
	void DamageActors(ICharacterDaVinci* attacker, float damage);
	void EnableRootRel(ICharacterDaVinci* actor, bool enable);
	bool IsInteractionCinePlaying();
	ITriggerActivateInteraction();
};
class IInteractionComponent : public IEntity
{
public:
	DVC_TRIGGER_SCRIPT(IInteractionComponent, IEntity)
	IInteractionComponent();
	virtual void Setup(ITriggerActivateInteraction*) { }
	virtual void SetInterpolant(ITriggerActivateInteraction*, float) { }
};
class IInteractionComponent_LinkObject : public IInteractionComponent
{
public:
	DVC_TRIGGER_SCRIPT(IInteractionComponent_LinkObject, IInteractionComponent)
	virtual void Prop_Serialize();
	virtual void Setup(ITriggerActivateInteraction* interaction);
	virtual void SetInterpolant(ITriggerActivateInteraction* interaction, float);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TArray<IObject*> m_objects; // +0x1e0
	TArray<TMatrix4> m_relativeTransforms; // +0x1ec
	IInteractionComponent_LinkObject();
};


class IInteractionComponent_StatueHack : public IInteractionComponent
{
public:
	DVC_TRIGGER_SCRIPT(IInteractionComponent_StatueHack, IInteractionComponent)
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void InitInLevel();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	IObject* m_statue; // +0x1e0
	int m_offsetRotation; // +0x1e4
	TArray<IObject*> m_triggers; // +0x1e8
	void OnRotatedRight();
	void OnRotatedLeft();
	IInteractionComponent_StatueHack();
	void SendTriggers(bool unTrigger);
};


class IInteractionComponent_BridgeHack : public IInteractionComponent
{
public:
	DVC_TRIGGER_SCRIPT(IInteractionComponent_BridgeHack, IInteractionComponent)
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void SetInterpolant(ITriggerActivateInteraction*, float fraction);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	IObject* m_bridge; // +0x1e0
	TMatrix4 m_originalTransform; // +0x1f0
	float m_angularDistance; // +0x230
	IInteractionComponent_BridgeHack();
};

inline void IInteractionComponent_StatueHack::SendTriggers(bool unTrigger)
{
	for (int i = 0; i < m_triggers.Length(); ++i)
		SendTrigger(m_triggers[i], unTrigger);
}

#endif
