#ifndef CHARACTERINVENTORYDAVINCI_H
#define CHARACTERINVENTORYDAVINCI_H

#include "CharacterInventory.h"

// TCharacterInventoryDaVinci -- The Da Vinci inventory: packing an item can open its inventory window.
class TCharacterInventoryDaVinci : public TCharacterInventory
{
public:
	TCharacterInventoryDaVinci(ICharacter* pCharacter);
	virtual void Tick(float elapsed);
	virtual void Pack(IPickup* pItem, int slot);
	virtual bool Drop(int EntityId);

	bool m_initted;
};

#endif
