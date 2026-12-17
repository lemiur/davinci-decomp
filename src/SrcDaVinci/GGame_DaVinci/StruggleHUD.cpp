// Line table: StruggleHUD.h
#include "StruggleHUD.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "PuzzleHUD.h"
#include "StdMathTrig.h"
#include "GMMesh.h"
#include "ShellGameScreen.h"
#include "DaVinciCommonHUD.h"





TAttackButtonIcon::TAttackButtonIcon(TNewGui* gui, TNewScreenItem* parent)
	: TButtonIcon(gui, parent), m_buttonGlow(0)
{
}

void TAttackButtonIcon::Init()
{
	TTextureScreenItem::Init();
	AddButton("x");
	AddButton("y");
	AddButton("a");
	AddButton("b");
	m_buttonGlow = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("Glow")));

























































}
TDefendButtonIcon::TDefendButtonIcon(TNewGui* gui, TNewScreenItem* parent)
	: TAttackButtonIcon(gui, parent)
{
}








































TStruggleHUD::TStruggleHUD(TNewGui* gui, TNewScreenItem* parent) // NONMATCHING: implicit TString/TArray construction scheduling differs (50/57 words, same size)
	: TGuiScreen(gui, parent) { m_isDirectorInteractive = false; m_active = false; m_displaySplash = false; m_paused = false; m_currentResult = 0; m_mode = (TGrappleGUIMode)0; m_modeTime = 0.0f; m_currentDefenseButton = 0; m_lastDefenseButtonHit = false; m_cmdString.m_numCommands = 0; m_hubSpark = 0; m_attackSpark = 0; m_greenTallySpark = 0; m_redTallySpark = 0; m_buddySplash = 0; m_buttonArrow = 0; m_throwArrow = 0; m_defendButton = 0; m_inputActive = false; m_mouseSlopTime = 0.25f; m_lockOutControl = false; m_healthBar = 0; m_validCmd = -1; m_attackHudElapsed = 0.0f; m_counterElapsed = 0.0f; m_attackMoveTime = 0.0f; m_lineScale = 0.0f; m_prevScale = 0.0f; m_bottomLineOffset = 0; m_maxArrowOffset = 0; m_dotCounter = 0; m_attackButtonCounter = 0; m_sizeOfAttackString = 0; m_bottomLine = 0; m_leftArrow = 0; m_rightArrow = 0; m_finishedAnimating = false;





}

// UNWRITTEN: void TStruggleHUD::Init()
// {
//   TString buttonName;
//   int i;
//   int i;



















































































































// }




// UNWRITTEN: void CheckButtonInput(bool&, bool&, INPUT_STREAM hit, COMMAND miss, bool stream, float cmd, float paused)
// {
//   TNewGui* gameScreen;


















































































































































// }


void TStruggleHUD::Pause(bool lockOut, int validCmd)
{
	m_paused = true;
	m_lockOutControl = lockOut;
	m_validCmd = validCmd;
}

void TStruggleHUD::Unpause()
{
	m_paused = false;
	m_lockOutControl = false;
	m_validCmd = -1;
}

// UNWRITTEN: void TStruggleHUD::Tick(float elapsed)
// {
//   TNewScreenItem* button;
//   INPUT_STREAM stream;
//   TNewGui* gameScreen;
//   TVector2 sparkRenderPos;
//   TString currentButton;
//   TNewScreenItem* button;
//   TVector2 sparkPos;
//   unsigned char hit;
//   unsigned char miss;
//   int i;
//   unsigned char hit;
//   unsigned char miss;
//   COMMAND cmd;
//   TVector2 sparkPos;
//   TVector2 sparkPos;
//   unsigned char hit;
//   unsigned char miss;
//   COMMAND cmd;
//   int i;



































































































































































































































































































































































































// }

void TStruggleHUD::Open(bool)
{
	TDaVinciCommonHUDManager::m_instance->m_hud->Hide(false);
	m_active = true;
	m_mode = (TGrappleGUIMode)0;
	m_currentResult = 0;
	SetHierarchyVisible(true);
	m_modes->SetHierarchyVisible(false);
	m_defenseInfo->SetHierarchyVisible(false);
	m_hubInfo->SetHierarchyVisible(true);
	m_hubSpark->SetVisible(false);
	m_buddySplash->SetVisible(false);
	if (m_hubInfo->m_fadeTime <= 0.0f)
		m_hubInfo->StartFade(0.5f, 0.0f, 1.0f, false, false);
	IDaVinciGameShell::GetInstance()->ShowForegroundGui(TIDStringLiteral(*m_foregroundGUI));










	



	m_throwArrow->SetHierarchyVisible(false);
}

void TStruggleHUD::Close()
{
	m_active = false;
	if (m_buddySplash)
	{
		m_buddySplash->Reset(-1.0f);
		m_buddySplash->SetVisible(false);
	}
	SetHierarchyVisible(false);
	IDaVinciGameShell::GetInstance()->HideForegroundGui(TIDStringLiteral(*m_foregroundGUI));
	m_healthBar = rtti_cast<TDaVinciHealthBar>(IDaVinciGameShell::GetInstance()->GetGui(TIDStringLiteral("info_hud"))->FindItem("HealthBar"));
	if (m_healthBar)
		m_healthBar->UntriggerHealthBar();
}



// UNWRITTEN: void TStruggleHUD::EnterAttackMode(float time, const TGrappleGUICmdString& cmdString)
// {
//   TNewScreenItem* atkBtnElements;
//   TVector2 buttonRenderPos;
//   int btnSize;
//   int btnOffset;
//   int i;
//   int i;
//   int offset;
//   int i;
//   TString attackDot;


































































// }

// UNWRITTEN: void TStruggleHUD::AnimateAttackHUD(float elapsed)
// {
//   int hoffset;
//   int hoffset;
//   TVector2 bp;
























































// }

// UNWRITTEN: void TStruggleHUD::EnterShoveMode()
// {
































// }

// UNWRITTEN: void TStruggleHUD::EnterEscapeMode()
// {
//   TNewScreenItem* escapeButton;
//   TNewScreenItem* stealthButton;










































// }

// UNWRITTEN: void TStruggleHUD::EnterStealthMode(bool showText)
// {
//   TNewScreenItem* escapeButton;
//   TNewScreenItem* stealthButton;







































// }

// UNWRITTEN: void TStruggleHUD::EnterDefendMode(int numberOfButtons)
// {
//   int i;
//   int i;































































// }

// UNWRITTEN: void TStruggleHUD::AnimateSmallBarHUD(float elapsed)
// {





















// }

void TStruggleHUD::DisplayDefendButton(float time, int cmd) // NONMATCHING: branch-to-body shape of the command chain differs (37/55 words, 212 vs 220 bytes)
{
	m_currentCmd = 0;
	m_modeTime = time;
	TDefendButtonIcon* button = m_defendButton; switch (cmd) { case COMMAND_PUNCH: button->SetTextureIndex(0); break; case COMMAND_JUMP: button->SetTextureIndex(1); break; case COMMAND_USE: button->SetTextureIndex(2); break; case COMMAND_KICK: button->SetTextureIndex(3); break; } button->SetVisible(true); button->m_buttonGlow->SetHierarchyVisible(false);

	m_cmdString.m_commands[0] = cmd;
}



































void TStruggleHUD::LeaveMode()
{
	m_modes->SetHierarchyVisible(false);
	m_hubInfo->SetHierarchyVisible(true);
	m_hubInfo->SetChildrenAlpha(1.0f);
	m_hubSpark->SetVisible(false);
	m_buddySplash->SetVisible(false);
	m_defenseInfo->SetHierarchyVisible(false);
	m_modeTime = 0.0f;
}



bool TStruggleHUDManager::Initialize() // NONMATCHING: 7/66 words; manager temporary/frame differs (240 vs 264 bytes)
{

	TStruggleHUDManager* manager = new TStruggleHUDManager(); m_instance = manager;
	manager->m_gui = IDaVinciGameShell::m_instance->GetGui("struggle_hud"); if (manager->m_gui) manager->m_hud = rtti_cast<TStruggleHUD>(manager->m_gui->FindItem("struggle_hud")); bool success = manager->m_hud; if (success) manager->m_hud->SetHierarchyVisible(false);

	if (!success) { delete m_instance;
		m_instance = 0; }

	return m_instance != 0;
}



































void TStruggleHUDManager::Tick(float) { }
