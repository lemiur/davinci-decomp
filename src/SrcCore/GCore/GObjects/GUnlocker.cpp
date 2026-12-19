#include "GUnlocker.h"
#include "InstanceManager.h"



void TGUnlocker::Prop_Serialize(TScriptDef* pDef)
{
	pDef->Prop_AddBool("Is Locked", m_isLocked, 0);

	PROP_ADD_LOCK_TYPES(pDef, m_unlockedBy);

	pDef->Prop_AddFlt("Time Unlocked (-1 Implies Never)", m_timeUnlocked, 0, -1.0f, 1e38f);
	pDef->Prop_AddIDStr("Key Name", m_strKey, 0);
}
