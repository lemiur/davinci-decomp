#include "GCharLightingState.h"
#include "ICharacter.h"





TGCharLightingState::TGCharLightingState(ICharacter* pChar) : TDynamicObjectLightingState(pChar)
{
	m_pChar = pChar;
	m_mask = 2;
}

TGCharLightingState::~TGCharLightingState()
{
}
