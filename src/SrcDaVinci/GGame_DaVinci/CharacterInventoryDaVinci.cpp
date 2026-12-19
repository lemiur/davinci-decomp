#include "CharacterInventoryDaVinci.h"
#include "IPickup.h"





















TCharacterInventoryDaVinci::TCharacterInventoryDaVinci(ICharacter* pCharacter) : TCharacterInventory(pCharacter)
{
	m_initted = false;
}

void TCharacterInventoryDaVinci::Tick(float elapsed)
{
	TCharacterInventory::Tick(elapsed);
	m_initted = true;
}

// UNWRITTEN: void TCharacterInventoryDaVinci::Pack(IPickup* pItem, int slot)










































bool TCharacterInventoryDaVinci::Drop(int EntityId)
{




	IPickup* pDrop = Find(EntityId, 0);


	if (pDrop)
	{
		TCharacterInventory::Drop(pDrop);
		return true;
	}

	return false;
}
