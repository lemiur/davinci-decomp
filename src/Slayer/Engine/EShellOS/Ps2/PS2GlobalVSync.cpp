// Dispatch callbacks at the start of vertical blank.

#include "ps2Interrupt.h"
#include <kernel.h>
#include "PS2GlobalVSync.h"
static int sVsyncInterruptID = -1;
PS2VSyncMgr::Callback PS2VSyncMgr::m_callbacks[MAX_CALLBACKS];

unsigned char PS2VSyncMgr::m_numCallbacks;
volatile bool PS2VSyncMgr::m_lockout; // volatile: read by the vertical blank interrupt during callback changes.
volatile int PS2VSyncMgr::s_vsyncCount; // volatile: decremented by the vertical blank interrupt.






















// PS2VSyncMgr::Update -- Run enabled callbacks from the vertical blank interrupt.
int PS2VSyncMgr::Update(int)
{











	--s_vsyncCount;


	if (!m_lockout)
	{
		for (int i = 0; i < m_numCallbacks; i++)
		{
			if (m_enableCall[i])
			{
				m_callbacks[i]();
			}
		}
	}

	ExitHandler();

	return 0;
}

// PS2VSyncMgr::Init
void PS2VSyncMgr::Init()
{
	for (int i = 0; i < MAX_CALLBACKS; i++)
	{
		m_callbacks[i] = 0;
		m_enableCall[i] = false;
	}
	m_numCallbacks = 0;






	sVsyncInterruptID = TPS2Interrupt::EnableInterrupt(INTC_VBLANK_S, Update);

}

// PS2VSyncMgr::SetCallback -- Return a slot index. Enabling the slot is a separate step.
int PS2VSyncMgr::SetCallback(Callback pCbk)
{
	int callBackID = m_numCallbacks;

	if (m_numCallbacks + 1 >= MAX_CALLBACKS) return -1; // QUIRK: The last slot is never assigned.



	m_lockout = true;
	m_callbacks[m_numCallbacks++] = pCbk;
	m_lockout = false;

	return callBackID;
}

// PS2VSyncMgr::RemoveCallback -- Compact the list, shifting the indices of later callbacks.
void PS2VSyncMgr::RemoveCallback(int idx)
{
	if (idx == -1)

		return;





	m_lockout = true;

	m_callbacks[idx] = 0;
	m_enableCall[idx] = false;

	for (int i = idx + 1; i < MAX_CALLBACKS; i++)
	{
		if (m_callbacks[i])
		{
			m_callbacks[i - 1] = m_callbacks[i];
			m_enableCall[i - 1] = m_enableCall[i];

			m_callbacks[i] = 0;
			m_enableCall[i] = false;
		}
	}

	m_numCallbacks--;

	m_lockout = false;
}

// PS2VSyncMgr::RemoveAllCallbacks -- Clear the slots and unregister the interrupt handler.
void PS2VSyncMgr::RemoveAllCallbacks()
{
	m_lockout = true;

	for (int i = 0; i < MAX_CALLBACKS; i++)
	{
		m_callbacks[i] = 0;
		m_enableCall[i] = false;
	}

	TPS2Interrupt::DisableInterrupt(INTC_VBLANK_S, sVsyncInterruptID);
	sVsyncInterruptID = -1;

	m_numCallbacks = 0;

	m_lockout = false;
}


// PS2VSyncMgr::EnableCallback
void PS2VSyncMgr::EnableCallback(int idx)
{
	m_enableCall[idx] = true;
}
bool PS2VSyncMgr::m_enableCall[MAX_CALLBACKS];
