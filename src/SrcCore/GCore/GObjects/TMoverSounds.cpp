#include "TMoverSounds.h"
#include "InstanceManager.h"
#include "GInterface.h"
#include "EGInterface.h"
#include "EGlobalSound.h"

bool TMoverSounds::Init(int nID, float fFadeTime)
{
	m_nState = MOVER_STOPPED;
	m_slot = 16;
	m_fMovingVolumeFull = m_moving.volume;
	m_fMovingVolumeCurrent = 0;
	m_fFadeTime = fFadeTime;
	m_timeUntilNextSoundCheck = 0.5f;
	m_bHasSound = false;

	bool bReturn = true;

	if (m_begin.name.Length())
	{
		bReturn &= m_begin.Init(nID);
		if (bReturn)
			m_bHasSound = true;
	}
	if (m_moving.name.Length())
	{
		bReturn &= m_moving.Init(nID);
		if (bReturn)
			m_bHasSound = true;
	}
	if (m_end.name.Length())
	{
		bReturn &= m_end.Init(nID);
		if (bReturn)
			m_bHasSound = true;
	}

	return bReturn;
}

void TMoverSounds::Start(unsigned int slot)
{
	if (!m_bHasSound)
		return;

	m_slot = slot;
	switch (m_nState)
	{
	case MOVER_STOPPING:
	case MOVER_STOPPED:

		m_begin.Play(1, m_slot, 100.0f, 1.0f, false, 0);

		m_moving.volume = 0;
		m_fMovingVolumeCurrent = 0;
		m_moving.Play(0, m_slot, 100.0f, 1.0f, false, 0);

		m_nState = MOVER_STARTING;
		break;
	}

}

void TMoverSounds::Stop()
{
	if (!m_bHasSound)
		return;

	switch (m_nState)
	{
	case MOVER_STARTING:
	case MOVER_MOVING:

		m_nState = MOVER_STOPPING;

		m_begin.Stop();
		m_moving.Stop();
		m_end.Play(1, m_slot, 100.0f, 1.0f, false, 0);
		break;
	}

}












void TMoverSounds::Tick(float fElapsed)
{
	if (!m_bHasSound)
		return;

	switch (m_nState)
	{
	case MOVER_MOVING:
	case MOVER_STARTING:





		m_timeUntilNextSoundCheck -= fElapsed;

		if (m_timeUntilNextSoundCheck < 0)
		{
			m_timeUntilNextSoundCheck = 0.5f;
			if (!m_moving.IsPlaying())
			{
				m_moving.Play(0, m_slot, 100.0f, 1.0f, false, 0);



				g_pGInterface->pSound->SetVolume(m_moving.sound, m_fMovingVolumeCurrent);
			}
		}
		break;
	}



	switch (m_nState)
	{
	case MOVER_STARTING:


		m_fMovingVolumeCurrent += fElapsed * m_fMovingVolumeFull / m_fFadeTime;
		if (m_fMovingVolumeCurrent >= m_fMovingVolumeFull)
		{
			m_nState = MOVER_MOVING;
			m_fMovingVolumeCurrent = m_fMovingVolumeFull;
		}


		g_pGInterface->pSound->SetVolume(m_moving.sound, m_fMovingVolumeCurrent);
		break;



	case MOVER_STOPPING:
		m_fMovingVolumeCurrent -= fElapsed * m_fMovingVolumeFull / m_fFadeTime;
		if (m_fMovingVolumeCurrent <= 0)
		{
			m_nState = MOVER_STOPPED;
			m_fMovingVolumeCurrent = 0;
			m_moving.Stop();
		}
		else
			g_pGInterface->pSound->SetVolume(m_moving.sound, m_fMovingVolumeCurrent);
		break;
	}


}

void TMoverSounds::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->_fl_Prop_AddGrp("Ambient Sound", m_moving, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("End Sound", m_end, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Start Sound", m_begin, 0, __FILE__, __LINE__);
}
