#ifndef TCHARACTERMOTIONBLUR_H
#define TCHARACTERMOTIONBLUR_H

#include "StdMathMatrix.h"
#include "StdDynArray.h"
#include "StdColor.h"

class ICharacter;

// TCharacterMotionBlur -- Trails of a character's recent poses, drawn fading from one colour to another.
class TCharacterMotionBlur
{
public:
	void Tick(float deltaTime);

	ICharacter* m_pCharacter;
	int m_maxNumber_Blurs;
	int m_maxNumber_Bones;
	TMatrix4* m_arrayOf_arrayOf_RenderMatrices;
	TMatrix4* m_arrayOf_Render2WorldMatrices;
	TArray<TMatrix4> m_preparedRenderMatrices;
	float m_timeRemaining;
	float m_blurSpacing;
	int m_numberOfBlurs;
	TRGBA m_startColor;
	TRGBA m_endColor;
	int m_numberOfBones;
	int m_numberOfBlursValid;
	int m_insertionIndex;
	float m_blurSpacingTimer;
	TMatrix4* m_lastRenderMatrices;
	TMatrix4 m_lastRenderToWorld;
};

#endif
