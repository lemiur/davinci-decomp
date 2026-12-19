#ifndef TGAMEFACIALANIMATION_H
#define TGAMEFACIALANIMATION_H

class TFacialAnimation;
class TPhonemeData;
class TAudioItem;

// TGameFacialAnimation -- A character's face: its expressions, blinking and lip sync.
class TGameFacialAnimation
{
public:
	void SetExpression(const char* name, float duration, float interpTime);

	TFacialAnimation* m_pFacialAnimation;
	bool m_bCinematicMode;
	bool m_bHandOnlyMode;
	float m_expressionTimer;
	float m_blinkTimer;
	unsigned int m_expressionIndex;
	unsigned char unk14[0x34 - 0x14]; // m_groups
	TPhonemeData* m_pPhonemeData;
	float m_phonemeTimeElapsed;
	float m_realPhonemeTimeElapsed;
	int m_phonemeIndex;
	TAudioItem* m_pAudio;
};

#endif
