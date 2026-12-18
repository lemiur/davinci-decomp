#include "ShellMemoryPuzzle.h"
#include "InstanceManager.h"
#include "IDaVinciGameShell.h"
#include "PuzzleHUD.h"
#include "EGlobalInterfaceTexture.h"
#include "EGInterface.h"
#include "StdGlobalIDStringTable.h"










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




































TString TShellMemoryPuzzleScrambledText::ProcessText(TString text)
{
	TString newText(text);
	for (int i = 0; i < text.Length() - 1; i++)
	{
		if (newText[i] == '\\' && newText[i + 1] == 'n')
		{
			newText.ReplaceSingleCharacter(i, '$');
			newText.Remove(i + 1, 1);
		}
	}
	return RemapPuzzleString(newText);
}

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

void TShellMemoryPuzzleUnscrambledText::Init()
{
	TShellCryptoBase::Init();
	m_bUseAlternateAlphabet = true;
	int width;
	int height;

	m_letterFrameBottom = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\olame_puzzle\\dvc_ohlame_lettercell_frame_bottom"), &width, &height, true, false, true);
	m_letterFrameTop = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\olame_puzzle\\dvc_ohlame_lettercell_frame_top"), &width, &height, true, false, true);
	m_letterCellFrame = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\olame_puzzle\\dvc_ohlame_lettercell_select_purple"), &width, &height, true, false, true);
	m_letterCellFrameBottom = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\olame_puzzle\\dvc_ohlame_lettercell_select_gold"), &width, &height, true, false, true);
	m_letterGlow = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\olame_puzzle\\dvc_ohlame_letterglow"), &width, &height, true, false, true);
	m_letterGlowBottom = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\olame_puzzle\\dvc_ohlame_blackglow"), &width, &height, true, false, true);

	m_pScrambledText = rtti_cast<TShellMemoryPuzzleScrambledText>(GetParentGui()->FindItem(TIDStringLiteral("Puzzle")));
}

TString TShellMemoryPuzzleUnscrambledText::ProcessText(TString text)
{
	TString newText(text);
	int i;
	for (i = 0; i < text.Length() - 1; i++)
	{
		if (newText[i] == '\\' && newText[i + 1] == 'n')
		{
			newText.ReplaceSingleCharacter(i, '$');
			newText.Remove(i + 1, 1);
		}
	}
	return RemapPuzzleString(newText);
}











void TShellMemoryPuzzleUnscrambledText::Reset()
{
	m_currentIndex = 0;
	m_currentString.Empty();

	for (int i = 0; i < m_unscrambledString.Length(); i++)
	{
		if (m_unscrambledString[i] == ' ')
			m_currentString.Append(" ");
		else if (m_unscrambledString[i] == '$')
			m_currentString.Append("$");
		else
			m_currentString.Append("_");
	}

	for (int i = 0; i < 100; i++)
	{
		m_dLetterRemap[i] = -1;
	}

	SetCryptoText(m_currentString);
}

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

void TShellMemoryPuzzleUnscrambledText::Tick(float elapsed)
{
	TShellCryptoBase::Tick(elapsed);

	if (IsFocus())
	{
		SetRunTimeAlpha(1.0f);
		if (m_deleteButton)
			m_deleteButton->SetAlpha(1.0f);
		if (m_actionText)
			m_actionText->SetText(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_PLACE"), 0));
	}
	else
	{
		SetRunTimeAlpha(0.5f);
		m_selectedLetterColor.a = 1.0f;
	}
































}

// UNWRITTEN: TRGBA& TShellMemoryPuzzleUnscrambledText::GetTextureColor(int index)
// {








// }

void* TShellMemoryPuzzleUnscrambledText::RemapLetter(char letter)
{
	int index = GetIndexFromLetter(letter);

	return RemapLetterFromAlphabet(index);
}

















void TShellMemoryPuzzleUnscrambledText::Delete() // NONMATCHING: 56/70; the search on row 801 has no recorded loop counter, so it is an inlined helper (with the dead Length() call on 785, another) whose name has no evidence
{
	char current = m_currentString[m_currentIndex]; if (current == ' ')
	{
		m_cryptoText.Length(); m_currentIndex--;
		return;
	}

	m_currentString.ReplaceSingleCharacter(m_currentIndex, '_');
	SetCryptoText(m_currentString);
	if (!m_pScrambledText) return;

	m_pParentGui->SetFocus(m_pScrambledText->GetName());

	if (m_currentIndex == -1) return;

	if (m_dLetterRemap[m_currentIndex] == -1) return;

	m_pScrambledText->m_dLettersUsed[m_dLetterRemap[m_currentIndex]] = 0;
	m_pScrambledText->m_lettersUsed--;
	for (int i = 0; i < m_pScrambledText->m_cryptoText.Length(); i++) if (current == m_pScrambledText->m_cryptoText[i]) m_pScrambledText->m_currentIndex = i;



}






// UNWRITTEN: unsigned char TShellMemoryPuzzleUnscrambledText::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   signed char currentChar;













































































// }
