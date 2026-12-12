#include "ShellCryptoPuzzle.h"

















// UNWRITTEN: char* ICryptoPuzzleTrigger::GetScriptName() const { }
// UNWRITTEN: ICryptoPuzzleTrigger::ICryptoPuzzleTrigger()
// {






// }

// UNWRITTEN: unsigned char ICryptoPuzzleTrigger::Init()
// {










// }

// UNWRITTEN: void ICryptoPuzzleTrigger::Trigger()
// {
//   TNewGui* gui;
//   TString cryptoText;







// }

// UNWRITTEN: void ICryptoPuzzleTrigger::Prop_Serialize()
// {







// }

// UNWRITTEN: void ICryptoPuzzleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
// {



// }











TShellCryptoBase::TShellCryptoBase(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TSound in the ESound headers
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

// UNWRITTEN: void TShellCryptoBase::Tick(float elapsed)
// {



























// }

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

// UNWRITTEN: void TShellCryptoPuzzle::Init()
// {










// }


// UNWRITTEN: /* static */ TString TShellCryptoPuzzle::ProcessText(TString text)
// {

// }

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

// UNWRITTEN: void* TShellCryptoPuzzle::RemapLetter(char letter)
// {






// }


























































TShellCryptoAlphabet::TShellCryptoAlphabet(TNewGui* pGui, TNewScreenItem* pParent)
	: TShellCryptoBase(pGui, pParent), m_pPuzzle(0)
{

	m_maxWidth = 13;
	m_alphabetMoveMode = true;
}

// UNWRITTEN: void TShellCryptoAlphabet::Init()
// {
//   int i;
//   TString letter;
//   int i;




















// }

// UNWRITTEN: TRGBA& TShellCryptoAlphabet::GetTextureColor(int index)
// {











// }

// UNWRITTEN: void TShellCryptoAlphabet::Render()
// {
//   unsigned int renderFlags;
//   int i;
//   char currentLetter;
//   TVector2 pos;
//   void* texture;
//   TRGBA color;






































// }


// UNWRITTEN: int TShellCryptoAlphabet::FindCharacter(TVector2& pos)
// {
//   int i;
//   TVector2 upperLeftPosition;























// }

// UNWRITTEN: void TShellCryptoAlphabet::Tick(float elapsed)
// {



















// }

// UNWRITTEN: unsigned char TShellCryptoAlphabet::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {

































// }


void* TShellCryptoAlphabet::RemapLetter(char letter)
{
	return RemapLetterFromAlphabet(GetIndexFromLetter(letter));
}


// UNWRITTEN: void TShellCryptoAlphabet::OnSetFocus()
// {




// }
