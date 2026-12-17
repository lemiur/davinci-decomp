#ifndef ICHARACTERCAPSULES_H
#define ICHARACTERCAPSULES_H

#include "IObject.h"

class ICharacter;

// Only the owner pointer used by IScriptProjectile is declared so far;
// the rest of this IObject-derived class is not reconstructed yet.
class ICharacterCapsules : public IObject
{
public:
	INSTANCE_RTTI(ICharacterCapsules, IObject)
	unsigned char unk1D0[4]; // m_canBeHit and padding
	ICharacter* m_pOwner; // +0x1d4
};

#endif
