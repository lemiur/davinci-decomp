#ifndef TFADER_H
#define TFADER_H

#include "StdDynArray.h"
#include "StdColor.h"

// TFader -- A full-screen fade. Every fader's own code is stripped from this build and from the
// Xbox and Getting Up builds, so the debug info records only its members; the names of its
// virtual functions follow the engine's style. TFaderStack ticks and draws the front fader.
class TFader
{
public:
	unsigned int m_eType;
	unsigned int m_eState; // bit 0x2: finished
	float m_rDuration;
	float m_rElapsed;
	TRGBA m_rgba;
	float m_rLockInput;
	bool m_fInputLocked;

	virtual ~TFader();
	virtual void Start();
	virtual void Stop();
	virtual void Resume();
	virtual void Pause();
	virtual void Tick(float rElapsed);
	virtual void Render();
};

class TFaderStack
{
public:
	static void Term();
	static void Tick(float rElapsed);
	static void Render();

protected:
	static TArray<TFader*> s_dpFaders;
	static TArray<TFader*> s_dpDelete;
};

#endif
