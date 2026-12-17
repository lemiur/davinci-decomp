// Line table: IPianoPuzzle.h, StdDynArray.hpp, InstanceManager.h
#include "IPianoPuzzle.h"
#include "InstanceManager.h"
#include "PuzzleHUD.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "StdMathTrig.h"
#include "GMMesh.h"
#define PROP_ADD_INST(DEF, NAME, MEMBER, TYPE) { TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(TYPE::GetRTTI()); p = (DEF).__Prop_AddInst(NAME, *(int*)&(MEMBER), false, 0, aTypes); } p->nSlayEdPropType = 2; } // macro name invented: the recorded home of this property macro is not reconstructed
#include "bindstrings.h"
struct TNoteBinding
{
	char* m_note;
	COMMAND m_cmd;
};
TNoteBinding noteCommands[8] =
{
	{ "C", COMMAND_UI_LEFT },
	{ "D", COMMAND_UI_DOWN },
	{ "E", COMMAND_UI_RIGHT },
	{ "F", COMMAND_UI_UP },
	{ "G", COMMAND_PUNCH },
	{ "A", COMMAND_USE },
	{ "B", COMMAND_KICK },
	{ "C+", COMMAND_JUMP },
};
static inline void Prop_AddPianoHint(TScriptDef& def, const char* name, int& field) { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IPuzzleHint::GetRTTI()); def.__Prop_AddInst(name, field, false, 0, aTypes); }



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

void IPianoPuzzle::Prop_Serialize()
{
	int i; IObject::Prop_Serialize();
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Camera", m_camera, IObject)
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Trigger When Completed", m_completedTrigger, IObject)
	PROP_ADD_INST(__s_IPianoPuzzleScriptDef, "Trigger When Exited", m_exitTrigger, IObject)
	{ Prop_AddPianoHint(__s_IPianoPuzzleScriptDef, "Puzzle Hint Object", *(int*)&m_pPuzzleHint); }
	__s_IPianoPuzzleScriptDef.Prop_AddStr("Music Sheet XML", m_musicSheet, 0);











	static char* keyNames[8] = { "Key 1", "Key 2", "Key 3", "Key 4", "Key 5", "Key 6", "Key 7", "Key 8" };
	for (i = 0; i < 8; i++)
	{
		{ const char* name = keyNames[i]; { TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IPianoPuzzleScriptDef.__Prop_AddInst(name, *(int*)&m_note[i].m_trigger, false, 0, aTypes); } p->nSlayEdPropType = 2; } }
	}
}

bool IPianoPuzzle::Init()
{
	if (!IObject::Init())
		return false;

	if (IDaVinciGameShell::m_instance->LoadXMLFile("interfc\\front_end\\xml\\pause\\piano_greensleeves.xml", true) == false)
	{

		return false;
	}

	Ghost();

	static char* soundFX[8] = { "piano_c", "piano_d", "piano_e", "piano_f", "piano_g", "piano_a2", "piano_b2", "piano_c2" }; for (int i = 0; i < 8; i++)
	{
		m_note[i].m_state = 0;











		m_note[i].m_sound.m_params.m_b3D = false;
		m_note[i].m_sound.Init(soundFX[i], 0);
		m_note[i].m_sound.m_fadeOutTime = 0.25f;
	}

	return true;
}

void IPianoPuzzle::InitInLevel()
{
	TNewGui* gui = IDaVinciGameShell::GetInstance()->GetGui(TIDStringLiteral("piano_greensleeves")); if (gui)
	{
		TNewScreenItem* pianoNotes = gui->FindItem(TIDStringLiteral("Notes"));

		TArray<TNewScreenItem*> notes;
		notes.Add(pianoNotes->m_dChildList);

		int i = 0; while (i < notes.Length())
		{
			TIDString name = notes[i]->m_name;
			TSheetNote note; unsigned char found; int j;

			found = false;
			note.m_screenItem = (TColoredTexture*)notes[i]; for (j = 0; j < 8; j++)
			{
				if (name == TIDStringLiteral(noteCommands[j].m_note))
				{
					found = true;
					note.m_notes = 1 << j;
					note.m_time = 1.0f;
					break;
				}
			}

			if (found)
				m_sheetNotes.Add(note);




			i++; }
	}

	for (int i = 0; i < 8; i++)
	{
		if (m_note[i].m_trigger)
			m_note[i].m_matrix = m_note[i].m_trigger->Mtx_GetWorld();
	}
}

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
		m_sheetNotes[i].m_screenItem->m_color.m_trgba = TRGBA(1.0f, 0.0f, 0.0f, 0.0f);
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

void IPianoPuzzle::Trigger() // NONMATCHING: FindItem receiver not held in a callee-saved register (72/79 words, 312 vs 316 bytes)
{
	IDaVinciGameShell::GetInstance()->ShowForegroundGui(TIDStringLiteral(*m_musicSheet));
	TPuzzleHUDManager::GetHUD()->Show("PianoPuzzle", true, false, false, false);

	unsigned char valid = 0;
	if (m_pPuzzleHint)
	{
		valid = m_pPuzzleHint->IsHintValid();
	}

	if (!valid)
	{
		TButtonPrompt* prompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::m_instance->m_gui->FindItem(TIDStringLiteral("ppHint")));
		if (prompt)
			prompt->SetHierarchyVisible(false);
	}

	ResetPiano();

	UnGhost();
	SendTrigger(m_camera, false);
}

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
