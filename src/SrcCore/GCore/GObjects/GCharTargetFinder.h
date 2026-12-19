#ifndef GCHARTARGETFINDER_H
#define GCHARTARGETFINDER_H
#include "StdMathVector.h"

class IObject;
class ICharacter;
class IPickup;
class TGUnlocker;

// TGTargetPtr -- What a target prospect is, by its type.
union TGTargetPtr
{
	IObject* pObj;
	ICharacter* pChar;
	IPickup* pPickup;
	IObject* pDoor;
	TGUnlocker* pLock;
};

// TGTargetProspect -- One thing a character's target finder may pick: its place in the horizontal plane
// and height, what it is, and how far and in which direction it lies from the character.
class TGTargetProspect
{
public:
	TVector2 xz; // +0x0
	TGTargetPtr ptr; // +0x8
	int id; // +0xc
	unsigned int type; // +0x10
	float xzDistSq; // +0x14
	float y; // +0x18
	short angle; // +0x1c
	unsigned char interaction; // +0x1e: the interaction the character would play on it
	bool peek; // +0x1f
};

// TTargetAttackInfo -- Where an attacker should aim on a target, from the target's origin.
class TTargetAttackInfo
{
public:
	TVector m_offset; // +0x0
};

#endif // GCHARTARGETFINDER_H
