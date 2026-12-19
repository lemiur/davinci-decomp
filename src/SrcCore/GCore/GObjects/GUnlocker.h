#ifndef GUNLOCKER_H
#define GUNLOCKER_H

#include "StdIDString.h"
#include "Standard.h"

class TScriptDef;

// The lock types, as flag bits of TGUnlocker::m_unlockedBy. The names are the editor's.
enum
{
	LOCK_JANITORS_KEY = 0x1,
	LOCK_COACHS_CARD = 0x100,
	LOCK_SPANISH_MISSION_1 = 0x1000000,
	LOCK_SPANISH_MISSION_2 = 0x2000000,
	LOCK_SPANISH_MISSION_3 = 0x4000000
};

// Lists the lock types as one flag property; the file and line are the caller's.
#define PROP_ADD_LOCK_TYPES(pDef, field) \
	pDef->_fl_Prop_AddFlg_Begin("Lock Type", field, 0, "GUnlocker.cpp", __LINE__); \
	pDef->Prop_AddFlgBit("Janitor's Key", field, 0, LOCK_JANITORS_KEY); \
	pDef->Prop_AddFlgBit("Coach's Card", field, 0, LOCK_COACHS_CARD); \
	pDef->Prop_AddFlgBit("Spanish Mission 1", field, 0, LOCK_SPANISH_MISSION_1); \
	pDef->Prop_AddFlgBit("Spanish Mission 2", field, 0, LOCK_SPANISH_MISSION_2); \
	pDef->Prop_AddFlgBit("Spanish Mission 3", field, 0, LOCK_SPANISH_MISSION_3); \
	pDef->Prop_AddFlg_End()

// TGUnlocker -- A lock that a key or a completed mission opens.
class TGUnlocker
{
public:
	TGUnlocker()
	{
		m_isLocked = false;
		m_unlockedStatus = 0;
		m_timeUnlocked = -1.0f;
		m_unlockedBy = 0;
	}
	void Prop_Serialize(TScriptDef* pDef);
	// IsLocked -- Locked, and not unlocked for now.
	bool IsLocked()
	{
		if (m_isLocked)
			return m_unlockedStatus ? 0 : 1;
		return false;
	}
	// Unlock -- Unlocks a locked lock for m_timeUnlocked seconds (counted in ticks); a negative time unlocks it
	// for good.
	void Unlock()
	{
		int status;
		if (m_isLocked)
		{
			if (m_timeUnlocked < 0.0f)
				status = 1;
			else
				status = TTickTime::TimeToTicks(m_timeUnlocked);
		}
		else
			status = 0;
		m_unlockedStatus = status;
	}
	void Lock() { m_unlockedStatus = 0; }
	// Tick -- Counts a timed unlock down.
	void Tick()
	{
		if (IsLocked())
			return;
		if (m_isLocked && m_unlockedStatus && m_timeUnlocked >= 0.0f)
			m_unlockedStatus--;
	}

	TIDString m_strKey;
	unsigned int m_unlockedBy;
	bool m_isLocked;
	float m_timeUnlocked;
	int m_unlockedStatus;
};

#endif
