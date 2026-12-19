#ifndef CHARACTERINVENTORY_H
#define CHARACTERINVENTORY_H
#include "StdDynArray.h"

class IPickup;

// Only the layout up to the held item is declared; the virtuals and the rest are not yet.
class TCharacterInventory
{
public:
	virtual ~TCharacterInventory();
	IPickup* HeldItem() const { return m_pHeldItem; }

	TArray<int> m_dUnloadedItems; // +0x4
	TArray<IPickup*> m_dItems; // +0x10
	IPickup* m_pHeldItem; // +0x1c
};

#endif
