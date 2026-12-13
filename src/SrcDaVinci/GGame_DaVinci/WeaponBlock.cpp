#include "IScriptProjectile.h"

// WeaponBlock.cpp emits three inline copies only. Their bodies live in headers this
// lane does not own, so nothing here can reference them yet.
//
// // TString IPickup::GetWeaponPropertiesName() // NONMATCHING: needs IPickup.h (GetWeaponPropertiesName at line 185) in GObjects
// // TTypeInfoPrim IScriptProjectile::GetRTTI() // NONMATCHING: needs a referencing site in this unit; the body is IScriptProjectile.h:630
// // TTypeInfoPrim ICharacterCapsules::GetRTTI() // NONMATCHING: needs ICharacterCapsules.h (GetRTTI at line 56) in GObjects
