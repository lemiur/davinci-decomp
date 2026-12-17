#ifndef IBRUSHPERSISTENT_H
#define IBRUSHPERSISTENT_H

#include "IObject.h"

// Only the projectile-blocking flag needed by IScriptProjectile is declared
// so far; the IBrush base and the rest of this class are not reconstructed yet.
class IBrushPersistent : public IObject
{
public:














































































	INSTANCE_RTTI(IBrushPersistent, IObject)
	unsigned char unk1D0[0x215 - 0x1d0]; // IBrush fields and earlier IBrushPersistent fields
	unsigned char invisible; // +0x215
	unsigned char unk216[0x3df - 0x216]; // earlier IBrushPersistent fields
	unsigned char m_bBlockProjectiles; // +0x3df
};

#endif
