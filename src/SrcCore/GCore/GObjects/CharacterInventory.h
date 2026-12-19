#ifndef CHARACTERINVENTORY_H
#define CHARACTERINVENTORY_H
#include "StdDynArray.h"

class ICharacter;
class IObject;
class IPickup;
class ITriggerActivate;
class TArchive;
class TIDString;
class TScrSequence;

// The virtuals and the layout up to the held item are declared; the rest of the layout is not yet.
class TCharacterInventory
{
public:
	virtual ~TCharacterInventory();
	virtual void SetOwner(ICharacter* pOwner);
	virtual void Tick(float elapsed);
	virtual void Grab(IPickup* pItem, bool bImmediate);
	virtual void Equip(IPickup* pItem, bool bImmediate);
	virtual void Wear(IPickup* pItem, bool bImmediate);
	virtual void Pack(IPickup* pItem, int slot);
	virtual void Drop(IPickup* pItem);
	virtual bool IsHeld(IPickup* pItem) const;
	virtual void PackAll(bool bImmediate);
	virtual void TakeOut(IPickup* pItem, bool bImmediate, bool);
	virtual void PutAway(IPickup* pItem, bool bImmediate, IPickup* pNext);
	virtual void DropAll();
	virtual void SerializeSaveGame(TArchive& archive);
	virtual void SerializeCheckpoint(TArchive& archive);
	virtual void ToggleHeld(bool bHold);
	virtual void InformLeavingSequence(const TScrSequence* pSequence);
	virtual void InitiateInteract(const TScrSequence* pSequence, IObject* pTarget, IPickup* pItem, ITriggerActivate* pTrigger);
	virtual IPickup* FindKey(const TIDString& keyName);
	virtual void Remove(IPickup* pItem);
	virtual void DeleteAll();
	virtual bool FadeWhenClambering() const;
	virtual bool IsHeldItem_NeedRemove(IPickup* pItem) const;
	TCharacterInventory(ICharacter* pCharacter);
	void FadeControlled(bool bFadeControlled);
	void SetSpecialHeldItem(IPickup* pItem);
	IPickup* HeldItem() const { return m_pHeldItem; }
	IPickup* Find(int PickupID, const char* pMeshName);
	IPickup* CanUnlock(unsigned int lock) const;
	TArray<int> m_dUnloadedItems; // +0x4
	TArray<IPickup*> m_dItems; // +0x10
	IPickup* m_pHeldItem; // +0x1c
	// m_wearingAccessory, m_pCharacter, m_lastHeldItem, m_lastHeldItemName, m_layerTriggerTick, m_lHotKey1,
	// m_lHotKey2, m_bActiveLayer, m_activeSequence, m_animState, m_pPendingItem, m_TransToMidTakeout,
	// m_TransToMidTakeoutTick, m_bDoInteract, m_pPickupSequence, m_pRestoreItem, m_pTriggerActivate, m_bufferItem,
	// m_bufferCommand, m_bWaitForSuspended, m_bClamberTakeOut, m_bFadeExternalControlled, m_didExecute,
	// m_bDroppingAll, m_fSerializing, m_dEvents, m_specialUnpackableGhostedItem
	unsigned char unk20[0x8c - 0x20];
};








































































inline bool TCharacterInventory::FadeWhenClambering() const { return true; }

#endif
