#include "IDoorOpener.h"
#include "InstanceManager.h"














IMPLEMENT_OBJECT(IDoorOpener, ITrigger)


















IDoorOpener::IDoorOpener() // NONMATCHING: needs TGUnlocker constructors in GUnlocker.h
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

// UNWRITTEN: void IDoorOpener::Prop_Serialize()
// {
//   char* pDesc[4];


























// }

// UNWRITTEN: unsigned char IDoorOpener::Init()
// {
//   int i;



















// }

// UNWRITTEN: unsigned char IDoorOpener::LockedInDirection(const TVector& dir, ICharacter* pChar)
// {
//   unsigned char bInside;
//   TGUnlocker* pUnlocker;


























// }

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

// UNWRITTEN: void IDoorOpener::Trigger()
// {
//   ICharacter* pPlayer;
//   IPickup* pKey;






























// }


// UNWRITTEN: void IDoorOpener::UnTrigger()
// {
















// }









// UNWRITTEN: void IDoorOpener::TriggerObject(IObject* pObj)
// {
//   IDoor* pDoor;
//   IObject* pLastCharToUse;







// }
