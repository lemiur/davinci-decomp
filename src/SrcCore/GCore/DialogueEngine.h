#ifndef DIALOGUEENGINE_H
#define DIALOGUEENGINE_H

#include "StdDynArray.h"

class IObject;
class ICharacter;
class TAudioItem;
class TPhonemeData;
class TString;

// TDialoguePlaying -- One dialogue line that is playing.
class TDialoguePlaying
{
public:
	int Thread;
	short Index;
	short Return;
	float StartTime;
	float StopTime;
	float ErrorTime;
	float Elapsed;
	float AudioLatency;
	IObject* Actor;
	TAudioItem* pAudioItem;
	TPhonemeData* Phonemes;
};

// TDialogueEngine -- Plays scripted dialogue. Only the members used so far are declared.
class TDialogueEngine
{
public:
	void SkipDialog(bool bTriggerEvents);
	int PlayDialog(IObject* pObject, const TString& type, const TString& lineTag, const TString& listenerTag, const TString& speakerTag, const TString& text);
	void ClearTypeTimer(ICharacter* pCharacter, const TString& type);
	void SetThreadFlags(int thread, int flags);
	void StopDialogLine(int thread, bool bImmediatelyStopAudio);
	bool IsThreadPlaying(int thread);
	int FindPlayingThread(int thread);

	unsigned char unk0[0x130]; // m_talker through Lines
	TArray<TDialoguePlaying> Playing; // +0x130
	unsigned char unk13c[0x1b0 - 0x13c]; // Queued onward
};

#endif
