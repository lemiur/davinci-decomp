#ifndef ITRIGGERACTIVATEDVC_H
#define ITRIGGERACTIVATEDVC_H
#include "ITriggerActivate.h"
#include "StdIDString.h"
class ICharacterDaVinci;
class IPickupDaVinci;
#include "Types_Instance.h"
#define DVC_TRIGGER_SCRIPT(Type, Parent) \
	ENTITY_RTTI(Type, Parent) \
	virtual TScriptDef* GetScriptDef(); \
	virtual unsigned int GetScriptSize(); \
	virtual const char* GetScriptName() const;

class TPickupSelectionHelper
{
public:
	TTypeInfoPrim m_pickupClass;
	unsigned int m_entityId;
	TPickupSelectionHelper();
	bool IsSame(IPickupDaVinci* pickup) const;
	void Clear();
	void Prop_Serialize(TScriptDef* scriptDef);
};
class IGivePickupTrigger : public IEntity
{
public:
	DVC_TRIGGER_SCRIPT(IGivePickupTrigger, IEntity)
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	TPickupSelectionHelper m_pickupSelector; // +0x1e0
	IGivePickupTrigger();
};


class ITriggerActivateDVC : public ITriggerActivate
{
public:
	DVC_TRIGGER_SCRIPT(ITriggerActivateDVC, ITriggerActivate) // NONMATCHING: IsTypeOf inlines the parent chain beyond the recorded two levels
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void PostRender(const TGRenderParams&);
	virtual void Start(ICharacter* pCharacter);
	virtual bool CanApplyTo(ICharacter* character);
	virtual void Completed();
	virtual void Execute(ICharacter* pCharacter);
	virtual void OnItemUsed(IPickupDaVinci*);
	virtual void DoTrigger();
	bool m_useFacingAngle; // +0x400
	TArray<IObject*> m_RobertTriggerList; // +0x404
	TArray<IObject*> m_SophieTriggerList; // +0x410
	TArray<IObject*> m_BothTriggerList; // +0x41c
	IObject* m_triggerOnFail; // +0x428
	bool m_playerHasItem; // +0x42c
	bool m_DisableWhenEnemyIsAlerted; // +0x42d
	bool m_EnableDebuggingInfo; // +0x42e
	float m_TriggeredBothRadius; // +0x430
	class TUseItemTrigger
	{
	public:
		bool m_destroyItemWhenUsed;
		TPickupSelectionHelper m_pickupSelector;
		IObject* m_triggerWhenUsed;
		void Prop_Serialize(TScriptDef* scriptDef);













		TUseItemTrigger() : m_destroyItemWhenUsed(true), m_triggerWhenUsed(0) { }
	};

	TArray<TUseItemTrigger> m_useItemList; // +0x434
	TInteractionDialogHelper m_interactionDialog; // +0x440
	ICharacterDaVinci* m_activatingCharacter; // +0x454
	TIDString m_headerTextTag; // +0x458
	TIDString m_actionTextTag; // +0x45c
	bool m_checkForItemInTrigger; // +0x460
	TPickupSelectionHelper m_pickupSelector; // +0x464
	bool m_destroyItemWhenUsed; // +0x46c
	bool GetPromptInfo(TIDString& headerTag, TIDString& actionPromptTag, ICharacterDaVinci* character);
	bool ItemUsedWithinBound(IPickupDaVinci* pickup, bool playFailure);
	bool HandItemUsedWithinBound();
	ITriggerActivateDVC();
};









class ITriggerActivateLadder : public ITriggerActivateDVC
{
public:
	DVC_TRIGGER_SCRIPT(ITriggerActivateLadder, ITriggerActivateDVC) // NONMATCHING: IsTypeOf inlines the parent chain beyond the recorded two levels
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void Ghost();
	virtual void Tick(const TGTickParams& params);
	virtual void Execute(ICharacter* pCharacter);
	int m_ladderState; // +0x470
	float m_fadeOutTime; // +0x474
	float m_fadeInTime; // +0x478
	float m_fadeWaitTime; // +0x47c
	float m_fadeTimer; // +0x480
	IObject* m_pFadeOutTrigger; // +0x484
	IObject* m_pFadeInTrigger; // +0x488
	bool m_bGhostWhenDone; // +0x48c
	ITriggerActivateLadder();
};


















class IPentagramTriggerSwitch : public IEntity
{
public:
	DVC_TRIGGER_SCRIPT(IPentagramTriggerSwitch, IEntity)
	virtual void Prop_Serialize();
	virtual void Trigger();
	bool m_on; // +0x1e0
	TArray<IObject*> m_onTriggers; // +0x1e4
	TArray<IObject*> m_offTriggers; // +0x1f0
	TArray<IObject*> m_connection1Triggers; // +0x1fc
	TArray<IObject*> m_connection2Triggers; // +0x208
	TArray<IObject*> m_disconnection1Triggers; // +0x214
	TArray<IObject*> m_disconnection2Triggers; // +0x220
	IPentagramTriggerSwitch* m_connection1; // +0x22c
	IPentagramTriggerSwitch* m_connection2; // +0x230
	IObject* m_triggerWhenCompleted; // +0x234
	void TurnOff(IPentagramTriggerSwitch*);
	void TurnOn(IPentagramTriggerSwitch*);
	int Test(TArray<IPentagramTriggerSwitch*>& tested, int count);
	IPentagramTriggerSwitch();
};









enum TSwitchIndex { SWITCH_TopLeft, SWITCH_TopRight, SWITCH_BottomLeft, SWITCH_BottomRight };


class IStatic;
class ILightSwitchPuzzleController;
class ILightSwitchPuzzle : public IEntity
{
public:
	DVC_TRIGGER_SCRIPT(ILightSwitchPuzzle, IEntity)
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	IStatic* m_litSwitch; // +0x1e0
	IStatic* m_unlitSwitch; // +0x1e4
	TSwitchIndex m_index;
	ILightSwitchPuzzleController* m_puzzle; // +0x1ec
	ILightSwitchPuzzle();
	void SetPuzzle(ILightSwitchPuzzleController* puzzle, TSwitchIndex index)
	{
		m_puzzle = puzzle;
		m_index = index;
	}
};



class ILightSwitchPuzzleController : public IEntity
{
public:
	DVC_TRIGGER_SCRIPT(ILightSwitchPuzzleController, IEntity)
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TArray<IObject*> m_triggerWhenSolved; // +0x1e0
	ILightSwitchPuzzle* m_switches[4]; // +0x1ec
	void OnSwitch(TSwitchIndex index);
	ILightSwitchPuzzleController();
};
#endif
