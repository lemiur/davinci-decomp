#ifndef GCHARHITTRACKER_H
#define GCHARHITTRACKER_H

#include "Types_Instance.h"

class ICharacter;

// TGCharScript_HitTracker -- Counts a character's combo of hits and plays the combo sounds.
class TGCharScript_HitTracker
{
public:
	TGCharScript_HitTracker();
	bool Init();
	void RecordHit(ICharacter* pTarget);
	bool HandleSetCompleted();
	void Tick();

	ICharacter* m_pMe;
	int m_rewardedCount;
	int m_comboCount;
	int m_renderComboCount;
	int m_renderComboTicks;
	int m_lastCharacterHit;
	float m_timeSinceLastHit;
	bool m_bGaveReward;
	float m_powerTime;
	TSound m_aRewardSound;
	TSound m_aResetSound;
};

#endif
