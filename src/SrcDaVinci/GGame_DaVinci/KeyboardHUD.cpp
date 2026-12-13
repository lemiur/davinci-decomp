// Line table: KeyboardHUD.h, INewGuiManager.h, StdDynArray.hpp
#include "KeyboardHUD.h"
#include "IDaVinciGameShell.h"
#include "IDaVinciShell.h"
#include "Main.h"
#include "StdSimple.h"
#include "stdMemory.h"
#include "GO.h"
#include "EGInterface.h"
#include "EngineMain.h"










TKeyboardHUD::TKeyboardHUD(TNewGui* gui, TNewScreenItem* parent)
	: TGuiScreen(gui, parent)
{
	m_singlePrompt = 0;
	m_keyboard = 0;
	m_keyboardOnly = 0;
	m_keypad = 0; // QUIRK: m_keyboardPrompt (+0x8c) is left uninitialised by the original constructor
	m_alphaNumFrame = 0;
	m_alphaOnlyFrame = 0;
	m_numOnlyFrame = 0;
	m_currentKey = 0;
	m_currentSlot = 0;
	m_isActive = false;
	m_delayTime = 0.0f;
	m_nextKey = 0;
	m_elasped = 0.0f;
	m_maxCharSlots = 28;
	m_keypressed = false;
}

TKeyboardHUD::~TKeyboardHUD()
{
	// implicit member destruction: m_soundKeyMove, the three key strings,
	// then the three key arrays; base TGuiScreen last

}

void TKeyboardHUD::Init()
{
	m_singlePrompt = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("SlotA")));
	m_keyboardMode = KEYBOARD_CODES;
	LoadAlphaNumKeys();
	LoadAlphaOnlyKeys();
	LoadNumericOnlyKeys();
	m_alphaNumFrame = FindChild(TIDStringLiteral("AlphaNumFrame"));
	m_alphaOnlyFrame = FindChild(TIDStringLiteral("AlphaFrame"));
	m_numOnlyFrame = FindChild(TIDStringLiteral("NumFrame"));
	m_keyboardOnly = FindChild(TIDStringLiteral("KeyboardAlphaOnly"));
	m_keyboard = FindChild(TIDStringLiteral("KeyboardAlphaNum"));
	m_keypad = FindChild(TIDStringLiteral("Keypad"));


	m_soundKeyMove.name.Set("sfx\\%s", "keypad_move");
	m_soundKeyMove.Init(0);
}

void TKeyboardHUD::SetSpecialKeys()
{
	const char* language = *IStandard->base.pIF->pStaticParams->strLanguage_text;
	if (StrICmp(language, "french") == 0)
	{
		m_enterKey.Set("OK");
		m_spaceKey.Set("ESPACE");
		m_backKey.Set("EFF.");
	}
	else if (StrICmp(language, "italian") == 0)
	{
		m_enterKey.Set("INVIO");
		m_spaceKey.Set("SPAZIO");
		m_backKey.Set("CANC");
	}
	else if (StrICmp(language, "spanish") == 0)
	{
		m_enterKey.Set("OK");
		m_spaceKey.Set("ESPACIO");
		m_backKey.Set("ATRAS");
	}
	else
	{
		m_enterKey.Set("ENTER");
		m_spaceKey.Set("SPACE");
		m_backKey.Set("BACK");
	}
}

// UNWRITTEN: void TKeyboardHUD::LoadAlphaNumKeys()
// {
//   int i;
//   TString key;
//   char c;
//   TString text;
//   KeyPair temp;
//   KeyPair temp;
//   KeyPair temp;
//   KeyPair temp;




































// }
// UNWRITTEN: void TKeyboardHUD::LoadAlphaOnlyKeys()
// {
//   int i;
//   TString key;
//   char c;
//   TString text;
//   KeyPair temp;
//   KeyPair temp;
//   KeyPair temp;
//   KeyPair temp;





































// }
// UNWRITTEN: void TKeyboardHUD::LoadNumericOnlyKeys()
// {
//   int i;
//   TString key;
//   char c;
//   TString text;
//   KeyPair temp;
//   KeyPair temp;
//   KeyPair temp;



























// }

// UNWRITTEN: void TKeyboardHUD::Show(KeyboardMode keymode)
// {
//   TVector2 rp;
//   INewGuiManager* pManager;
//   int i;
//   int i;
//   int i;

















































// }

void TKeyboardHUD::Hide()
{
	m_isActive = false;
	m_currentKey = 0;
	m_singlePrompt->ClearText();
	if (m_keyboard)
	{
		m_keyboard->SetHierarchyVisible(false);
	}
	if (m_keypad)
	{
		m_keypad->SetHierarchyVisible(false);
	}
	if (m_keyboardOnly)
	{
		m_keyboardOnly->SetHierarchyVisible(false);
	}
	m_alphaNumFrame->SetHierarchyVisible(false);
	m_alphaOnlyFrame->SetHierarchyVisible(false);
	m_numOnlyFrame->SetHierarchyVisible(false);

	// The keyboard HUD is owned by the game shell while a level runs and
	// by the boot shell in every other mode.






	INewGuiManager* pManager = TManager_DaVinci::m_gameMode == GAME_MODE_GAME ? IDaVinciGameShell::m_instance : (INewGuiManager*)IDaVinciShell::GetSingleton();


	pManager->HideForegroundGui(TIDStringLiteral("keyboard_hud"));
}












char TKeyboardHUD::GetCharacterFromCurrentKey()
{
	if (m_keyboardMode == KEYBOARD_CODES)
	{
		return m_keys[m_currentKey].m_index;
	}
	if (m_keyboardMode == (KeyboardMode)1)
	{
		return m_alphaOnlyKeys[m_currentKey].m_index;
	}


	if (m_keyboardMode == (KeyboardMode)2) return m_numericOnlyKeys[m_currentKey].m_index;
	return 0;




}




























































// UNWRITTEN: void TKeyboardHUD::ProcessInput(COMMAND command)
// {
//   TString character;







































// }











// UNWRITTEN: void TKeyboardHUD::Tick(float elapsed)
// {



























































































































// }

// UNWRITTEN: void TKeyboardHUD::MoveAlphaNum()
// {
//   INPUT_STREAM stream;
//   int diff;
//   unsigned int diff;
//   TVector2 rp;
































































































// }

// UNWRITTEN: void TKeyboardHUD::MoveAlphaOnly()
// {
//   INPUT_STREAM stream;
//   int diff;
//   unsigned int diff;
//   TVector2 rp;























































































// }

// UNWRITTEN: void TKeyboardHUD::MoveNumericOnly()
// {
//   INPUT_STREAM stream;
//   TVector2 rp;














































































// }
TString* TKeyboardHUD::GetText()

{

	return m_singlePrompt ? &m_singlePrompt->m_text : 0;


}


// UNWRITTEN: /* static */ unsigned char TKeyboardHUDManager::Initialize()
// {










// }
