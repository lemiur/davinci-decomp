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
#include "StdGlobalParams.h"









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
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyBack"))), 33);
			text = m_backKey;
			m_keys.Add(temp);
		}
		else if (i == 37)
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeySpace"))), 64);
			text = m_spaceKey;
			m_keys.Add(temp);
		}
		else if (i == 38)
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyEnter"))), 35);
			text = m_enterKey;
			m_keys.Add(temp);
		}
		else
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(key.GetBufPtr())), c);
			text.Set("%c", c);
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
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyOnlyBack"))), 33);
			text = m_enterKey; // QUIRK: the Back key displays the Enter label
			m_alphaOnlyKeys.Add(temp);
		}
		else if (i == 27)
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyOnlySpace"))), 64);
			text = m_spaceKey;
			m_alphaOnlyKeys.Add(temp);
		}
		else if (i == 28)
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeyOnlyEnter"))), 35);
			text = m_enterKey;
			m_alphaOnlyKeys.Add(temp);
		}
		else
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(key.GetBufPtr())), c);
			text.Set("%c", c);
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
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeypadBack"))), 33);
			text = m_backKey;
			m_numericOnlyKeys.Add(temp);
		}
		else if (i == 11)
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("KeypadEnter"))), 35);
			text = m_enterKey;
			m_numericOnlyKeys.Add(temp);
		}
		else
		{
			KeyPair temp(rtti_cast<TAsciiTextScreenItem>(FindChild(key.GetBufPtr())), c);
			text.Set("%c", c);
			m_numericOnlyKeys.Add(temp);
		}
		m_numericOnlyKeys[i].m_key->SetText(*text);
	}

	if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "spanish") == 0)
	{
		m_numericOnlyKeys[10].m_key->m_horizontalOffset = -5.0f;
	}
}

void TKeyboardHUD::Show(KeyboardMode keymode)
{
	m_keyboardMode = keymode;
	m_keyboard->SetHierarchyVisible(false);
	m_keypad->SetHierarchyVisible(false);
	m_keyboardOnly->SetHierarchyVisible(false);
	TVector2 rp;









	INewGuiManager* pManager = TManager_DaVinci::m_gameMode == GAME_MODE_GAME ? IDaVinciGameShell::m_instance : (INewGuiManager*)IDaVinciShell::GetSingleton();


	pManager->ShowForegroundGui(TIDStringLiteral("keyboard_hud"));

	if (m_keyboardMode == KEYBOARD_ALPHANUM)
	{
		m_keyboard->SetHierarchyVisible(true);
		m_alphaNumFrame->SetHierarchyVisible(true);
		m_alphaOnlyFrame->SetHierarchyVisible(false);
		m_numOnlyFrame->SetHierarchyVisible(false);
		m_keys[m_currentKey].m_key->GetRenderPosition(rp);
		m_maxKeys = 39;
		for (int i = 0; i < m_keys.Length(); i++)
			m_keys[i].m_key->SetColorID(1);
	}
	else if (m_keyboardMode == KEYBOARD_ALPHA_ONLY)
	{
		m_keyboardOnly->SetHierarchyVisible(true);
		m_alphaNumFrame->SetHierarchyVisible(false);
		m_alphaOnlyFrame->SetHierarchyVisible(true);
		m_numOnlyFrame->SetHierarchyVisible(false);
		m_alphaOnlyKeys[m_currentKey].m_key->GetRenderPosition(rp);
		m_maxKeys = 29;
		for (int i = 0; i < m_alphaOnlyKeys.Length(); i++)
			m_alphaOnlyKeys[i].m_key->SetColorID(1);
	}
	else if (m_keyboardMode == KEYBOARD_NUM_ONLY)
	{
		m_keypad->SetHierarchyVisible(true);
		m_alphaNumFrame->SetHierarchyVisible(false);
		m_alphaOnlyFrame->SetHierarchyVisible(false);
		m_numOnlyFrame->SetHierarchyVisible(true);
		m_numericOnlyKeys[m_currentKey].m_key->GetRenderPosition(rp);
		m_maxKeys = 12;
		for (int i = 0; i < m_numericOnlyKeys.Length(); i++)
			m_numericOnlyKeys[i].m_key->SetColorID(1);
	}
	m_singlePrompt->ClearText(); m_singlePrompt->AppendText("_");
	m_isActive = true;
}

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

void TKeyboardHUD::MoveAlphaNum()
{
	INPUT_STREAM stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;
	TVector2 rp;
	bool left = TGO::GetButton((COMMAND)GUI_LEFT, stream, true) || TGO::GetControl(COMMAND_LEFT, stream) < -0.5f;
	bool right = TGO::GetButton((COMMAND)GUI_RIGHT, stream, true) || TGO::GetControl(COMMAND_RIGHT, stream) > 0.5f;
	bool up = TGO::GetButton((COMMAND)GUI_UP, stream, true) || TGO::GetControl(COMMAND_FORWARD, stream) > 0.5f;
	bool down = TGO::GetButton((COMMAND)GUI_DOWN, stream, true) || TGO::GetControl(COMMAND_BACKWARD, stream) < -0.5f;

	if (left)
	{
		if (m_currentKey > 0)
		{
			m_nextKey = -1;
		}
	}

	if (right)
	{
		if (m_currentKey + 1 < 39)
		{
			m_nextKey = 1;
		}
	}

	if (up)
	{
		int diff;
		if (m_currentKey < 13)
		{
			diff = 0;
		}
		else if (m_currentKey < 26)
		{
			diff = -13;
		}
		else if (m_currentKey < 36)
		{
			diff = -12;
		}


		else if (m_currentKey == 36)
			diff = -10;
		else if (m_currentKey == 37)
			diff = -8;
		else
			diff = -5;

		if (diff != 0 && m_currentKey + diff >= 0)
		{
			m_nextKey = diff;
		}
	}

	if (down)
	{
		unsigned int diff;
		if (m_currentKey < 13)
		{
			diff = 13;
		}
		else if (m_currentKey < 26)
		{
			diff = 12;
			if (m_currentKey < 14)
				diff += 15 - m_currentKey;
			else if (m_currentKey > 23)
				diff -= m_currentKey - 23;
		}
		else if (m_currentKey < 36)
		{
			if (m_currentKey < 29)
				diff = 36 - m_currentKey;
			else if (m_currentKey < 33)
				diff = 37 - m_currentKey;
			else
				diff = 38 - m_currentKey;
		}
		else
			diff = 0;



		if (diff != 0 && m_currentKey + diff < 39)
		{
			m_nextKey = diff;
		}
	}

	if (m_nextKey != 0)
	{
		m_soundKeyMove.Play(1, 1, 100.0f, 1.0f, true, 0);
	}

	m_keys[m_currentKey].m_key->SetColorID(1);
	m_currentKey += m_nextKey;

	m_keys[m_currentKey].m_key->GetRenderPosition(rp);
	m_keys[m_currentKey].m_key->SetColorID(0);
	m_nextKey = 0;

}

void TKeyboardHUD::MoveAlphaOnly() // NONMATCHING: down-chain codegen: retail hoists a dead key<29 test and a nop (ours 780 vs 788 bytes; calls, constants and CFG otherwise equal)
{
	INPUT_STREAM stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;
	TVector2 rp;
	bool left = TGO::GetButton((COMMAND)GUI_LEFT, stream, true) || TGO::GetControl(COMMAND_LEFT, stream) < -0.5f;
	bool right = TGO::GetButton((COMMAND)GUI_RIGHT, stream, true) || TGO::GetControl(COMMAND_RIGHT, stream) > 0.5f;
	bool up = TGO::GetButton((COMMAND)GUI_UP, stream, true) || TGO::GetControl(COMMAND_FORWARD, stream) > 0.5f;
	bool down = TGO::GetButton((COMMAND)GUI_DOWN, stream, true) || TGO::GetControl(COMMAND_BACKWARD, stream) < -0.5f;


	if (left)
	{
		if (m_currentKey > 0)
		{
			m_nextKey = -1;
		}
	}


	if (right)
	{
		if (m_currentKey + 1 < 29)
		{
			m_nextKey = 1;
		}
	}


	if (up)
	{
		int diff;
		if (m_currentKey < 13)
		{
			diff = 0;
		}
		else if (m_currentKey < 26)
		{
			diff = -13;
		}


		else if (m_currentKey < 27)
			diff = -10;
		else if (m_currentKey < 28)
			diff = -8;
		else
			diff = -6;

		if (diff != 0 && m_currentKey + diff >= 0)
		{
			m_nextKey = diff;
		}
	}


	if (down)
	{
		unsigned int diff;
		if (m_currentKey < 13)
		{
			diff = 13;
		}
		else if (m_currentKey < 26)
		{
			if (m_currentKey < 17)
				diff = 26 - m_currentKey;
			else if (m_currentKey < 21)
				diff = 27 - m_currentKey;
			else
				diff = 28 - m_currentKey;
		}
		else
			diff = 0;



		if (diff != 0 && diff + m_currentKey < 29)
		{
			m_nextKey = diff;
		}
	}

	if (m_nextKey != 0)
	{
		m_soundKeyMove.Play(1, 1, 100.0f, 1.0f, true, 0);
	}

	m_alphaOnlyKeys[m_currentKey].m_key->SetColorID(1);
	m_currentKey += m_nextKey;

	m_alphaOnlyKeys[m_currentKey].m_key->GetRenderPosition(rp);
	m_alphaOnlyKeys[m_currentKey].m_key->SetColorID(0);
	m_nextKey = 0;
}

void TKeyboardHUD::MoveNumericOnly()
{
	INPUT_STREAM stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;
	TVector2 rp;
	bool left = TGO::GetButton((COMMAND)GUI_LEFT, stream, true) || TGO::GetControl(COMMAND_LEFT, stream) < -0.5f;
	bool right = TGO::GetButton((COMMAND)GUI_RIGHT, stream, true) || TGO::GetControl(COMMAND_RIGHT, stream) > 0.5f;
	bool up = TGO::GetButton((COMMAND)GUI_UP, stream, true) || TGO::GetControl(COMMAND_FORWARD, stream) > 0.5f;
	bool down = TGO::GetButton((COMMAND)GUI_DOWN, stream, true) || TGO::GetControl(COMMAND_BACKWARD, stream) < -0.5f;



	if (left)
	{
		if (m_currentKey == 11)
		{
			m_nextKey = -11;
		}
		else if (m_currentKey == 0)
		{
			m_nextKey = 10;
		}
		else if (m_currentKey > 1)
		{
			m_nextKey = -1;
		}
	}


	if (right)
	{
		if (m_currentKey == 10)
		{
			m_nextKey = -10;
		}
		else if (m_currentKey == 0)
		{
			m_nextKey = 11;
		}
		else if (m_currentKey + 1 < 12)
		{
			m_nextKey = 1;
		}
	}


	if (up)
	{
		if (m_currentKey < 4 && m_currentKey > 0)
			m_nextKey = 0;
		else if (m_currentKey == 0)
			m_nextKey = 8;
		else if (m_currentKey == 11)
			m_nextKey = -2;
		else
			m_nextKey = -3;
	}



	if (down)
	{
		if (m_currentKey == 0 || m_currentKey == 10 || m_currentKey == 11)
			m_nextKey = 0;
		else if (m_currentKey == 8)
			m_nextKey = -8;
		else if (m_currentKey == 9)
			m_nextKey = 2;
		else
			m_nextKey = 3;
	}

	if (m_nextKey != 0)
	{
		m_soundKeyMove.Play(1, 1, 100.0f, 1.0f, true, 0);
	}

	m_numericOnlyKeys[m_currentKey].m_key->SetColorID(1);
	m_currentKey += m_nextKey;

	m_numericOnlyKeys[m_currentKey].m_key->GetRenderPosition(rp);
	m_numericOnlyKeys[m_currentKey].m_key->SetColorID(0);
	m_nextKey = 0;
}
TString* TKeyboardHUD::GetText()

{

	return m_singlePrompt ? &m_singlePrompt->m_text : 0;


}


/* static */ bool TKeyboardHUDManager::Initialize() // NONMATCHING: recorded rows collapse the body onto line 891 (an inlined helper in the original); manager/pManager register order and the LoadXMLFile bool mask differ (ours 304 vs 328 bytes)
{
	if (m_instance)
		return false;

	TKeyboardHUDManager* manager = new TKeyboardHUDManager;
	m_instance = manager;

	INewGuiManager* pManager = TManager_DaVinci::m_gameMode == GAME_MODE_GAME ? IDaVinciGameShell::m_instance : (INewGuiManager*)IDaVinciShell::GetSingleton();
	if (!pManager->LoadXMLFile("interfc\\front_end\\xml\\shell\\keyboard_hud.xml", true))
		return false;
	manager->m_gui = pManager->GetGui("keyboard_hud");
	if (manager->m_gui)
		manager->m_hud = rtti_cast<TKeyboardHUD>(manager->m_gui->FindItem("keyboard_hud"));
	bool success = manager->m_hud != 0;
	if (!success)
	{
		delete m_instance;
		m_instance = 0;
	}
	return m_instance != 0;
}
