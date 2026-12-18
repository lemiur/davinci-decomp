#include "ShellCryptoPuzzle.h"
#include "InstanceManager.h"
#include "IDaVinciGameShell.h"
#include "StdMathTrig.h"
#include "EngineMain.h"
#include "StdSimple.h"
#include "StdGlobalIDStringTable.h"
#include "PuzzleHUD.h"
TString RemapPuzzleString(TString text);









GUI_IMPLEMENT_SCRIPT(ICryptoPuzzleTrigger, IEntity)
ICryptoPuzzleTrigger::ICryptoPuzzleTrigger()
	: m_pObjectToTriggerWhenComplete(0), m_pTriggerOnExit(0), m_pPuzzleHint(0), m_canExitPuzzle(false)
{





}

bool ICryptoPuzzleTrigger::Init()
{
	if (IEntity::Init() == false)
		return false;



	if (IDaVinciGameShell::GetInstance()->LoadXMLFile("interfc\\front_end\\xml\\pause\\crypto_puzzle.xml", true) == false)
		return false;


	return true;
}

void ICryptoPuzzleTrigger::Trigger()
{
	if (TNewGui* gui = IDaVinciGameShell::GetInstance()->GetGui(TIDStringLiteral("crypto_puzzle")))
	{
		if (TShellCryptoPuzzle* pPuzzle = rtti_cast<TShellCryptoPuzzle>(gui->FindItem(TIDStringLiteral("Puzzle"))))
		{
			TString cryptoText = IStandard->base.pIF->pStringTable->GetLocalText(m_cryptoText, 0).ASCIIString();
			pPuzzle->Trigger(cryptoText, m_pObjectToTriggerWhenComplete, m_pTriggerOnExit, m_pPuzzleHint, m_canExitPuzzle);
		}
	}

}

void ICryptoPuzzleTrigger::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_ICryptoPuzzleTriggerScriptDef.Prop_AddIDStr("Crypto message", m_cryptoText, 0);
	__s_ICryptoPuzzleTriggerScriptDef.Prop_AddBool("Can Exit Puzzle", m_canExitPuzzle, 0);
	__s_ICryptoPuzzleTriggerScriptDef.Prop_AddInst("Trigger When Complete", m_pObjectToTriggerWhenComplete, 0);
	__s_ICryptoPuzzleTriggerScriptDef.Prop_AddInst("Trigger on Exit", m_pTriggerOnExit, 0);
	Prop_AddPuzzleHint(__s_ICryptoPuzzleTriggerScriptDef, m_pPuzzleHint);
}

// UNWRITTEN: void ICryptoPuzzleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
// {



// }











TShellCryptoBase::TShellCryptoBase(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_renderCryptoBox(false), m_bWordWrap(false),
	  m_bUseAlternateAlphabet(false), m_pulseElapsed(0.0f), m_currentIndex(0), m_maxWidth(16),
	  m_minCoord(1.0e37f, 1.0e37f), m_maxCoord(-1.0f, -1.0f), m_mousePressed(0), m_canExitPuzzle(false), m_alphabetMoveMode(false)
{
	m_cryptoText = "";
	m_charSize = 28;
	m_useCharOffset = true;
	m_lineIndex = 0;
	m_vertOffset = 0;
}

// UNWRITTEN: void TShellCryptoBase::Init()
// {
//   int width;
//   int height;


























// }

// UNWRITTEN: void TShellCryptoBase::SetCryptoText(const TString& cryptoText)
// {
//   int i;
//   int widthCounter;
//   int heightCounter;
//   int i;
//   int i;
//   int totalChars;
//   int j;
//   int nextSpace;





































// }




TRGBA& TShellCryptoBase::GetTextureColor(int index)
{
	return index == m_currentIndex ? m_selectedLetterColor : m_normalLetterColor;


}

void TShellCryptoBase::Tick(float elapsed)
{
	m_pulseElapsed += elapsed;

	m_selectedLetterColor.a = 0.5f + 0.5f * (0.5f * (1.0f + MCos(8.0f * m_pulseElapsed)));
























}

// UNWRITTEN: int TShellCryptoBase::FindCharacter(TVector2& pos)
// {
//   int size;
//   TVector2 upperLeftPosition;
//   int widthCounter;
//   int heightCounter;
//   int i;
//   char currentLetter;
//   int screenOffset;




























































// }

// UNWRITTEN: void TShellCryptoBase::Render()
// {
//   int widthCounter;
//   int heightCounter;
//   unsigned int renderFlags;
//   TVector2 upperLeftPosition;
//   TVector2 lowerRightPosition;
//   int i;
//   char currentLetter;
//   void* texture;
//   TRGBA color;
//   TVector2 mainRenderPosition;











































// }


// UNWRITTEN: /* static */ void TShellCryptoBase::CacheSymbols()
// {
//   int width;
//   int height;































// }

// UNWRITTEN: /* static */ void TShellCryptoBase::CacheLetters()
// {
//   int width;
//   int height;



























































// }






































// UNWRITTEN: unsigned char TShellCryptoBase::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {

















































































































// }



int TShellCryptoBase::GetIndexFromLetter(char letter)
{
	return letter == '_' ? 26 : letter - 'a';

}

// UNWRITTEN: void* TShellCryptoBase::RemapLetterFromSymbol(int index)
// {



// }

// UNWRITTEN: void* TShellCryptoBase::RemapLetterFromAlphabet(int index)
// {






// }







void TShellCryptoBase::OnScreenSetFocus() { }






void TShellCryptoBase::OnScreenRemoveFocus() { }



TShellCryptoPuzzle::TShellCryptoPuzzle(TNewGui* pGui, TNewScreenItem* pParent)
	: TShellCryptoBase(pGui, pParent), m_active(false), m_pObjectToTriggerOnExit(0),
	  m_pObjectToTriggerWhenComplete(0), m_pPuzzleHint(0), m_bSolved(false)
{



}

void TShellCryptoPuzzle::Init()
{
	CacheSymbols();

	TShellCryptoBase::Init();

	m_renderCryptoBox = m_bWordWrap = true;



	SetCryptoText(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_CRYPTO_TEST"), 0).ASCIIString());

}


TString TShellCryptoPuzzle::ProcessText(TString text)
{
	return RemapPuzzleString(text);
}

// UNWRITTEN: void TShellCryptoPuzzle::Trigger(const TString& cryptoText, IObject* pObjectToTriggerWhenComplete, IObject* pTriggerOnExit, IPuzzleHint* pPuzzleHint, bool puzzleExit)
// {
//   TString text;
//   unsigned char valid;
//   int i;
















































// }

// UNWRITTEN: void TShellCryptoPuzzle::Render()
// {
//   int widthCounter;
//   int heightCounter;
//   unsigned int renderFlags;
//   TVector2 upperLeftPosition;
//   TVector2 lowerRightPosition;
//   int screenOffset;
//   int i;
//   char currentLetter;
//   void* texture;
//   TRGBA color;
//   TRGBA white;
//   TRGBA grey;
//   TVector2 frameUpperLeftPosition;
//   TVector2 frameLowerRightPosition;
//   TVector2 mainRenderPosition;
//   int screenOffset;







































































// }

// UNWRITTEN: void TShellCryptoPuzzle::Tick(float elapsed)
// {
//   float alpha;
//   TNewScreenItem* alphabet;


















































// }









// UNWRITTEN: unsigned char TShellCryptoPuzzle::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TNewScreenItem* alphabet;















































// }

void* TShellCryptoPuzzle::RemapLetter(char letter)
{
	int index = GetIndexFromLetter(letter);

	if (m_dLetterRemap[index].m_bMapToSymbol == true)
		return RemapLetterFromSymbol(index);

	return RemapLetterFromAlphabet(m_dLetterRemap[index].m_letterRemap);
}


























































TShellCryptoAlphabet::TShellCryptoAlphabet(TNewGui* pGui, TNewScreenItem* pParent)
	: TShellCryptoBase(pGui, pParent), m_pPuzzle(0)
{

	m_maxWidth = 13;
	m_alphabetMoveMode = true;
}

void TShellCryptoAlphabet::Init()
{
	TShellCryptoBase::Init();

	SetCryptoText(TString("abcdefghijklmnopqrstuvwxyz"));

	m_pPuzzle = rtti_cast<TShellCryptoPuzzle>(GetParentGui()->FindItem(TIDStringLiteral("Puzzle")));

	m_usedLetterColor = TRGBA(0.2f, 1.0f, 1.0f, 1.0f);
	m_usedSelectedLetterColor = TRGBA(0.4f, 1.0f, 1.0f, 1.0f);

	for (int i = 0; i < 26; i++)
	{
		TString letter;


		letter.Set("Letter%c", (char)('a' + i));
		m_letterPos.Add(rtti_cast<TNewScreenItem>(GetParentGui()->FindItem(letter.GetBufPtr())));
	}

	m_lineIndices[0] = 0; // QUIRK: the loop below clears it again; retail stores it on its own row
	for (int i = 0; i < 10; i++)
	{
		m_lineIndices[i] = 0;
	}
}

TRGBA& TShellCryptoAlphabet::GetTextureColor(int index)
{
	m_usedLetterColor = TRGBA(1.0f, 0.0f, 0.0f, 0.0f);
	m_usedSelectedLetterColor = TRGBA(1.0f, 1.0f, 1.0f, 1.0f);

	if (m_currentIndex == index && IsFocus() && m_pPuzzle->IsLetterUsed(m_currentIndex) == false)
	{
		return m_usedSelectedLetterColor;
	}

	return m_usedLetterColor;


}

// UNWRITTEN: void TShellCryptoAlphabet::Render()
// {
//   unsigned int renderFlags;
//   int i;
//   char currentLetter;
//   TVector2 pos;
//   void* texture;
//   TRGBA color;






































// }


int TShellCryptoAlphabet::FindCharacter(TVector2& pos)
{
	if (pos.x >= m_minCoord.x && pos.x <= m_maxCoord.x && pos.y >= m_minCoord.y && pos.y <= m_maxCoord.y)
	{
		for (int i = 0; i < m_cryptoText.Length(); i++)
		{
			TVector2 upperLeftPosition;


			m_letterPos[m_cryptoText[i] - 'a']->GetRenderPosition(upperLeftPosition);


			TVector2 lowerRightPosition(upperLeftPosition.x + 32.0f, upperLeftPosition.y + 32.0f);


			if (pos.x >= upperLeftPosition.x && pos.y >= upperLeftPosition.y && pos.x <= lowerRightPosition.x && pos.y <= lowerRightPosition.y)
			{


				return m_cryptoText[i] != ' ' ? i : -1;
			}


		}
	}

	return -1;
}

void TShellCryptoAlphabet::Tick(float elapsed)
{
	TShellCryptoBase::Tick(elapsed);


















}

// UNWRITTEN: unsigned char TShellCryptoAlphabet::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {

































// }


void* TShellCryptoAlphabet::RemapLetter(char letter)
{
	return RemapLetterFromAlphabet(GetIndexFromLetter(letter));
}


void TShellCryptoAlphabet::OnSetFocus()
{
	while (m_pPuzzle->IsLetterUsed(m_currentIndex) == true && m_currentIndex < 25)
	{
		m_currentIndex = MClamp(++m_currentIndex, 0, 25);
	}
}
