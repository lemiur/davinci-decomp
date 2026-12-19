#ifndef TMOVERSOUNDS_H
#define TMOVERSOUNDS_H

#include "Types_Instance.h"

class TScriptDef;

// TMoverSounds -- The start, looping and end sounds of something that moves, with the loop fading in and out.
class TMoverSounds
{
public:
	bool Init(int nID, float fFadeTime);
	void Start(unsigned int slot);
	void Stop();
	void Tick(float fElapsed);
	void Prop_Serialize(TScriptDef* pScriptDef);

	TSound m_begin;
	TSound m_moving;
	TSound m_end;
	bool m_bHasSound;
	enum { MOVER_STOPPED, MOVER_STARTING, MOVER_MOVING, MOVER_STOPPING } m_nState;
	float m_fMovingVolumeFull;
	float m_fMovingVolumeCurrent;
	float m_timeUntilNextSoundCheck;
	float m_fFadeTime;
	unsigned int m_slot;
};

#endif
