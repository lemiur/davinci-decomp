#ifndef ICHARACTERDAVINCI_H
#define ICHARACTERDAVINCI_H
#include "ICharacter.h"
#include "GO.h"

// Partial declaration reconstructed for the DaVinci trigger units. The complete
// recorded class (size 0x10f0, defined in ICharacterDaVinci.cpp) also has its
// virtual overrides from slot 164 and the recorded members from +0xae0 onward
// (m_szBumpFile, m_EnableBumpBounds, m_AIDataDaVinci, ...).
class ICharacterDaVinci : public ICharacter
{
public:
	ENTITY_RTTI(ICharacterDaVinci, ICharacter)
	virtual void Health_Change(float delta, bool overrideGodMode, IObject* pAttacker);
};

class IDaVinciCharacterManager : public IEntity
{
public:
	static IInstance* GetSingleton();
	void SwitchToAllyCharacter();
};

#endif // ICHARACTERDAVINCI_H
