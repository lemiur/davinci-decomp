#ifndef ILETTERBOX_H
#define ILETTERBOX_H
#include "IEntity.h"

enum LETTERBOX_STATE { LETTERBOX_OPEN, LETTERBOX_CLOSING, LETTERBOX_CLOSED, LETTERBOX_OPENING };














// ILetterBox -- Black bars that slide over the top and bottom of the screen for cutscenes.
class ILetterBox : public IEntity
{
public:
	PROPERTY_RTTI(ILetterBox, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();
	ILetterBox();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	void Activate(bool bActivate, float fTween, float fSize, bool bVertical);
	bool IsClosed() const;

	bool m_IsVertical; // +0x1e0
	float m_fBoxSize;
	float m_fPercentClosed;
	LETTERBOX_STATE m_nState;
	float m_fTotalTweenTime;
	float m_fTweenTimeLeft;
};

#endif
