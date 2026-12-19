#ifndef IEVENTDIALOGUE_H
#define IEVENTDIALOGUE_H
#include "IEntity.h"













// IEventDialogue -- Plays a line of scripted dialogue when triggered, optionally fading it out on untrigger.
class IEventDialogue : public IEntity
{
public:
	static TScriptDef* GetClassScriptDef();
	ENTITY_RTTI(IEventDialogue, IEntity)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	IEventDialogue();
	virtual ~IEventDialogue();
	virtual void Tick(const TGTickParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Prop_Serialize();

	IObject* m_pObject; // +0x1e0
	IObject* m_pTriggerWhenFinished;
	TString m_strType;
	TString m_strSpeakerTag;
	TString m_strListenerTag;
	TString m_strLineTag;
	float m_fadeOutTime;
	float m_fadeElapsed;
	bool m_bFreezeCinematic; // +0x200
	bool m_bUseDialogueEngineCamera;
	bool m_bShowLetterbox;
	bool m_IsForcedToPlay;
	bool m_forceAudioToCutOffOnUnTrigger;
	bool m_fadeOutOnUntrigger;
	bool m_fadingOut;
	int m_playingThread; // +0x208
	bool m_triggerWhenFinished;
};

#endif
