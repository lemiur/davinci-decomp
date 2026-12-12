#ifndef ITRIGGER_H
#define ITRIGGER_H
#include "IEntity.h"
class IMesh;
class TTriggerGroup
{
public:
	bool m_bCharacters; // +0x0
	bool m_bPickups; // +0x1
	bool m_bPlayer; // +0x2
	bool m_bDamage; // +0x3
	TArray<IObject*> m_dSpecificObjects; // +0x4
	void Prop_Serialize(TScriptDef* pScriptDef);

	TTriggerGroup()
	{
		m_bCharacters = false;
		m_bPickups = false;
		m_bPlayer = true;
		m_bDamage = false;
	}
};



























































class ITrigger : public IEntity
{
public:
	ENTITY_RTTI(ITrigger, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITrigger();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual bool SerializeSaveGame(TArchive& aArchive);






















	virtual bool Ser_RequiresSave() { return true; }
	virtual bool ShouldObjectRespondToTrigger();
	virtual bool CanObjectCauseTrigger(IObject*);


	virtual const TTriggerGroup& TriggeredBy() const { return m_triggeredBy; }
	virtual bool CanTrigger() const;



	virtual void WaitTriggerDelayEnded() { }
	virtual void CallStatus(bool);
	virtual void UnTriggerObject(IObject* pObj);
	virtual void TriggerObject(IObject* pObj);
	virtual bool HandleSequentialTrigger(TArray<IObject*>& dList);
	virtual bool HandleRandomTrigger(TArray<IObject*>& dList);
	virtual bool HandlePingPongTrigger(TArray<IObject*>& dList);
	virtual bool HandleSporadicTrigger(TArray<IObject*>& dList);
	virtual bool HandleConstantTrigger(TArray<IObject*>& dList);
	virtual bool HandleStandardTrigger(TArray<IObject*>& dList);
	virtual void HandleSequentialUnTrigger(TArray<IObject*>& dList);
	virtual void HandleRandomUnTrigger(TArray<IObject*>& dList);
	virtual void HandlePingPongUnTrigger(TArray<IObject*>& dList);
	virtual void HandleSporadicUnTrigger(TArray<IObject*>& dList);
	virtual void HandleConstantUnTrigger(TArray<IObject*>& dList);
	virtual void HandleStandardUnTrigger(TArray<IObject*>& dList);
	virtual void HandleEditorGrouping();
	TArray<IObject*> dTriggerInstance; // +0x1e0
	TArray<IObject*>* m_pTriggerList; // +0x1ec
	bool m_triggerOnlyOnce; // +0x1f0
	bool m_allowRepeatedSources; // +0x1f1
	unsigned int m_TriggerBehavior; // +0x1f4
	unsigned int m_TriggerAction; // +0x1f8
	float m_MaxInterval; // +0x1fc
	float m_MinInterval; // +0x200
	TTriggerGroup m_triggeredBy; // +0x204
	bool m_hasBeenTriggered; // +0x214
	TTriggerGroup saveGroup; // +0x218
	float m_Time; // +0x228
	float m_Elapsed; // +0x22c
	float m_waitTriggerDelay; // +0x230
	float m_MinTime; // +0x234
	bool m_bTimedTriggerActive; // +0x238
	bool m_bUnTrigger; // +0x239
	int m_numAttachedObjects; // +0x23c
	int m_curAttachedObject; // +0x240
	bool m_reverse; // +0x244
	float m_triggerDelay; // +0x248
	int m_nDamageAmount; // +0x24c
	static void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	void RemoveFromTriggeredByList(IObject* pObject);
	void AddToTriggeredByList(IObject* pObject);
	ITrigger();
};

















class ITriggerMulti : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerMulti, ITrigger)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual ~ITriggerMulti() { } // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
	virtual const char* GetScriptName() const;
	virtual void Trigger();
};














class ITriggerBound : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerBound, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITriggerBound();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	virtual bool CanObjectCauseTrigger(IObject* pObject);
	virtual void WaitTriggerDelayEnded();
	virtual float GetPointInBoundWeight(const TVector& point);
	virtual TVector GetPointInBound();
	virtual void HandleTouch(IObject* pObject);
	virtual const char* GetIconName();
	virtual void CreateBounds();
	virtual bool InBound(const TVector& point) const;
	virtual TVector GetRandomPointInBound() const;
	float m_radius; // +0x250
	float m_height; // +0x254
	float m_width; // +0x258
	float m_length; // +0x25c
	TVector m_boundOffset; // +0x260
	bool m_triggerUponExit; // +0x270
	bool m_untriggerUponExit; // +0x271
	unsigned int m_boundType; // +0x274
	unsigned int m_testAgainst; // +0x278
	bool m_bRetestAfterWait; // +0x27c
	bool m_NoTriggerWhenOccupied; // +0x27d
	int m_OccupantId; // +0x280
	ITriggerBound();
};


































































class IFilterCounter : public ITrigger
{
public:
	ENTITY_RTTI(IFilterCounter, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IFilterCounter();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool SerializeSaveGame(TArchive& aArchive);
	int filterCounter; // +0x250
	TArray<int> dListTriggeredBy; // +0x254
	bool m_bLogCount; // +0x260
	bool m_bNumericMode; // +0x261
	IFilterCounter();
};

class TCinematicTriggerData
{
public:
	IObject* m_pObject; // +0x0
	TArray<IObject*> m_dObject; // +0x4
	int m_nTriggerFlags; // +0x10
	TString m_strCinematic; // +0x14
	float m_fCineStartTime; // +0x18
	float m_fCineTimeScale; // +0x1c
	bool m_bStartAtFirstEventTime; // +0x20
	bool m_bLoop; // +0x21
	void Prop_Serialize(TScriptDef* pScriptDef);
	TCinematicTriggerData();
};


















































































































class ITriggerCinematics : public IEntity
{
public:
	ENTITY_RTTI(ITriggerCinematics, IEntity)
	virtual void Serialize(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITriggerCinematics();
	virtual void Trigger();
	TArray<TCinematicTriggerData> m_dData; // +0x1e0
	void DoTrigger(const TCinematicTriggerData& aData, int nObjectIndex);
	ITriggerCinematics();
};






























































class ITriggerShadowCaster : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerShadowCaster, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	virtual void UnTrigger();
	TArray<ICharacter*> m_dCharacterList; // +0x250
	TArray<IMesh*> m_dMeshList; // +0x25c
	TArray<IObject*> m_dObjectList; // +0x268
	ITriggerShadowCaster();
};

#endif
