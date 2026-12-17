#ifndef ICHARACTERCAPSULES_H
#define ICHARACTERCAPSULES_H

#include "IObject.h"
#include "StdIDString.h"

class ICharacter;
class TScrCollision;

// Only the fields used by IScriptProjectile are declared so far; the rest
// of TCapsule (its virtual table and endpoint vectors) and of
// ICharacterCapsules is not reconstructed yet.
class TCapsule
{
public:
	TIDString m_name; // +0x0
	TIDString m_boneName; // +0x4
	float m_radius; // +0x8
	float m_userData1; // +0xc
	float m_userData2; // +0x10
};

class TRegisterCapsule
{
public:
	int index; // +0x0
	unsigned char valid; // +0x4
	short boneIndex; // +0x6
	unsigned char enabledOffensive; // +0x8
	unsigned char enabledDefensive; // +0x9
	unsigned char m_bhomingTarget; // +0xa
	float radiusScale; // +0xc
	float lengthScale; // +0x10
	TCapsule* pCreatedFrom; // +0x14
	TScrCollision* pScriptDef; // +0x18
};

class ICharacterCapsules : public IObject
{
public:















	INSTANCE_RTTI(ICharacterCapsules, IObject)
	unsigned char m_canBeHit; // +0x1d0
	ICharacter* m_pOwner; // +0x1d4
	TArray<TRegisterCapsule> m_dList; // +0x1d8
};

#endif
