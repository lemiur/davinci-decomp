#ifndef IPIANOPUZZLE_H
#define IPIANOPUZZLE_H

#include "IEntity.h"
#include "Types_Instance.h"
#include "INewGuiManager.h"
#include "NewAudio.h"
#include "StdMathMatrix.h"

class IPuzzleHint;
class IPianoPuzzle : public IEntity
{
public:
	PROPERTY_RTTI(IPianoPuzzle, IEntity) virtual bool IsEditorType() const { return true; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void InitInLevel();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);

	struct TSheetNote
	{
		int m_keyMask; // +0x00 (name invented: 1 << key index)
		float m_time; // +0x04 (name invented)
		TColoredTexture* m_texture; // +0x08 (name invented)
		TSheetNote(int keyMask, float time, TColoredTexture* texture) : m_keyMask(keyMask), m_time(time), m_texture(texture) { }
	};

	class TNote
	{
	public:
		int m_state; // +0x00 (name invented: 0 idle, 1 playing)
		unsigned char unk04[12]; // +0x04..+0x10: unknown members
		TAudioItemManaged m_sound; // +0x10 (name invented)
		IObject* m_trigger; // +0xe0 (name invented)
		TMatrix4 m_matrix; // +0xf0 (name invented)
		float m_timer; // +0x130 (name invented)
		unsigned char unk134[12]; // +0x134..+0x140: unknown members
	};

	IObject* m_completedTrigger;
	IObject* m_exitTrigger;
	IObject* m_camera;
	IPuzzleHint* m_pPuzzleHint;
	TString m_musicSheet;
	unsigned char unk1F4[12]; // +0x1f4..+0x200: unknown members
	TNote m_note[8];
	unsigned char m_readyToCheckNotes;
	unsigned char m_playedRightNotes;
	unsigned int m_notesPlayed;
	unsigned int m_notesReleased;
	unsigned char m_failed;
	float m_timer;
	unsigned char m_puzzleStarted;
	unsigned int m_score;
	TArray<TSheetNote> m_sheetNotes;
	int m_currentNote;
	void ResetPiano();
	IPianoPuzzle();
};

#endif // IPIANOPUZZLE_H
