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

IGridPuzzle::~IGridPuzzle() // NONMATCHING: needs out-of-line IEntity::~IEntity (IEntity.h declares no destructor; the implicit one inlines)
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

// UNWRITTEN: int IGridPuzzle::SelectKey()
// {
//   int nextKey;
//   INPUT_STREAM stream;


















// }

// UNWRITTEN: void IGridPuzzle::Prop_Serialize()
// {







// }
