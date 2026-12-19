#include "TBreakTrait.h"
#include "InstanceManager.h"

































TBreakController::TBreakController()
{
	SetTrait(0);

	m_fTriggerDamage = 0;
	m_pBreakDirectionSource = 0;
	m_nDamageThreshold = 20;









}

TBreakController::~TBreakController()
{
	SetTrait(-1);
}

void TBreakController::SetTrait(unsigned int nType)
{
	switch (m_nTrait) {
	case 1: delete (TBreakChunkTrait*)m_pData; m_pData = 0; break;





	case 3: delete (TBreakVanishTrait*)m_pData; m_pData = 0; break;
	default: m_pData = 0; break; }

	m_nTrait = nType; switch (m_nTrait) {
	case 1: m_pData = new TBreakChunkTrait; break;





	case 3: m_pData = new TBreakVanishTrait; break;
	default: m_pData = 0; break; }
}

// UNWRITTEN: void TBreakController::Prop_Serialize(TScriptDef* pScriptDef)

























bool TBreakController::CanBreak() const
{
	if (m_pData)



		return m_pData->CanBreak();


	return false;
}
