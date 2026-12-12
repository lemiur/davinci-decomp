// ESound.cpp -- sound update timing and volume ducking
#include "ESound.h"
#include "StdTimer.h"
#include "StdSimple.h"

#include "EGInterface.h"




















void TUpdateThrottle::Init(float delaySecs) // NONMATCHING: needs nonstatic GetClocks in StdTimer.h
{
	m_delaySecs = delaySecs;
	m_oldClocks = IStandard->base.pIF->pTimer->GetClocks();
}



float TUpdateThrottle::QueryElapsed() // NONMATCHING: needs nonstatic GetClocks in StdTimer.h
{
	float delta = m_delaySecs;
	unsigned int newClocks = IStandard->base.pIF->pTimer->GetClocks();

	if (m_oldClocks < newClocks)
	{
		delta = IStandard->base.pIF->pTimer->GetClocksDeltaAndConvertMs(m_oldClocks) / 1000.0f;
		if (delta < m_delaySecs)
			return 0.0f;
	}
	m_oldClocks = newClocks;
	return delta;
}







TDuckingControl::TDuckingControl()
{
	m_duckMask = 0;
	m_oldDuckVolume = m_duckVolume = 1.0f;
}



void TDuckingControl::Set(unsigned int mask, float volume, float duration)
{
	if (mask)
		m_duckMask = mask;
	m_intendedDuckVolume = volume;
	m_duration = duration;

	m_oldDuckVolume = m_duckVolume;
	m_elapsed = 0.0f;
}



void TDuckingControl::Update(float elapsed)
{
	if (m_duckVolume != m_intendedDuckVolume)
	{
		m_elapsed += elapsed;
		if (m_elapsed >= m_duration)
		{
			m_duckVolume = m_intendedDuckVolume;
		}
		else
		{
			m_duckVolume = m_oldDuckVolume + (m_elapsed / m_duration) * (m_intendedDuckVolume - m_oldDuckVolume);
		}
	}
}




float TDuckingControl::GetVolume(unsigned int mask)
{
	return (mask & m_duckMask) ? m_duckVolume : 1.0f;


}
