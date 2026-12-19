#include "GCharHitTracker.h"
#include "GO.h"
#include "ICharacter.h"
#include "Standard.h"
#include "stdMemory.h"



























































TGCharScript_HitTracker::TGCharScript_HitTracker()
{
	m_pMe = 0;

	m_renderComboCount = 0;
	m_renderComboTicks = 0;
	m_comboCount = 0;
	m_timeSinceLastHit = 0;
	m_rewardedCount = 0;
	m_lastCharacterHit = 0;

	m_powerTime = 0;

	m_bGaveReward = false;

	m_aRewardSound.volume = 85.0f;
	m_aResetSound.volume = 85.0f;
	m_aRewardSound.range = 100000;
	m_aResetSound.range = 100000;



	bool s_bGameBuffy = StrICmp("Buffy", TGO::Interface_GetGameName()) == 0;
	if (s_bGameBuffy)
	{
		m_aRewardSound.name = "GUI\\HUD_Inventory\\combo_meter";
		m_aResetSound.name = "GUI\\HUD_Inventory\\15_combo";
	}



}

bool TGCharScript_HitTracker::Init()
{


	if (m_aRewardSound.name.Length())
		m_aRewardSound.Init(m_pMe->GetID());
	if (m_aRewardSound.name.Length()) // QUIRK: retail tests and initialises the reward sound twice; the reset sound is never initialised
		m_aRewardSound.Init(m_pMe->GetID());

	return true;
}

void TGCharScript_HitTracker::RecordHit(ICharacter* pTarget)
{
	m_timeSinceLastHit = 0;

	m_lastCharacterHit = pTarget->GetID();

	m_comboCount++;




	m_renderComboCount = m_comboCount;
	m_renderComboTicks = TTickTime::TimeToTicks(2.0f);
}






























































bool TGCharScript_HitTracker::HandleSetCompleted()
{
	if (!m_bGaveReward)
		return false;

	m_bGaveReward = false;

	return true;
}



























// UNWRITTEN: void TGCharScript_HitTracker::Tick()
// Needs TCharState (CharState.h) and TBitField<64> (StdBitField.h): it ends the combo unless the
// character hit last still exists and its state's m_currentCategory has bit 1 or 2 set.











