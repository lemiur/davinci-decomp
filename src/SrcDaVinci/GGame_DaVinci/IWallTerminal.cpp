#include "IWallTerminal.h"
#include "InstanceManager.h"








IMPLEMENT_INSTANCE(IWallTerminal, "IEntity")



IWallTerminal::IWallTerminal()
	: m_isActive(false), m_pPuzzleHint(0)
{
	managerFlags |= 0x8;
	m_triggerWhenComplete = 0;
	m_keyboardMode = KEYBOARD_ALPHANUM;
	m_keyboardShowing = false;
}

// UNWRITTEN: unsigned char IWallTerminal::Init()
// {









// }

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

// UNWRITTEN: void IWallTerminal::UnTrigger()
// {








// }






































// UNWRITTEN: TString RemapPuzzleString(TString text)
// {
//   TString newText;
//   int i;
//   char ch;
//   int j;




















// }

// UNWRITTEN: TString IWallTerminal::ProcessText(TString text)
// {

// }

// UNWRITTEN: void IWallTerminal::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   char character;
//   TString* pCurrText;
//   TText solText;
//   TString solAscii;





















































































































// }













// UNWRITTEN: void IWallTerminal::Prop_Serialize()
// {





// }
