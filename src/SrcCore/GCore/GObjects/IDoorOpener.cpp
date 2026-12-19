#include "IDoorOpener.h"
#include "InstanceManager.h"
#include "IDoor.h"
#include "GO.h"
#include "ICharacter.h"
#include "CharacterInventory.h"
#include "IPickup.h"
#include "DialogueEngine.h"
#include "GCharTargetFinder.h"
#include "TCinematics.h"






IMPLEMENT_OBJECT(IDoorOpener, ITrigger)

bool IDoorOpener::s_bNoUnlock;
int IDoorOpener::s_lastHand;















IDoorOpener::IDoorOpener()
	: m_pTriggerWhenOpened(0), m_pTriggerWhenUnlocked(0)
{


	m_lastUnlockType = 0;
	m_lastCharacterToUse = 0;

	m_triggeredBy.m_bCharacters = true;

	managerFlags |= 0x20000;

	managerFlags |= 0x80;

	m_fRadius = 6.0f;

	m_bUnlockWhenOpened = false;
	m_bUnlockWhenTriggeredOpened = true;

	m_triggerOnlyOnce = false;
	m_pTriggerWhenLocked = 0;

	m_lockModeIfNoLinkedDoors = 0;
	m_bCanAIUse = true;


	m_strTypeFailure = "FAL";
}

IDoorOpener::~IDoorOpener()
{

}

void IDoorOpener::Prop_Serialize()
{
	ITrigger::Prop_Serialize();

	IDoorOpener::GetScriptDef()->_fl_Prop_AddGrp("Locking Props", m_aUnlockerInside, 2, __FILE__, __LINE__);
	IDoorOpener::GetScriptDef()->_fl_Prop_AddGrp("Lock Inside", m_aUnlockerInside, 0, __FILE__, __LINE__);
	IDoorOpener::GetScriptDef()->_fl_Prop_AddGrp("Lock Outside", m_aUnlockerOutside, 0, __FILE__, __LINE__);
	__s_IDoorOpenerScriptDef.Prop_AddInst("Trigger When Locked", m_pTriggerWhenLocked, 0);
	__s_IDoorOpenerScriptDef.Prop_AddInst("Trigger When Opened", m_pTriggerWhenOpened, 0);
	__s_IDoorOpenerScriptDef.Prop_AddInst("Trigger When Unlocked", m_pTriggerWhenUnlocked, 0);
	__s_IDoorOpenerScriptDef.Prop_AddBool("Unlock When Opened", m_bUnlockWhenOpened, 0);
	__s_IDoorOpenerScriptDef.Prop_AddBool("Unlock When Triggered Opened", m_bUnlockWhenTriggeredOpened, 0);
	__s_IDoorOpenerScriptDef.Prop_AddBool("Can AI Use?", m_bCanAIUse, 0);

	char* pDesc[] =
	{
		"Double Door",
		"Right Handed",
		"Left Handed",
		0
	};

	__s_IDoorOpenerScriptDef.Prop_AddDrp("Lock Mode If No Linked Doors", m_lockModeIfNoLinkedDoors, 0, pDesc);

	__s_IDoorOpenerScriptDef.Prop_AddStr("Type Tag Success", m_strTypeSuccess, 0);
	__s_IDoorOpenerScriptDef.Prop_AddStr("Line Tag Success", m_strLineTagSuccess, 0);
	__s_IDoorOpenerScriptDef.Prop_AddStr("Type Tag Failure", m_strTypeFailure, 0);
	__s_IDoorOpenerScriptDef.Prop_AddStr("Line Tag Failure", m_strLineTagFailure, 0);
	__s_IDoorOpenerScriptDef.Prop_AddIDStr("Heading Text Tag", m_headerTextTag, 0);
}

bool IDoorOpener::Init()
{
	if (!ITrigger::Init())
		return false;

	m_lockedSound.soundSource.ObstructionHF = 0.0f;
	m_lockedSound.soundSource.OcclusionHF = 0.0f;
	m_lockedSound.volume = 100.0f;
	m_lockedSound.range = 300.0f;


	m_lockedSound.Init(GetID());
	// Tell the doors the opener triggers that it opens them.
	for (int i = 0; i < dTriggerInstance.Length(); i++)
	{
		IDoor* pDoor = rtti_cast<IDoor>(dTriggerInstance[i]);

		if (pDoor)
			pDoor->m_doorOpener = GetID();
	}

	return true;
}

bool IDoorOpener::LockedInDirection(const TVector& dir, ICharacter* pChar) // NONMATCHING: retail keeps dir in s1 and pChar in s0, and IsLocked's test goes through int constants
{
	if (m_ghosted)
		return true;

	if (!EnablerEnabled())
		return true;

	if (pChar == TGO::GetPlayer())
	{
		if (!m_triggeredBy.m_bPlayer)
			return true;
	}
	else
	{
		if (!m_triggeredBy.m_bCharacters || !m_bCanAIUse)
			return true;
	}

	bool bInside = Dot(dir, Mtx_GetWorld().rz) > 0.0f;

	TGUnlocker* pUnlocker = bInside ? &m_aUnlockerInside : &m_aUnlockerOutside;

	if (!pUnlocker->IsLocked())
		return false;

	if (pUnlocker->m_strKey.IsEmpty())
		return !pChar->Inventory()->CanUnlock(pUnlocker->m_unlockedBy);

	return !pChar->Inventory()->FindKey(pUnlocker->m_strKey);
}

// UNWRITTEN: void IDoorOpener::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
// {
//   TArray dDoors;
//   TArray dDoorControls;
//   ICharacter* pLastChar;
//   unsigned char bValidDoor;
//   int i;
//   IObject* pDoor;
//   TDoorControl* pDoorControl;
//   IDoor* pIDoor;
//   int nDoors;
//   TVector vOpener;
//   TVector vOpenerFacing;
//   TVector vPos;
//   TVector vTriggerer;
//   TVector vFacing;
//   float minLenSq;
//   TVector vNearestPivot;
//   int i;
//   IObject* pDoor;
//   TVector vPivot;
//   float lenSq;
//   unsigned char inside;
//   TVector vDiscriminant;
//   TGUnlocker* pUnlocker;
//   ICharacter* pChar;
//   IPickup* pKey;
//   unsigned char fUnlock;
//   unsigned int lock;






























































































































































































































// }

void IDoorOpener::Trigger() // NONMATCHING: retail fills the jump after a negative unlock time with the store (TGUnlocker::Unlock); ours leaves a nop
{
	if ((!s_bNoUnlock && m_bUnlockWhenTriggeredOpened) || m_bUnlockWhenOpened)
	{
		m_aUnlockerInside.Unlock();
		m_aUnlockerOutside.Unlock();
	}

	if (s_bNoUnlock)
	{
		if (m_lastCharacterToUse == TGO::GetPlayer()->GetID())
		{

			if (!m_strTypeSuccess.IsEmpty())
			{
				TGO::Interface_DialogueEngine()->PlayDialog(TGO::GetPlayer(), m_strTypeSuccess, m_strLineTagSuccess, TString(), TString(), TString());
				m_strTypeSuccess = "";
			}


			ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
			IPickup* pKey = pPlayer->Inventory()->CanUnlock(m_lastUnlockType);
			if (pKey)
				pKey->Event_Used();
		}

		if (m_pTriggerWhenOpened)
			SendTrigger(m_pTriggerWhenOpened);
	}

	ITrigger::Trigger();

	m_lastUnlockType = 0;
	m_lastCharacterToUse = 0;
}


void IDoorOpener::UnTrigger()
{
	m_aUnlockerInside.Lock();
	m_aUnlockerOutside.Lock();

	if (m_pTriggerWhenLocked)
		SendTrigger(m_pTriggerWhenLocked);

	if (m_lastCharacterToUse == TGO::GetPlayer()->GetID())
	{
		m_lockedSound.Play(1, 1, 100.0f, 1.0f, false, 0);
		TGO::Interface_DialogueEngine()->PlayDialog(TGO::GetPlayer(), m_strTypeFailure, m_strLineTagFailure, TString(), TString(), TString());
	}

	ITrigger::UnTrigger();

	m_lastUnlockType = 0;
	m_lastCharacterToUse = 0;
}









void IDoorOpener::TriggerObject(IObject* pObj)
{
	IDoor* pDoor = rtti_cast<IDoor>(pObj);

	IObject* pLastCharToUse = TGO::GetObject(m_lastCharacterToUse);
	if (pDoor && pLastCharToUse)
	{
		pDoor->control.m_vLastAttemptedDoorOpenDirection = (Mtx_GetPosition() - pLastCharToUse->Mtx_GetPosition()).Normal();
	}

	ITrigger::TriggerObject(pObj);
}
