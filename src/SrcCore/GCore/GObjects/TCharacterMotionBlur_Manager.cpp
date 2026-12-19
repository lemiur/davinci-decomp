#include "TCharacterMotionBlur_Manager.h"
#include "TCharacterMotionBlur.h"

TArray<TCharacterMotionBlur*> TCharacterMotionBlur_Manager::m_PoolOfBlurs;


































TCharacterMotionBlur_Manager::TCharacterMotionBlur_Manager()
{
	m_myBlur = 0;


}











void TCharacterMotionBlur_Manager::Blur_Tick(ICharacter* pCharacter, float deltaTime)
{
	if (!m_myBlur)
		return;
	// Let go of a blur that has passed to another character.
	if (pCharacter != m_myBlur->m_pCharacter)
	{
		m_myBlur = 0;
		return;
	}

	m_myBlur->Tick(deltaTime);

}
