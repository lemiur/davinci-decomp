#include "IEventDialogue.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "DialogueEngine.h"
#include "NewAudio.h"
#include "Manager_Object.h"

// The thread flags are named for the properties that set them.
enum
{
	DIALOGUE_FREEZE_CINEMATIC = 0x01000000,
	DIALOGUE_CONTROL_CAMERA = 0x02000000,
	DIALOGUE_SHOW_LETTERBOX = 0x04000000
};








IMPLEMENT_OBJECT(IEventDialogue, IEntity)



IEventDialogue::IEventDialogue()
{
	managerFlags |= 8;
	m_pObject = 0;
	m_pTriggerWhenFinished = 0;
	m_bFreezeCinematic = false;
	m_bUseDialogueEngineCamera = false;
	m_bShowLetterbox = false;
	m_playingThread = 0;
	m_IsForcedToPlay = false;
	m_forceAudioToCutOffOnUnTrigger = false;
	m_fadeElapsed = 0.0f;
	m_fadeOutTime = 1.0f;
	m_fadeOutOnUntrigger = true;
	m_fadingOut = false;
	m_triggerWhenFinished = false;
	Sleep_Allow(false);
}


IEventDialogue::~IEventDialogue()
{
}


void IEventDialogue::Tick(const TGTickParams& params)
{
	if (!m_playingThread)
	{
		if (m_triggerWhenFinished)
			SendTrigger(m_pTriggerWhenFinished, false);
		Ghost();
		return;
	}

	if (m_playingThread && !TGO::Interface_DialogueEngine()->IsThreadPlaying(m_playingThread))
	{
		if (m_triggerWhenFinished)
			SendTrigger(m_pTriggerWhenFinished, false);

		m_playingThread = 0;

		Ghost();
	}
	else


	if (m_playingThread && m_fadingOut == true)
	{
		m_fadeElapsed += params.elapsed;

		if (m_fadeElapsed < m_fadeOutTime)
		{
			int index = TGO::Interface_DialogueEngine()->FindPlayingThread(m_playingThread);

			if (index != -1)
			{
				if (TAudioItem* pAudioItem = TGO::Interface_DialogueEngine()->Playing[index].pAudioItem)
				{
					float fVolume = 100.0f * (1.0f - m_fadeElapsed / m_fadeOutTime);

					if (fVolume < pAudioItem->m_playingVolume)
						pAudioItem->SetVolume(fVolume);
				}
			}
		}
		else
		{

			TGO::Interface_DialogueEngine()->StopDialogLine(m_playingThread, m_forceAudioToCutOffOnUnTrigger);
		}
	}
}


void IEventDialogue::Trigger()
{
	if (EnablerEnabled() == false)
		return;

	if (m_playingThread > 0)
		return;

	m_fadingOut = false;


	TString temp;


	IObject* pPlayer = TGO::GetPlayer();
	if (pPlayer && (pPlayer->m_health.isDead || pPlayer->m_health.current <= 0.0f))
		if (StrICmp(*pPlayer->m_SpeakerTag, *m_strSpeakerTag) == 0)
			return;


	if (m_IsForcedToPlay && m_pObject && m_pObject->IsTypeOf(ICharacter::GetRTTI()))
		TGO::Interface_DialogueEngine()->ClearTypeTimer(static_cast<ICharacter*>(m_pObject), m_strType);

	m_playingThread = TGO::Interface_DialogueEngine()->PlayDialog(m_pObject, m_strType, m_strLineTag, m_strListenerTag, m_strSpeakerTag, temp);
	if (m_playingThread)
	{
		int flags = 0;
		if (m_bFreezeCinematic)
			flags |= DIALOGUE_FREEZE_CINEMATIC;
		if (m_bUseDialogueEngineCamera)
			flags |= DIALOGUE_CONTROL_CAMERA;
		if (m_bShowLetterbox)
			flags |= DIALOGUE_SHOW_LETTERBOX;
		TGO::Interface_DialogueEngine()->SetThreadFlags(m_playingThread, flags);
	}


	m_triggerWhenFinished = true;
	UnGhost();
}


void IEventDialogue::UnTrigger()
{
	UnGhost();
	m_triggerWhenFinished = false;
	if (m_playingThread)
	{

		if (m_fadeOutOnUntrigger == true)
		{
			m_fadingOut = true;
		}
		else
		{
			TGO::Interface_DialogueEngine()->StopDialogLine(m_playingThread, m_forceAudioToCutOffOnUnTrigger);
		}
	}
}



void IEventDialogue::Prop_Serialize()
{
	IObject::Prop_Serialize();

	GetClassScriptDef()->Prop_AddInst("Speaker Object", m_pObject, 0);
	GetClassScriptDef()->Prop_AddInst("Trigger When Finished", m_pTriggerWhenFinished, 0);
	GetClassScriptDef()->Prop_AddStr("Type Tag", m_strType, 0);
	GetClassScriptDef()->Prop_AddStr("Speaker Tag", m_strSpeakerTag, 0);
	GetClassScriptDef()->Prop_AddStr("Listener Tag", m_strListenerTag, 0);
	GetClassScriptDef()->Prop_AddStr("Line Tag", m_strLineTag, 0);
	GetClassScriptDef()->Prop_AddBool("Freeze Playing Cinematics", m_bFreezeCinematic, 0);
	GetClassScriptDef()->Prop_AddBool("Use Dialogue Camera", m_bUseDialogueEngineCamera, 0);
	GetClassScriptDef()->Prop_AddBool("Show letterbox", m_bShowLetterbox, 0);
	GetClassScriptDef()->Prop_AddBool("Force to play", m_IsForcedToPlay, 0);
	GetClassScriptDef()->Prop_AddBool("Cut Off Audio On UnTrigger", m_forceAudioToCutOffOnUnTrigger, 0);
	GetClassScriptDef()->Prop_AddBool("Fade Out When Untriggered", m_fadeOutOnUntrigger, 0);
	GetClassScriptDef()->Prop_AddFlt("Fade Out Time", m_fadeOutTime, 0, 10.0f, 1e38f);
}
