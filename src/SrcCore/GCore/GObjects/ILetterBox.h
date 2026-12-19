#ifndef ILETTERBOX_H
#define ILETTERBOX_H
#include "IEntity.h"

enum LETTERBOX_STATE { LETTERBOX_OPEN, LETTERBOX_CLOSING, LETTERBOX_CLOSED, LETTERBOX_OPENING };














// ILetterBox -- Black bars that slide over the top and bottom (or the sides) of the screen for cutscenes.
class ILetterBox : public IEntity
{
public:
	ENTITY_RTTI(ILetterBox, IEntity)
	static IInstance* GetSingleton();
	void Activate(bool bActivate, float fTweenTime, float fBoxSize, bool bVertical);
	bool IsClosed() const;

	bool m_IsVertical; // +0x1e0
	float m_fBoxSize;
	float m_fPercentClosed;
	LETTERBOX_STATE m_nState;
	float m_fTotalTweenTime;
	float m_fTweenTimeLeft;
};

#endif
