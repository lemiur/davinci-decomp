// Platform selection and ownership of the memory card manager.
#include "ps2MemoryCard.h"
#include "stdMemory.h"

TPS2MemCardManager* TPS2MemCardManager::s_pManager;



// CreateManager
inline TPS2MemCardManager* TPS2MemCardManager::CreateManager(unsigned int MaxFiles, unsigned int MaxCards)
{
	if (s_pManager)
		return 0;
	s_pManager = new TPS2MemCardManager(MaxFiles, MaxCards);
	return s_pManager;
}










// TMemCardManager::Create
TMemCardManager* TMemCardManager::Create(char* StringID, unsigned int MaxFiles, unsigned int MaxCards) // MATCH-PENDING: R17, platform branches have no PS2 implementation
{
	if (!StrCmp(StringID, "ps2"))
	{
		return TPS2MemCardManager::CreateManager(MaxFiles, MaxCards);
	}
	else if (!StrCmp(StringID, "xbox"))
	{
	}
	else if (!StrCmp(StringID, "gamecube"))
	{
	}
	else if (!StrCmp(StringID, "pc"))
	{
	}

	return 0;
}


















































// TPS2MemCardManager::GetManager
TPS2MemCardManager* TPS2MemCardManager::GetManager() { return s_pManager; }
