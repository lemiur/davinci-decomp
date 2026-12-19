#ifndef GCHARLIGHTINGSTATE_H
#define GCHARLIGHTINGSTATE_H

#include "ObjectLightingState.h"

class ICharacter;

// TGCharLightingState -- A character's lighting, with a second set of lights for special lighting.
class TGCharLightingState : public TDynamicObjectLightingState
{
public:
	TGCharLightingState(ICharacter* pChar);
	virtual ~TGCharLightingState();

	ICharacter* m_pChar;
	TLightingDesc m_specialLighting;
};

#endif
