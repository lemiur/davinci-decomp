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
	m_keyboardMode = KEYBOARD_ALPHANUM;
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

void TKeyboardHUD::LoadAlphaNumKeys()
{
	for (int i = 0; i < 39; ++i)
	{
		TString key;
		char c;
		TString text;



		if (i < 26) c = 'a' + i; else c = '0' + i % 26;
		key.Set("Key%c", c);
		SetSpecialKeys();
		if (i == 36)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyBack")));
			temp.m_index = 33; text = m_backKey;
			m_keys.Add(temp);
		}
		else if (i == 37)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeySpace")));
			temp.m_index = 64; text = m_spaceKey;
			m_keys.Add(temp);
		}
		else if (i == 38)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyEnter")));
			temp.m_index = 35; text = m_enterKey;
			m_keys.Add(temp);
		}
		else
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(key.GetBufPtr()));
			temp.m_index = c; text.Set("%c", c);
			m_keys.Add(temp);
		}
		if (i < 26)
			text.ToUpper();
		m_keys[i].m_key->SetText(*text);
	}

	if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "spanish") == 0)
	{
		m_keys[36].m_key->m_horizontalOffset = -5.0f;
	}
}
void TKeyboardHUD::LoadAlphaOnlyKeys()
{
	for (int i = 0; i < 29; ++i)
	{
		TString key;
		char c = 0;
		TString text;
		if (i < 26)
			c = 'a' + i;
		key.Set("KeyOnly%c", c);
		SetSpecialKeys();
		if (i == 26)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyOnlyBack")));
			temp.m_index = 33; text = m_enterKey; // QUIRK: the Back key displays the Enter label
			m_alphaOnlyKeys.Add(temp);
		}
		else if (i == 27)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyOnlySpace")));
			temp.m_index = 64; text = m_spaceKey;
			m_alphaOnlyKeys.Add(temp);
		}
		else if (i == 28)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyOnlyEnter")));
			temp.m_index = 35; text = m_enterKey;
			m_alphaOnlyKeys.Add(temp);
		}
		else
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(key.GetBufPtr()));
			temp.m_index = c; text.Set("%c", c);
			m_alphaOnlyKeys.Add(temp);
		}
		if (i < 26)
		{
			text.ToUpper();
		}
		m_alphaOnlyKeys[i].m_key->SetText(*text);
	}

	if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "spanish") == 0)
	{
		m_alphaOnlyKeys[27].m_key->m_horizontalOffset = -5.0f;
	}

}
void TKeyboardHUD::LoadNumericOnlyKeys()
{
	for (int i = 0; i < 12; ++i)
	{
		TString key;
		char c = 0;
		TString text;
		if (i < 10)
			c = '0' + i;
		key.Set("Keypad%c", c);
		SetSpecialKeys();
		if (i == 10)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeypadBack")));
			temp.m_index = 33; text = m_backKey;
			m_numericOnlyKeys.Add(temp);
		}
		else if (i == 11)
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeypadEnter")));
			temp.m_index = 35; text = m_enterKey;
			m_numericOnlyKeys.Add(temp);
		}
		else
		{
			KeyPair temp; temp.m_key = rtti_cast<TAsciiTextScreenItem>(FindChild(key.GetBufPtr()));
			temp.m_index = c; text.Set("%c", c);
			m_numericOnlyKeys.Add(temp);
		}
		m_numericOnlyKeys[i].m_key->SetText(*text);
	}

	if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "spanish") == 0)
	{
		m_numericOnlyKeys[10].m_key->m_horizontalOffset = -5.0f;
	}
}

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
	if (m_keyboardMode == KEYBOARD_ALPHANUM)
	{
		return m_keys[m_currentKey].m_index;
	}
	if (m_keyboardMode == KEYBOARD_ALPHA_ONLY)
	{
		return m_alphaOnlyKeys[m_currentKey].m_index;
	}


	if (m_keyboardMode == KEYBOARD_NUM_ONLY) return m_numericOnlyKeys[m_currentKey].m_index;
	return 0;




}




























































void TKeyboardHUD::ProcessInput(COMMAND command) // NONMATCHING: needs TString::operator!=(const TString&) in StdString.h
{








	if (command != 9 && command != GUI_ACCEPT)
		return;
	if (m_currentKey == m_maxKeys - 1)
		return;

	TString character;
	if (m_keyboardMode == KEYBOARD_ALPHANUM)
		character = m_keys[m_currentKey].m_key->m_text;
	else if (m_keyboardMode == KEYBOARD_ALPHA_ONLY)
		character = m_alphaOnlyKeys[m_currentKey].m_key->m_text;
	else if (m_keyboardMode == KEYBOARD_NUM_ONLY)
		character = m_numericOnlyKeys[m_currentKey].m_key->m_text;

	if (!(m_singlePrompt->GetStringLength() < m_maxCharSlots || character == m_backKey))
		return;

	if (character == m_spaceKey)
	{
		m_singlePrompt->ReplaceLastChar(" ");
	}
	else if (character == m_backKey)
	{
		if (m_singlePrompt->GetStringLength() == 1)
			return;
		if (m_singlePrompt->GetStringLength() >= 2) m_singlePrompt->Backspace();
	}
	else
	{
		m_singlePrompt->ReplaceLastChar(character);
	}
	m_singlePrompt->AppendText("_");

}











void TKeyboardHUD::Tick(float elapsed)
{
	m_keypressed = false;

	TGuiScreen::Tick(elapsed);
	if (!m_isActive)
		return;










































































































	if (m_elasped >= 0.1f)
	{
		if (m_keyboardMode == KEYBOARD_ALPHANUM)
			MoveAlphaNum();
		else if (m_keyboardMode == KEYBOARD_ALPHA_ONLY)
			MoveAlphaOnly();
		else if (m_keyboardMode == KEYBOARD_NUM_ONLY)
			MoveNumericOnly();
			m_elasped = 0.0f;
	}

		m_elasped += elapsed;
}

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
