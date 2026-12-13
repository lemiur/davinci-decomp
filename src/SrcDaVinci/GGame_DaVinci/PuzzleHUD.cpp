// Line table: PuzzleHUD.h
#include "PuzzleHUD.h"
#include "IDaVinciGameShell.h"
#include "StdMathTrig.h"

TPuzzleHUDManager* TPuzzleHUDManager::m_instance;


TPuzzleHUD::TPuzzleHUD(TNewGui* gui, TNewScreenItem* parent)
	: TGuiScreen(gui, parent)
{
	m_puzzleControls = 0;
	m_puzzleFrame = 0;
	m_sideBars = 0;
	m_pointersOn = 0;
	m_isActive = false;
	m_cutSceneWasRunning = false;
}

void TPuzzleHUD::Init()
{
	m_puzzleControls = FindChild(TIDStringLiteral("PuzzleControls"));

	m_puzzleFrame = FindChild(TIDStringLiteral("PuzzleFrame"));
	m_sideBars = FindChild(TIDStringLiteral("SidePanels"));
	m_pointersOn = FindChild(TIDStringLiteral("OnPointers"));
}

void TPuzzleHUD::Show(const char* puzzleName, bool modal, bool pauseGame, bool ignorePauseScan, bool disableControllerInput)
{
	TIDString puzzle_id = TIDStringLiteral("puzzle_hud");
	if (!IDaVinciGameShell::m_instance->IsGameHudActive(puzzle_id))
	{
		unsigned int flags;
		IDaVinciGameShell::m_instance->ShowForegroundGui(puzzle_id);

		SetHierarchyVisible(true);
		TNewScreenItem* si;
		m_puzzleControls->SetHierarchyVisible(false);
		m_puzzleFrame->SetChildrenAlpha(0.0f);
		m_sideBars->SetChildrenAlpha(0.0f);
		m_pointersOn->SetChildrenAlpha(0.0f);

		TString pName(puzzleName);

		if (pName != "")
		{
			m_currentPuzzle.Set(puzzleName);
			if ((si = FindChild(TIDStringLiteral(puzzleName))) != 0)
				si->SetHierarchyVisible(true);
		}

		m_isActive = true;

		if (modal)
		{
			flags = 2;
			if (pauseGame)
				flags = 1;
			if (ignorePauseScan)
				flags |= 8;
			if (disableControllerInput)
				flags |= 4;

			IDaVinciGameShell::m_instance->OpenGameHud(GetParentGui(), flags);
		}
		else
		{
			StartTransitionIn();
		} }
}

void TPuzzleHUD::Hide(bool modal)
{
	SetHierarchyVisible(false);
	m_isActive = false;

	if (modal)
	{
		IDaVinciGameShell::m_instance->CloseGameHud(GetParentGui());
	}
	else
	{
		StartTransitionOut();
	}
}

// void TPuzzleHUD::Tick(float elapsed) // NONMATCHING: needs static unsigned char TGO::Cine_IsCutsceneRunning() in GO.h
// {
// 	TNewScreenItem* si;
// 	TNewScreenItem* puzzleHud;
// 	TGuiScreen::Tick(elapsed);
// 	if (TGO::Cine_IsCutsceneRunning() && m_isActive)
// 	{
// 		SetHierarchyVisible(false);
// 		m_cutSceneWasRunning = true;
// 	}
// 	else if (!TGO::Cine_IsCutsceneRunning() && m_cutSceneWasRunning)
// 	{
// 		si = FindChild(TIDStringLiteral("PuzzleHudFrame"));
// 		if (si)
// 			si->SetHierarchyVisible(true);
// 		puzzleHud = FindChild(TIDStringLiteral(m_currentPuzzle.GetBufPtr()));
// 		if (puzzleHud)
// 			puzzleHud->SetHierarchyVisible(true);
// 		m_cutSceneWasRunning = false;
// 	}
// }

void TPuzzleHUD::StartTransitionIn()
{
	TGuiScreen::StartTransitionIn();
	m_transitionTime = 0.5f;
	m_puzzleFrame->SetChildrenAlpha(0.0f);
	m_sideBars->SetChildrenAlpha(0.0f);
	m_pointersOn->SetChildrenAlpha(0.0f);
}

void TPuzzleHUD::StartTransitionOut()
{

	m_transitionTime = 0.5f;
	m_puzzleFrame->SetChildrenAlpha(1.0f);
	m_sideBars->SetChildrenAlpha(1.0f);
	m_pointersOn->SetChildrenAlpha(1.0f);
}

void TPuzzleHUD::OnTransitionInCompleted()
{
	m_puzzleFrame->SetChildrenAlpha(1.0f);
	m_sideBars->SetChildrenAlpha(1.0f);
	m_pointersOn->SetChildrenAlpha(1.0f);
}

void TPuzzleHUD::OnTransitionOutCompleted()
{
	IDaVinciGameShell* shell = IDaVinciGameShell::m_instance; shell->HideForegroundGui(TIDStringLiteral("puzzle_hud"));
}

void TPuzzleHUD::TransitionTick(float elapsed) // NONMATCHING: register allocation differs ($f2/$f3 rotation), same CFG/calls/constants
{
	TGuiScreen::TransitionTick(elapsed);

	if (m_transitionState == TRANSITION_IN)
	{
		float t1Time = 0.5f * m_transitionTime;
		float t2Time = 0.75f * m_transitionTime;

		if (m_totalElapsed <= t1Time)
		{
			m_puzzleFrame->SetChildrenAlpha(MClamp(m_totalElapsed / t1Time, 0.0f, 1.0f));
		}
		else if (m_totalElapsed <= t2Time)
		{
			t1Time = MClamp((m_totalElapsed - t1Time) / (t2Time - t1Time), 0.0f, 1.0f);
			m_puzzleFrame->SetChildrenAlpha(t1Time);
			m_sideBars->SetChildrenAlpha(t1Time);
		}
		else if (m_totalElapsed <= m_transitionTime)
		{
			t2Time = MClamp((m_totalElapsed - t2Time) / (m_transitionTime - t2Time), 0.0f, 1.0f);
			m_puzzleFrame->SetChildrenAlpha(t2Time);
			m_sideBars->SetChildrenAlpha(1.0f);
			m_pointersOn->SetChildrenAlpha(t2Time);
		}
	}
	else if (m_transitionState == TRANSITION_OUT)
	{
		float t1Time = 0.5f * m_transitionTime;
		float t2Time = 0.75f * m_transitionTime;

		if (m_totalElapsed <= t1Time)
		{
			m_pointersOn->SetChildrenAlpha(1.0f - MClamp(m_totalElapsed / t1Time, 0.0f, 1.0f));
		}
		else if (m_totalElapsed <= t2Time)
		{
			t1Time = MClamp((m_totalElapsed - t1Time) / (t2Time - t1Time), 0.0f, 1.0f);
			m_pointersOn->SetChildrenAlpha(1.0f - t1Time);
			m_sideBars->SetChildrenAlpha(1.0f - t1Time);
		}
		else if (m_totalElapsed <= m_transitionTime)
		{
			t2Time = MClamp((m_totalElapsed - t2Time) / (m_transitionTime - t2Time), 0.0f, 1.0f);
			m_pointersOn->SetChildrenAlpha(1.0f - t2Time);
			m_sideBars->SetChildrenAlpha(0.0f);
			m_puzzleFrame->SetChildrenAlpha(1.0f - t2Time);
		}
	}











}


bool TPuzzleHUDManager::Initialize()
{
	TNewScreenItem* item;
	TPuzzleHUDManager* manager = new TPuzzleHUDManager; m_instance = manager;
	manager->m_gui = IDaVinciGameShell::m_instance->GetGui("Puzzle_hud"); if (manager->m_gui) { item = manager->m_gui->FindItem("Puzzle_hud"); manager->m_hud = item && item->IsTypeOf(TPuzzleHUD::GetRTTI()) ? (TPuzzleHUD*)item : 0; } unsigned int success = manager->m_hud != 0; if (!success) {

		delete m_instance;
		m_instance = 0; }

	return m_instance != 0;
}
