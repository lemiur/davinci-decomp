// Line table: IGridPuzzle.h, INewGuiManager.h, ICameraControl.h, StdDynArray.hpp, InstanceManager.h
#include "IGridPuzzle.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "PuzzleHUD.h"
#include "ICameraControl.h"
#include "StdMathTrig.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"



 
GUI_IMPLEMENT_SCRIPT(IGridPuzzle, IEntity)







IGridPuzzle::IGridPuzzle()
{
	m_active = 0;
	managerFlags |= 0x408;
	m_topTrigger = 0;
	m_bottomTrigger = 0;
	m_textPrompt = 0;
	m_triggerOnComplete = 0;
	m_highlight = 0;
	m_currentIndex = 0;
	m_ticks = 0;
	m_pPuzzleHint = 0;
	m_elasped = 0.0f;
	m_bTopTriggered = 0;
	m_bBottomTriggered = 0;
	m_autoCheckpointSave = true;
	for (int i = 0; i < 7; i++)
		m_promptItem[i] = 0;
}

IGridPuzzle::~IGridPuzzle()
{
	m_letterGrid.Clear();
	for (int i = 0; i < 7; i++)
		m_promptItem[i] = 0;
}

bool IGridPuzzle::Init()
{
	if (IObject::Init() == false) {
		return false;
	}



	return (unsigned char)IDaVinciGameShell::m_instance->LoadXMLFile("interfc\\front_end\\xml\\pause\\grid_puzzle.xml", true) != 0;




}

// UNWRITTEN: void IGridPuzzle::InitInLevel()
// {
//   TText text;
//   TString m_gridText;
//   TNewGui* gui;
//   int counter;
//   TString character;
//   int i;
//   char c;
//   TString letter;
//   int i;
//   TString letter;



























// }

// UNWRITTEN: void IGridPuzzle::LoadGridText()
// {
//   TText text;
//   TString m_gridText;
//   TNewGui* gui;
//   int counter;
//   TString character;
//   int i;
//   char c;
//   TString letter;
//   int i;
//   TString letter;



























// }





















bool IGridPuzzle::SerializeSaveGame(TArchive& archive)
{
	if (!m_bTopTriggered) m_bTopTriggered = (m_topTrigger->m_triggerFlags & 0x80000000) != 0; bool bTop = m_bTopTriggered;
	if (!m_bBottomTriggered) m_bBottomTriggered = (m_bottomTrigger->m_triggerFlags & 0x80000000) != 0; bool bBottom = m_bBottomTriggered;

	archive << bTop;
	archive << bBottom;

	m_bTopTriggered = bTop;
	m_bBottomTriggered = bBottom;

	return IObject::SerializeSaveGame(archive);
}

// UNWRITTEN: void IGridPuzzle::Trigger()
// {
//   TVector2 rp;
//   unsigned char triggered;
//   int offset;
























































































// }

void IGridPuzzle::UnTrigger() // NONMATCHING: register coloring only - retail keeps this=s0, shell/gui/valid=s1, item=s2; b52 allocates this=s2, gui/valid=s0, item=s1 (64/88 insns aligned, same calls/CFG/referents/lines, branch offsets shift); no authentic source lever found, permuter unavailable
{
	m_active = 0;
	TNewScreenItem* screenItem = rtti_cast<TNewScreenItem>(IDaVinciGameShell::m_instance->GetGui(TIDStringLiteral("grid_puzzle"))->FindItem(TIDStringLiteral("grid_puzzle")));
	if (screenItem)
		screenItem->SetVisible(false);
	TPuzzleHUDManager::GetHUD()->Hide(true);
	IDaVinciGameShell::m_instance->CloseGameHud(TIDStringLiteral("grid_puzzle"));
	Ghost();
	m_textPrompt->SetText(*m_prompt);
	IObject* camera = TGO::GetCamera();
	camera->UnGhost();
}












// UNWRITTEN: void IGridPuzzle::Tick(const TGTickParams& params)
// {
//   unsigned char valid;
//   TString solution;
//   TText solText;
//   INPUT_STREAM stream;
//   TString c;
//   TVector2 rp;






































































// }

int IGridPuzzle::SelectKey() // NONMATCHING: clamp delay slot - retail fills the bgez delay slot with the Length load and retargets the branch to 0x12c, b52 leaves a nop (352 bytes vs 348, 73/88 words); reversed compare, local and ternary spellings tried
{
	int nextKey = m_currentIndex;
	INPUT_STREAM stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;
	if (TGO::GetButton(COMMAND_UI_LEFT, stream, true) || TGO::GetControl(COMMAND_LEFT, stream) < -0.5f)
	{
		nextKey -= 1;
	}
	if (TGO::GetButton(COMMAND_UI_RIGHT, stream, true) || TGO::GetControl(COMMAND_RIGHT, stream) > 0.5f)
	{
		nextKey += 1;
	}
	if (TGO::GetButton(COMMAND_UI_UP, stream, true) || TGO::GetControl(COMMAND_FORWARD, stream) > 0.5f)
	{
		nextKey -= 5;
	}
	if (TGO::GetButton(COMMAND_UI_DOWN, stream, true) || TGO::GetControl(COMMAND_BACKWARD, stream) < -0.5f)
	{
		nextKey += 5;
	}
	if (nextKey < 0) nextKey = 0; else if (nextKey > m_letterGrid.Length() - 1) nextKey = m_letterGrid.Length() - 1;
	return nextKey;
}

void IGridPuzzle::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_IGridPuzzleScriptDef.Prop_AddStr("Solution Text", m_solutionText, 0);
	__s_IGridPuzzleScriptDef.Prop_AddIDStr("Grid Text", m_gridTextString, 0);
	__s_IGridPuzzleScriptDef.Prop_AddInst("Trigger On Complete", m_triggerOnComplete, 0);
	__s_IGridPuzzleScriptDef.Prop_AddInst("Puzzle Hint Object", m_pPuzzleHint, 0);
	__s_IGridPuzzleScriptDef.Prop_AddInst("Top Shield Trigger", m_topTrigger, 0);
	__s_IGridPuzzleScriptDef.Prop_AddInst("Bottom Shield Trigger", m_bottomTrigger, 0);
}
