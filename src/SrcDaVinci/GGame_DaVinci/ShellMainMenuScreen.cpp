#include "ShellMainMenuScreen.h"



TIDString TDaVinciConceptArtSelectItem::m_sActiveGallery;






TDaVinciMainMenuItem::TDaVinciMainMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent), m_bExitVersion(false), m_bResumeVersion(false)
{


}

// UNWRITTEN: void TDaVinciMainMenuItem::Init()
// {






// }

// UNWRITTEN: void TDaVinciMainMenuItem::OnScreenSetFocus()
// {
















// }

// UNWRITTEN: void TDaVinciMainMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {







// }

// UNWRITTEN: unsigned char TDaVinciMainMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TString mapName;
//   TString mapName;































// }









// UNWRITTEN: void TDaVinciScrollingSelectItem::Init()
// {





// }

// UNWRITTEN: void TDaVinciScrollingSelectItem::OnSetFocus()
// {
//   TVector2 renderPosition;









// }



void TDaVinciScrollingSelectItem::TurnOnElements() { m_pMissionSelectSubWindow->SetVisible(true); }


void TDaVinciScrollingSelectItem::OnRemoveFocus()
{
	TDaVinciMenuItem::OnRemoveFocus();
	m_pMissionSelectSubWindow->SetVisible(false);
}

// UNWRITTEN: void TDaVinciScrollingSelectItem::Tick(float elapsed)
// {
//   float thumbnailAlpha;
//   float t;
//   float lastT;




























// }



TDaVinciMissionSelectItem::TDaVinciMissionSelectItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciScrollingSelectItem(pGui, pParent), m_mapIndex(0)
{


}

// UNWRITTEN: void TDaVinciMissionSelectItem::Init()
// {








// }

// UNWRITTEN: void TDaVinciMissionSelectItem::OnScreenSetFocus()
// {






// }

void TDaVinciMissionSelectItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pRomanNumeral)
		m_pRomanNumeral->SetColorID(colorID);
}

// UNWRITTEN: void TDaVinciMissionSelectItem::SetRunTimeAlpha(float alpha)
// {




// }

// UNWRITTEN: void TDaVinciMissionSelectItem::OnRemoveFocus()
// {





// }

// UNWRITTEN: void TDaVinciMissionSelectItem::TurnOnElements()
// {





// }

// UNWRITTEN: void TDaVinciMissionSelectItem::OnReturnedFromPopup(TGuiPopupMessage* pPopup)
// {





// }














// UNWRITTEN: unsigned char TDaVinciMissionSelectItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopup;
//   TGuiPopupMessage* pPopup;





























// }

// UNWRITTEN: void TDaVinciMissionSelectItem::XML_Serialize(TXMLPropertyFormatter& f)
// {



// }





TDaVinciConceptArtSelectItem::TDaVinciConceptArtSelectItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciScrollingSelectItem(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciConceptArtSelectItem::Init()
// {




// }

// UNWRITTEN: void TDaVinciConceptArtSelectItem::OnSetFocus()
// {


// }

// UNWRITTEN: void TDaVinciConceptArtSelectItem::OnRemoveFocus()
// {



// }

// UNWRITTEN: void TDaVinciConceptArtSelectItem::TurnOnElements()
// {



// }

// UNWRITTEN: unsigned char TDaVinciConceptArtSelectItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopup;










// }

// UNWRITTEN: void TDaVinciConceptArtSelectItem::XML_Serialize(TXMLPropertyFormatter& f)
// {


// }



TDaVinciConceptArtGallery::TDaVinciConceptArtGallery(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent)
{

}

// UNWRITTEN: /* static */ int TDaVinciConceptArtGallery::GetPicturesUnlocked(TIDString gallery)
// {
//   int total;
//   unsigned char bBonusArt;




























// }

// UNWRITTEN: void TDaVinciConceptArtGallery::Init()
// {




// }

void TDaVinciConceptArtGallery::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);
	SetChildrenVisible(visible);
}

void TDaVinciConceptArtGallery::OnScreenSetFocus()
{


	if (m_name == TDaVinciConceptArtSelectItem::m_sActiveGallery)
		SetVisible(true);
	else
		SetVisible(false);
}

void TDaVinciConceptArtGallery::OnSetFocus()
{


	if (!m_bIsVisible && (TDaVinciConceptArtSelectItem::m_sActiveGallery == TIDString()) == false)
		m_pParentGui->SetFocus(TDaVinciConceptArtSelectItem::m_sActiveGallery);
}

// UNWRITTEN: unsigned char TDaVinciConceptArtGallery::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   int currentIndex;
//   int currentIndex;
//   int maxIndex;
































// }




// UNWRITTEN: TDaVinciCreditsTitleLine::TDaVinciCreditsTitleLine(TString text)
// {

// }

// UNWRITTEN: void TDaVinciCreditsTitleLine::Render(float alpha, int x, int y)
// {
//   int width;




// }




// UNWRITTEN: TDaVinciCreditsTextLine::TDaVinciCreditsTextLine(TString leftText, TString rightText)
// {


// }

// UNWRITTEN: void TDaVinciCreditsTextLine::Render(float alpha, int x, int y)
// {
//   int width;






// }










// UNWRITTEN: void TDaVinciCreditsTextureLine::Render(float alpha, int x, int y)
// {






//   TRGBA color;
//   TVector2 leftTextureupperLeft;
//   TVector2 leftTexturelowerRight;
//   TVector2 rightTextureupperLeft;
//   TVector2 rightTexturelowerRight;







// }




































TDaVinciCreditsItem::TDaVinciCreditsItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_currentPage(0), m_animationElapsed(0.0f),
	  m_maxAnimationElapsed(10.0f), m_fadeTime(2.0f)
{

}

// UNWRITTEN: TDaVinciCreditsItem::~TDaVinciCreditsItem()
// {

// }

// UNWRITTEN: void TDaVinciCreditsItem::Init()
// {
//   TTextReaderParams params;
//   TString resourceName;
//   TTextReader* reader;
//   TDaVinciCreditsPage* pCurrentPage;
//   unsigned int i;
//   TString currentLine;
//   TString xCordString;
//   int xCordInt;
//   TString yCordString;
//   int yCordInt;
//   int indexOfPipe;
//   TString leftString;
//   TString rightString;

















































// }



void TDaVinciCreditsItem::OnScreenSetFocus()
{
	m_currentPage = 0;
	m_animationElapsed = 0.0f;

	SetRunTimeAlpha(0.0f);
}













// UNWRITTEN: void TDaVinciCreditsItem::Tick(float elapsed)
// {
//   float alpha;




















// }

// UNWRITTEN: void TDaVinciCreditsItem::Render()
// {




// }

// UNWRITTEN: unsigned char TDaVinciCreditsItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {










// }
