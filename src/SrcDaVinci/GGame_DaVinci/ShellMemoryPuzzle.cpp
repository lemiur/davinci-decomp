#include "ShellMemoryPuzzle.h"
#include "InstanceManager.h"
#include "IDaVinciGameShell.h"
#include "PuzzleHUD.h"













GUI_IMPLEMENT_SCRIPT(IMemoryPuzzleTrigger, IEntity)
IMemoryPuzzleTrigger::IMemoryPuzzleTrigger()
	: m_canPuzzleExit(false), m_pObjectToTriggerWhenComplete(0), m_pPuzzleHint(0)
{

}

bool IMemoryPuzzleTrigger::Init()
{
	if (IEntity::Init() == false)
		return false;



	if (IDaVinciGameShell::GetInstance()->LoadXMLFile("interfc\\front_end\\xml\\pause\\memory_puzzle.xml", true) == false)
		return false;


	return true;
}

// UNWRITTEN: void IMemoryPuzzleTrigger::Trigger()
// {
//   TNewGui* gui;
//   TString scrambledText;
//   TString unscrambledText;
//   unsigned char valid;

































// }







void IMemoryPuzzleTrigger::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_IMemoryPuzzleTriggerScriptDef.Prop_AddIDStr("Scrambled Message", m_scrambledText, 0);
	__s_IMemoryPuzzleTriggerScriptDef.Prop_AddIDStr("Unscrambled Message", m_unscrambledText, 0);
	__s_IMemoryPuzzleTriggerScriptDef.Prop_AddBool("Can Exit Puzzle", m_canPuzzleExit, 0);
	__s_IMemoryPuzzleTriggerScriptDef.Prop_AddInst("Trigger When Complete", m_pObjectToTriggerWhenComplete, 0);
	Prop_AddPuzzleHint(__s_IMemoryPuzzleTriggerScriptDef, m_pPuzzleHint);
}

// UNWRITTEN: void IMemoryPuzzleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
// {


// }




TShellMemoryPuzzleScrambledText::TShellMemoryPuzzleScrambledText(TNewGui* pGui, TNewScreenItem* pParent)
	: TShellCryptoBase(pGui, pParent), m_timesPressedClueButton(0),
	  m_bClueRendering(false), m_bSolved(false)
{
	m_actionText = 0;
	m_deleteButton = 0;
	m_lettersUsed = 0;
	m_numOfSpaces = 0;
	m_charSize = 32;
	m_useCharOffset = false;
	m_maxWidth = 13;
	m_alphabetMoveMode = true;
	m_vertOffset = 10;
}

// UNWRITTEN: void TShellMemoryPuzzleScrambledText::Init()
// {
//   int width;
//   int height;













// }


























// UNWRITTEN: unsigned char TShellMemoryPuzzleScrambledText::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {


























































// }

// UNWRITTEN: void TShellMemoryPuzzleScrambledText::Render()
// {
//   unsigned int renderFlags;
//   TVector2 upperLeftPosition;
//   TVector2 lowerRightPosition;
//   int widthCounter;
//   int heightCounter;
//   int i;
//   char currentLetter;
//   void* texture;
//   TRGBA color;
//   TVector2 frameUpperLeftPosition;
//   TVector2 frameLowerRightPosition;
//   TVector2 mainRenderPosition;























































// }

// UNWRITTEN: TRGBA& TShellMemoryPuzzleScrambledText::GetTextureColor(int index)
// {




























// }

// UNWRITTEN: void TShellMemoryPuzzleScrambledText::Tick(float elapsed)
// {
//   TString letter;
//   TIDString hudName;
//   signed char @34647;































































































// }




































// UNWRITTEN: TString TShellMemoryPuzzleScrambledText::ProcessText(TString text)
// {
//   TString newText;
//   int i;








// }

// UNWRITTEN: void TShellMemoryPuzzleScrambledText::Trigger(const TString& scrambledText, const TString& completeText, IObject* pTriggerWhenComplete, IPuzzleHint* pPuzzleHint, bool puzzleExit)
// {
//   int i;





























// }

void* TShellMemoryPuzzleScrambledText::RemapLetter(char letter)
{
	int index = GetIndexFromLetter(letter);

	return RemapLetterFromAlphabet(index);
}



























TShellMemoryPuzzleUnscrambledText::TShellMemoryPuzzleUnscrambledText(TNewGui* pGui, TNewScreenItem* pParent)
	: TShellCryptoBase(pGui, pParent)
{
	m_actionText = 0;
	m_deleteButton = 0;
	m_charSize = 32;
	m_useCharOffset = false;
	m_maxWidth = 13;
	m_alphabetMoveMode = true;
	m_vertOffset = 10;
}

// UNWRITTEN: void TShellMemoryPuzzleUnscrambledText::Init()
// {
//   int width;
//   int height;











// }

// UNWRITTEN: TString TShellMemoryPuzzleUnscrambledText::ProcessText(TString text)
// {
//   TString newText;
//   int i;









// }











// UNWRITTEN: void TShellMemoryPuzzleUnscrambledText::Reset()
// {
//   int i;
//   int i;

















// }

// UNWRITTEN: void TShellMemoryPuzzleUnscrambledText::Render()
// {
//   unsigned int renderFlags;
//   TVector2 upperLeftPosition;
//   TVector2 lowerRightPosition;
//   int widthCounter;
//   int heightCounter;
//   int i;
//   char currentLetter;
//   void* texture;
//   TRGBA color;
//   float alpha;
//   TVector2 frameUpperLeftPosition;
//   TVector2 frameLowerRightPosition;
//   TVector2 mainRenderPosition;





















































// }

// UNWRITTEN: void TShellMemoryPuzzleUnscrambledText::Tick(float elapsed)
// {















































// }

// UNWRITTEN: TRGBA& TShellMemoryPuzzleUnscrambledText::GetTextureColor(int index)
// {








// }

void* TShellMemoryPuzzleUnscrambledText::RemapLetter(char letter)
{
	int index = GetIndexFromLetter(letter);

	return RemapLetterFromAlphabet(index);
}

















// UNWRITTEN: void TShellMemoryPuzzleUnscrambledText::Delete()
// {
//   char current;





















// }






// UNWRITTEN: unsigned char TShellMemoryPuzzleUnscrambledText::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   signed char currentChar;













































































// }
