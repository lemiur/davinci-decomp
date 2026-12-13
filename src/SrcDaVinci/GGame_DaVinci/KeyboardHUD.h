#ifndef KEYBOARDHUD_H
#define KEYBOARDHUD_H
#include "ShellCommonScreenItems.h"
#include "Types_Instance.h"

enum KeyboardMode { KEYBOARD_ALPHANUM, KEYBOARD_ALPHA_ONLY, KEYBOARD_NUM_ONLY };

struct KeyPair
{
	TAsciiTextScreenItem* m_key;
	int m_index;
	KeyPair(TAsciiTextScreenItem* key, int index) : m_key(key), m_index(index) { }
};








class TKeyboardHUD : public TGuiScreen
{
public:
	GUI_XML_NAME("KeyboardHUD")
	PROPERTY_RTTI(TKeyboardHUD, TGuiScreen)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual ~TKeyboardHUD();
	int m_currentKey;
	int m_currentSlot;
	TNewScreenItem* m_keyboard;
	TNewScreenItem* m_keyboardOnly;
	TNewScreenItem* m_keypad;
	TNewScreenItem* m_keyboardPrompt;
	bool m_isActive;
	unsigned char m_mode;
	float m_delayTime;
	int m_nextKey;
	TNewScreenItem* m_alphaNumFrame;
	TNewScreenItem* m_alphaOnlyFrame;
	TNewScreenItem* m_numOnlyFrame;
	TArray<KeyPair> m_keys;
	TArray<KeyPair> m_alphaOnlyKeys;
	TArray<KeyPair> m_numericOnlyKeys;
	TAsciiTextScreenItem* m_singlePrompt;
	KeyboardMode m_keyboardMode;
	int m_maxKeys;
	float m_elasped;
	bool m_keypressed;
	int m_maxCharSlots;
	TString m_enterKey;
	TString m_spaceKey;
	TString m_backKey;
	TSound m_soundKeyMove;
	TString* GetText();
	void MoveNumericOnly();
	void MoveAlphaOnly();
	void MoveAlphaNum();
	void ProcessInput(COMMAND command);
	char GetCharacterFromCurrentKey();
	void Hide();
	void Show(KeyboardMode keymode);
	void LoadNumericOnlyKeys();
	void LoadAlphaOnlyKeys();
	void LoadAlphaNumKeys();
	void SetSpecialKeys();
	TKeyboardHUD(TNewGui* gui, TNewScreenItem* parent);
};

class TKeyboardHUDManager
{
public:
	static bool Initialize();
	static TKeyboardHUDManager* m_instance;
	static TKeyboardHUD* GetHUD() { return m_instance->m_hud; }

	TNewGui* m_gui;
	TKeyboardHUD* m_hud;
};

#endif // KEYBOARDHUD_H
