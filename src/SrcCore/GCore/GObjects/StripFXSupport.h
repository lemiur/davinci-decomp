#ifndef STRIPFXSUPPORT_H
#define STRIPFXSUPPORT_H

#include "StdMathMatrix.h"
#include "StdMathTrig.h"
#include "StdDynArray.h"
#include "StdColor.h"

class TStripFXSineWave
{
public:
	bool m_valid;
	float m_amplitude;
	float m_frequency;
	float m_phaseSpeed;
	float m_attackRatio;
	float m_decayRatio;
};








class TStripSegment
{
public:
	TStripSegment() {}

	TVector m_tip;
	TVector m_base;
	TRGBA m_color;
	TRGBA m_baseColor;
	float m_width;
	float m_lifetime;
};

























template <class T> class TStripFXInterpolator
{
public:
	bool m_active;
	T m_src;
	T m_dst;
	float m_time;
	float m_elapsed;

	float GetInterpolant() const {
		return MClamp(m_elapsed / m_time, 0.0f, 1.0f);
	}

	void Tick(float elapsed)
	{
		if (m_active)
		{
			m_elapsed += elapsed;
			if (m_elapsed > m_time)
			{
				m_elapsed = m_time;
				m_active = false;
			}
		}
	}

	T GetValue() const
	{
		float t = GetInterpolant();
		return m_src * (1.0f - t) + m_dst * t;
	}

	TStripFXInterpolator() : m_active(false), m_time(0.0f), m_elapsed(0.0f) {}
};

class TStripFXWaveDeformer
{
public:
	TStripFXWaveDeformer();
	void AddWave(const TStripFXSineWave& waveForm);
	// DeformStripForward and DeformStripBackward need TCircularArray<TStripSegment>::iterator in StdList.h.

	float m_waveModifier;
	TVector m_upDir;
	TArray<TStripFXSineWave> m_waveList;
};

#endif
