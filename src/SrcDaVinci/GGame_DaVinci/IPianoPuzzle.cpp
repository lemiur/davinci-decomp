// Line table: IPianoPuzzle.h, StdDynArray.hpp, InstanceManager.h
#include "IPianoPuzzle.h"
#include "InstanceManager.h"
#include "PuzzleHUD.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "StdMathTrig.h"
#include "GMMesh.h"
#define PROP_ADD_INST(DEF, NAME, MEMBER, TYPE) { TArray<TTypeInfoPrim> aTypes; aTypes.Add(TYPE::GetRTTI()); (DEF).__Prop_AddInst(NAME, *(int*)&(MEMBER), false, 0, aTypes)->nSlayEdPropType = 2; } // macro name invented: the recorded home of this property macro is not reconstructed






















GUI_IMPLEMENT_SCRIPT(IPianoPuzzle, IEntity)
IPianoPuzzle::IPianoPuzzle()
{
	managerFlags |= 0x100008;
	m_completedTrigger = 0;
	m_exitTrigger = 0;
	m_camera = 0;
	m_currentNote = 0;
	m_score = 0;


	m_pPuzzleHint = 0; Sleep_Allow(false);

	for (int i = 0; i < 8; i++)
	{
		m_note[i].m_trigger = 0;
		m_note[i].m_state = 0;
	}
}
void IPianoPuzzle::Prop_Serialize() // NONMATCHING: property-macro scheduling/line attribution differs; 46/225 words aligned
{
	int i; IObject::Prop_Serialize();
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Camera", m_camera, IObject)
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Trigger When Completed", m_completedTrigger, IObject)
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Trigger When Exited", m_exitTrigger, IObject)
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Puzzle Hint Object", m_pPuzzleHint, IPuzzleHint)
	__s_IPianoPuzzleScriptDef.Prop_AddStr("Music Sheet XML", m_musicSheet, 0);











	static char* keyNames[8] = { "Key 1", "Key 2", "Key 3", "Key 4", "Key 5", "Key 6", "Key 7", "Key 8" };
	for (i = 0; i < 8; i++)
	{
		PROP_ADD_INST(__s_IPianoPuzzleScriptDef, keyNames[i], m_note[i].m_trigger, IObject)
	}
}

// UNWRITTEN: unsigned char IPianoPuzzle::Init()
// {
//   int i;
//   char* soundFX[8];





























// }

// UNWRITTEN: void IPianoPuzzle::InitInLevel()
// {
//   TNewGui* gui;
//   TNewScreenItem* pianoNotes;
//   TArray notes;
//   int i;
//   TSheetNote note;
//   unsigned char found;
//   int j;
//   int i;






























// }

// UNWRITTEN: void IPianoPuzzle::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   TButtonPrompt* prompt;
//   TButtonPrompt* hintPrompt;
//   unsigned int notesPlaying;
//   int i;
//   TNote& note;
//   TMatrix4 mtx;
//   TSheetNote& currentNote;
//   TButtonPrompt* prompt;













































































































































































// }




void IPianoPuzzle::PostRender(const TGRenderParams& params) { }

void IPianoPuzzle::ResetPiano()
{
	m_puzzleStarted = 0;

	m_currentNote = 0;

	m_score = 0;

	for (int i = 0; i < m_sheetNotes.Length(); i++)
		m_sheetNotes[i].m_texture->m_color.m_trgba = TRGBA(1.0f, 0.0f, 0.0f, 0.0f);
	if (m_currentNote < m_sheetNotes.Length())
		m_timer = m_sheetNotes[m_currentNote].m_time;
	m_failed = 0;
	m_playedRightNotes = 0;
	m_readyToCheckNotes = 0;
	m_notesReleased = 0;
	m_notesPlayed = 0;

	for (int i = 0; i < 8; i++)
	{
		m_note[i].m_timer = 0.0f;
		m_note[i].m_state = 0;

		if (m_note[i].m_trigger)
			m_note[i].m_trigger->Mtx_SetWorld(m_note[i].m_matrix);
	}
}

// UNWRITTEN: void IPianoPuzzle::Trigger()
// {
//   unsigned char valid;



















// }

void IPianoPuzzle::UnTrigger()
{
	SendTrigger(m_camera, true);
	SendTrigger(m_exitTrigger, false);
	Ghost();

	IDaVinciGameShell* shell = IDaVinciGameShell::m_instance;
	shell->HideForegroundGui(TIDStringLiteral(*m_musicSheet));


	TPuzzleHUDManager::GetHUD()->Hide(true);

	for (int i = 0; i < 8; i++)
		if (m_note[i].m_trigger)
			m_note[i].m_trigger->Mtx_SetWorld(m_note[i].m_matrix);
}















void IPianoPuzzle::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList) { }
