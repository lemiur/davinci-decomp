#include "IWallTerminal.h"
#include "InstanceManager.h"
#include "PuzzleHUD.h"
#include "GO.h"




char* KEYBOARD_TYPES[4] = { "AlphaNum", "Alpha Only", "Numeric Only", 0 };

IMPLEMENT_INSTANCE(IWallTerminal, "IEntity")



IWallTerminal::IWallTerminal()
	: m_isActive(false), m_pPuzzleHint(0)
{
	managerFlags |= 0x8;
	m_triggerWhenComplete = 0;
	m_keyboardMode = KEYBOARD_ALPHANUM;
	m_keyboardShowing = false;
}

bool IWallTerminal::Init()
{
	if (IObject::Init() == false)
		return false;

	TKeyboardHUDManager::Initialize();

	m_soundKeyEnter.name.Set("sfx\\%s", "keypad_enter");
	m_soundKeyEnter.Init(GetID());

	return true;
}

void IWallTerminal::InitInLevel()
{
	IObject::InitInLevel();
}

// UNWRITTEN: void IWallTerminal::Trigger()
// {
//   TString solution;
//   TText solText;
//   unsigned char valid;




























// }

void IWallTerminal::UnTrigger()
{
	m_isActive = false;
	m_keyboardShowing = false;
	TPuzzleHUDManager::GetHUD()->Hide(true);
	TKeyboardHUDManager::GetHUD()->Hide();

	TGO::FreezeCamera(false);
	IObject::UnTrigger();
	Ghost();
}






































// UNWRITTEN: TString RemapPuzzleString(TString text)
// {
//   TString newText;
//   int i;
//   char ch;
//   int j;




















// }

TString IWallTerminal::ProcessText(TString text)
{
	return RemapPuzzleString(text);
}

// UNWRITTEN: void IWallTerminal::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   char character;
//   TString* pCurrText;
//   TText solText;
//   TString solAscii;





















































































































// }













void IWallTerminal::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_IWallTerminalScriptDef.Prop_AddDrp("Keyboard Type", (unsigned int&)m_keyboardMode, 0, KEYBOARD_TYPES);
	__s_IWallTerminalScriptDef.Prop_AddInst<IObject>("Trigger When Complete", m_triggerWhenComplete, 0)->nSlayEdPropType = 2;
	Prop_AddPuzzleHint(__s_IWallTerminalScriptDef, m_pPuzzleHint);
	__s_IWallTerminalScriptDef.Prop_AddStr("Solution Text", m_solution, 0)->nSlayEdPropType = 2;
}
