#ifndef ICUTSCENE_H
#define ICUTSCENE_H

#include "IEntity.h"

class IMapIndexer;

enum CUTSCENE_STATE { CUTSCENE_STOPPED, CUTSCENE_PLAYING, CUTSCENE_SKIPPING };

// ICutscene -- A scripted scene: letterboxes the screen, holds the player and can be skipped.
class ICutscene : public IEntity
{
public:
	static bool IsCurrentSkipping();
	static bool IsCurrentFastForwarding();
	static unsigned int GetCurrentSkipMode();
	static void SkipCutscene();
	static void UpdateAfterInventorySerialization();
	static ICutscene* GetCurrent() { return s_pCurrent; }
	static ICutscene* s_pCurrent;
	static bool s_bLastCutsceneWasSkipped;

	bool m_UseVerticalLetterbox;
	CUTSCENE_STATE m_nState;
	float m_fElapsed;
	float m_fLetterBoxCloseTime;
	float m_fLetterBoxOpenTime;
	float m_fLetterBoxClosePercentage;
	unsigned int m_aFlags;
	bool m_bAllowCombat;
	bool m_bStopWhenTriggered;
	TArray<IObject*> m_dTriggerUponSkip;
	IStreamSegment* m_pAllowSkipWhenSegmentIsLoaded;
	unsigned int m_nSkipMode;
	unsigned int m_playerItemFadeMode;
	bool m_bRestoreHeldItem;
	IMapIndexer* m_pMapIndexer;
	IObject* m_pSetupObject;
	TString m_strSetupSequence;
	int m_nTicksUntilStop;
	bool m_bFadeUponSkip;
	bool m_bDelayStop;
	float m_fOldFlowControl;
	ICharacter* m_pCharWithItemForPlayer;

	static bool s_bAllowCombat;
	static int m_lockCount;
	static int m_cutsceneSkipCount;
	static void SetCurrent(ICutscene* pNew);








	ENTITY_RTTI(ICutscene, IEntity)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	ICutscene();
	virtual ~ICutscene();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual bool Cine_IsEventTypeSupported(int) { return false; }
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams&);

	// Skipping: whether streaming allows it now, how, and whether to fade on the way out.
	virtual bool StreamingEnabledSkip();

	virtual unsigned int GetSkipMode() { return m_nSkipMode; }
	virtual bool FadeUponSkip() { return m_bFadeUponSkip; }
	virtual void SetFadeUponSkip(bool bFade) { m_bFadeUponSkip = bFade; }
	virtual void SetFlags(unsigned int nFlags) { m_aFlags = nFlags; }
	virtual void Pause();
	virtual void UnPause();
	virtual void DoStart();
	virtual void DoStop();
	virtual void DoSkip();
	virtual void HaltCinematics();
	virtual void UpdateHeldItem(bool bFadeDown);
};

#endif
