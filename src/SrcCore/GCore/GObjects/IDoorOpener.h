#ifndef IDOOROPENER_H
#define IDOOROPENER_H
#include "ITrigger.h"
#include "Types_Instance.h"
#include "StdIDString.h"
#include "GUnlocker.h"




class IDoorOpener : public ITrigger
{
public:
	ENTITY_RTTI(IDoorOpener, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IDoorOpener();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();



	virtual void Tick(const TGTickParams&) { m_aUnlockerInside.Tick(); m_aUnlockerOutside.Tick(); } // NONMATCHING: retail reloads m_isLocked for TGUnlocker::Tick's second test; ours keeps IsLocked's load in a1
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const;
	virtual void TriggerObject(IObject* pObj);
	virtual bool LockedInDirection(const TVector& dir, ICharacter* pChar);




	virtual bool CanAIUse() { return m_bCanAIUse; }
	mutable unsigned int m_lastUnlockType; // +0x250: set while a character targets the opener
	mutable unsigned int m_lastCharacterToUse; // +0x254: set while a character targets the opener
	unsigned int m_lockModeIfNoLinkedDoors; // +0x258
	float m_fRadius; // +0x25c
	mutable TGUnlocker m_aUnlockerInside; // +0x260
	mutable TGUnlocker m_aUnlockerOutside; // +0x274
	IObject* m_pTriggerWhenLocked; // +0x288
	IObject* m_pTriggerWhenOpened; // +0x28c
	IObject* m_pTriggerWhenUnlocked; // +0x290
	bool m_bUnlockWhenOpened; // +0x294
	bool m_bUnlockWhenTriggeredOpened; // +0x295
	bool m_bCanAIUse; // +0x296
	TSound m_lockedSound; // +0x298
	TString m_strTypeSuccess; // +0x2f8
	TString m_strLineTagSuccess; // +0x2fc
	TString m_strTypeFailure; // +0x300
	TString m_strLineTagFailure; // +0x304
	TIDString m_headerTextTag; // +0x308
	IDoorOpener();
	static TScriptDef* GetClassScriptDef();
	static bool s_bNoUnlock; // set while a character's use triggers the opener
	static int s_lastHand; // the hand the last door prospect asked for
};
#endif
