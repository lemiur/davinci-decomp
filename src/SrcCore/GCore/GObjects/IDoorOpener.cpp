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

bool IDoorOpener::LockedInDirection(const TVector& dir, ICharacter* pChar)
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
		return pChar->Inventory()->CanUnlock(pUnlocker->m_unlockedBy) == 0;

	return pChar->Inventory()->FindKey(pUnlocker->m_strKey) == 0;
}

void IDoorOpener::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
{
	ITrigger::GetAsTarget(aProspect, pTriggerer, aTransform);

	// The closed doors this opener triggers, and their controls.

	TArray<IObject*> dDoors;
	TArray<TDoorControl*> dDoorControls;

	ICharacter* pLastChar = rtti_cast<ICharacter>(const_cast<IObject*>(pTriggerer));

	if (!pLastChar->m_peekingTargets)
	{
		// Remember who is about to use the opener, for Trigger and UnTrigger.

		m_lastCharacterToUse = pLastChar ? pLastChar->GetID() : 0;
	}

	bool bValidDoor = false;

	for (int i = 0; i < dTriggerInstance.Length(); i++)
	{
		IObject* pDoor = 0;
		TDoorControl* pDoorControl = 0;

		if (IDoor* pIDoor = rtti_cast<IDoor>(dTriggerInstance[i]))
		{
			pDoor = pIDoor;
			pDoorControl = &pIDoor->control;
		}

		if (pDoor && pDoorControl->state == TDoorControl::DOOR_CLOSED)
		{
			dDoors.Add(pDoor);
			dDoorControls.Add(pDoorControl);
			bValidDoor = true;
		}
	}

	if (pLastChar && pLastChar != TGO::GetPlayer())
	{
		if (!m_triggeredBy.m_bCharacters || !m_bCanAIUse)
			return;
	}

	// An opener with no linked doors is a door of its own.
	if (dTriggerInstance.Length() == 0)
	{
		if (pLastChar && pLastChar->AI())
			return;

		aProspect.ptr.pObj = const_cast<IDoorOpener*>(this);


		if (m_lockModeIfNoLinkedDoors == 0)
		{
			s_lastHand = 2;
			aProspect.interaction = 5;
		}
		if (m_lockModeIfNoLinkedDoors == 1)
		{
			s_lastHand = 1;
			aProspect.interaction = 25;
		}
		if (m_lockModeIfNoLinkedDoors == 2)
		{
			s_lastHand = 0;
			aProspect.interaction = 26;
		}
		return;
	}

	if (!bValidDoor)
		return;

	if (int nDoors = dDoors.Length())
	{
		aProspect.type = 8;
		aProspect.ptr.pObj = const_cast<IDoorOpener*>(this);

		TVector vOpener = Mtx_GetWorld().rl;
		TVector vOpenerFacing = Mtx_GetAxis(2);
		TVector vPos = pTriggerer->Mtx_GetWorld().rl;
		TVector vTriggerer = pTriggerer->Mtx_GetWorld().rl;
		TVector vFacing = vOpener - vTriggerer;
		vFacing.y = 0.0f;

		// Find the door whose pivot is nearest the character.
		float minLenSq = 1.0e38f;
		TVector vNearestPivot = vFacing;
		for (int i = 0; i < nDoors; i++)
		{
			IObject* pDoor = dDoors[i];

			TVector vPivot;
			if (pDoor->m_pCinematics)
				vPivot = pDoor->Mtx_GetWorld() * pDoor->m_pCinematics->GetPivot();
			else
				vPivot = pDoor->Mtx_GetWorld().rl;

			float lenSq = (vPos - vPivot).LengthSquared();
			if (lenSq < minLenSq)
			{
				minLenSq = lenSq;
				vNearestPivot = vOpener - vPivot;
				vNearestPivot.y = 0.0f;
			}
		}

		// Which side of the opener the character stands on, and which side of the nearest door.
		bool inside;

		TVector vDiscriminant = Cross(vNearestPivot, TVector(0.0f, 1.0f, 0.0f));

		if (Dot(vOpenerFacing, vFacing) > 0.0f)
		{
			inside = true;
			if (nDoors > 1)
			{
				s_lastHand = 2;
				aProspect.interaction = 6;
			}
			else if (Dot(vFacing, vDiscriminant) > 0.0f)
			{
				aProspect.interaction = 7;
				s_lastHand = 1;
			}
			else
			{
				aProspect.interaction = 8;
				s_lastHand = 0;
			}
		}
		else
		{
			inside = false;
			if (nDoors > 1)
			{
				s_lastHand = 2;
				aProspect.interaction = 24;
			}
			else if (Dot(vFacing, vDiscriminant) > 0.0f)
			{

				aProspect.interaction = 7;
				s_lastHand = 1;
			}
			else
			{

				aProspect.interaction = 8;
				s_lastHand = 0;
			}
		}

		// A player the opener ignores gets the interactions of a character without the key.
		if (pLastChar == TGO::GetPlayer() && !m_triggeredBy.m_bPlayer)
		{
			switch (aProspect.interaction)
			{
			case 6:
			case 24:
				aProspect.interaction = 5;
				break;
			case 7:
			case 9:
				aProspect.interaction = 26;
				break;
			case 8:
			case 10:
				aProspect.interaction = 25;
				break;
			}
		}

		if (EnablerEnabled())
		{
			TGUnlocker* pUnlocker = inside ? &m_aUnlockerInside : &m_aUnlockerOutside;
			if (pUnlocker->IsLocked())
			{
				ICharacter* pChar = pLastChar;

				if (pChar)
				{
					IPickup* pKey;
					bool fUnlock;
					unsigned int lock = pUnlocker->m_unlockedBy;

					// Trigger uses the key that unlocks it.
					m_lastUnlockType = lock;

					if (pUnlocker->m_strKey.IsEmpty())
						fUnlock = (pKey = pChar->Inventory()->CanUnlock(lock)) != 0;
					else
						fUnlock = (pKey = pChar->Inventory()->FindKey(pUnlocker->m_strKey)) != 0;

					if (fUnlock)
					{
						if (pKey)
						{

							pKey->Event_UsedOnDoor();
						}

						// The character has the key: unlock both sides.



						m_aUnlockerInside.Unlock();
						m_aUnlockerOutside.Unlock();
					}
					else
					{
						if (nDoors > 1)
						{
							s_lastHand = 2;
							aProspect.interaction = 5;
						}
						else if (Dot(vFacing, vDiscriminant) > 0.0f)
						{
							s_lastHand = 1;
							aProspect.interaction = 26;
						}
						else
						{
							s_lastHand = 0;
							aProspect.interaction = 25;
						}

						if (pChar && pChar->AI())
						{
							aProspect.interaction = 0;
						}








					}
				}
			}
		}
		else
		{
			aProspect.ptr.pObj = 0;
			aProspect.interaction = 3;
		}
	}
}

void IDoorOpener::Trigger()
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
