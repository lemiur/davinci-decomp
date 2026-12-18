#ifndef ISEGMENTLOADTRIGGER_H
#define ISEGMENTLOADTRIGGER_H
#include "ITrigger.h"


class ISegmentLoadTrigger : public ITrigger
{
public:
	ENTITY_RTTI(ISegmentLoadTrigger, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	bool m_quickLoad; // +0x250
	int m_tickCount; // +0x254
	float m_timer; // +0x258
	unsigned int m_state; // +0x25c
	bool m_inputStreamLocked; // +0x260
	bool m_preEffect; // +0x261
	bool m_postEffect; // +0x262
	IObject* m_postTrigger; // +0x264
	IStreamSegment* m_segment; // +0x268
	float m_meshAlpha; // +0x26c
	ISegmentLoadTrigger();
	static TScriptDef* GetClassScriptDef();
	static bool m_sbSegmentLoading;
};

#endif
