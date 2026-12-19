#ifndef TCHARACTERMOTIONBLUR_MANAGER_H
#define TCHARACTERMOTIONBLUR_MANAGER_H

#include "StdDynArray.h"

class ICharacter;
class TCharacterMotionBlur;

// TCharacterMotionBlur_Manager -- A character's hold on a motion blur from the shared pool.
class TCharacterMotionBlur_Manager
{
public:
	TCharacterMotionBlur_Manager();
	void Blur_Tick(ICharacter* pCharacter, float deltaTime);

	static TArray<TCharacterMotionBlur*> m_PoolOfBlurs;
	TCharacterMotionBlur* m_myBlur;
};

#endif
