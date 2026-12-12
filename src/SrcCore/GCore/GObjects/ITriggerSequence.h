#ifndef ITRIGGERSEQUENCE_H
#define ITRIGGERSEQUENCE_H
#include "IEntity.h"
#include "GotoPt.h"











class TSequenceControllerItem : public TRTTI, public TControllerItemInterface<TSequenceControllerItem>
{
public:
	PROPERTY_RTTI(TSequenceControllerItem, TRTTI)
	TString m_CharacterName;
	TString m_sequenceName;
	TString m_AnimationName;
};

class TAnimationEvent
{
public:
	TSequenceController m_controller;
	short m_SkipTicks;
	float m_delay;
	int m_loopCount;
	float m_speedScale;
	float m_tweenTime;
	IObject* m_pTrigger;

	TAnimationEvent();
	void Prop_Serialize(TScriptDef* pScriptDef);
};




























class ITriggerSequence : public IEntity
{
public:
	ENTITY_RTTI(ITriggerSequence, IEntity)
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITriggerSequence();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	virtual void Unlock();
	virtual void InformLeavingSequence(const TScrSequence*);
	virtual void InformLoopedSequence(const TScrSequence*);
	bool m_bWaitingOnSequence; // +0x1e0
	TArray<TAnimationEvent> m_dAnimations; // +0x1e4
	TString m_untriggerSequenceName; // +0x1f0
	unsigned int m_mode; // +0x1f4
	int m_taskTick; // +0x1f8
	int m_loop; // +0x1fc
	int m_loopCount; // +0x200
	int m_animLoopCount; // +0x204
	float m_delay; // +0x208
	bool m_bActive; // +0x20c
	int m_animCount; // +0x210
	int m_lastAnimIndex; // +0x214
	TArray<int> m_dExecutedSequences; // +0x218
	bool m_blockedInput; // +0x224
	IObject* m_pTrigger; // +0x228
	bool m_bLog; // +0x22c
	IObject* m_pLaunchTarget; // +0x230
	bool m_bAutoWieldWeapon; // +0x234
	TTypeInfoPrim m_weaponClass; // +0x238
	bool m_bStopAnimsIfEnemy; // +0x23c
	IObject* m_pCharacter; // +0x240
	void SequenceCompleted();
	void PickNextSequence();
	void Finish();
	void ExecuteSequence(int index, bool bRepeat);
	ITriggerSequence();

	void ResetCycle()
	{
		m_animCount = -1;
		m_dExecutedSequences.Clear();
		m_animLoopCount = 0;
		m_lastAnimIndex = -1;
		m_delay = 0.0f;
	}
};

#endif
