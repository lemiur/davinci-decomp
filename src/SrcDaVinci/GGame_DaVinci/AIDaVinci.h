#ifndef AIDAVINCI_H
#define AIDAVINCI_H
#include "AI.h"

// TAIDaVinci -- The game's AI: TAI, remembering the enemy it lost track of.
class TAIDaVinci : public TAI
{
public:
	TAIDaVinci(ICharacter* pCharacter);
	virtual bool Targets(const ICharacter* pTarget, bool bIgnoreState, bool bIgnoreUnconscious) const;
	virtual void UpdateTargetObject();

	ICharacter* m_pLostEnemy;
};

#endif
