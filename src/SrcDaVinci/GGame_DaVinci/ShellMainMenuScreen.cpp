#include "ShellMainMenuScreen.h"
#include "ShellPopupMessages.h"
#include "TDaVinciLoadSaveInterface.h"
#include "TXMLPropertyFormatter.h"
TIDString TDaVinciConceptArtSelectItem::m_sActiveGallery;
#include "StdSimple.h"
#include "StdGlobalIDStringTable.h"
#include "EGInterface.h"



TDaVinciMainMenuItem::TDaVinciMainMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent), m_bExitVersion(false), m_bResumeVersion(false)
{


}

void TDaVinciMainMenuItem::Init()
{
	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("Exit"))
		m_bExitVersion = true;
	else if (m_name == TIDStringLiteral("Resume"))
		m_bResumeVersion = true;
}

void TDaVinciMainMenuItem::OnScreenSetFocus()
{

	GetManager()->ResetGuiStack();

	if (m_bResumeVersion == true)
	{
		TPlayerSession* pSession = TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession();

		if (pSession->m_header.m_currentLevelIndex == 0)
		{
			SetText(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_START_NEW_GAME"), 0));
		}
		else
		{
			SetText(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_RESUME_GAME"), 0));
		}
	}
}

void TDaVinciMainMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
{


	if (m_bExitVersion == true)
	{
		if (pPopupMessage->m_popupReturnCode == POPUP_YES)
			GetParentGui()->GetScreen()->StartTransitionOut(TIDStringLiteral("memory_screen"));
	}
}

// UNWRITTEN: unsigned char TDaVinciMainMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TString mapName;
//   TString mapName;































// }









void TDaVinciScrollingSelectItem::Init()
{
	m_pContainer = GetParentGui()->FindItem(TIDStringLiteral("MenuContainer"));
	m_pMissionSelectSubWindow = GetParentGui()->FindItem(TIDStringLiteral("MissionSelectSubWindow"));
	m_pThumbnail = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("Thumbnail")));

	TDaVinciMenuItem::Init();
}

void TDaVinciScrollingSelectItem::OnSetFocus()
{
	TDaVinciMenuItem::OnSetFocus();

	TVector2 renderPosition;
	GetDefaultRenderPosition(renderPosition);

	m_movementElapsed = 0.0f;
	m_targetOffset = -renderPosition.x;
	m_startOffset = m_pContainer->m_horizontalOffset;

	m_pParentGui->GetScreen()->SetFirstFocus(GetName());
}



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

void TDaVinciMissionSelectItem::Init()
{
	m_pRomanNumeral = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("RomanNumeral")));

	m_pRightMissionBar = GetParentGui()->FindItem(TIDStringLiteral("RightMissionBar"));
	m_pLeftMissionBar = GetParentGui()->FindItem(TIDStringLiteral("LeftMissionBar"));
	m_pRightNumeralBar = GetParentGui()->FindItem(TIDStringLiteral("RightNumeralBar"));
	m_pLeftNumeralBar = GetParentGui()->FindItem(TIDStringLiteral("LeftNumeralBar"));

	TDaVinciScrollingSelectItem::Init();
}

void TDaVinciMissionSelectItem::OnScreenSetFocus() // NONMATCHING: the cheat/unlock test is a bool value tested after the fact (andi, bne v0) as from an inlined helper returning bool (also used by ProcessInput); its name has no evidence
{


	if (!(TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_bLevelsCheatEnabled == true || TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_bEverythingUnlockedCheatEnabled == true || TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->IsLevelUnlocked(m_mapIndex)))
		m_pThumbnail->SetTextureIndex(1);
	else
		m_pThumbnail->SetTextureIndex(0);
}

void TDaVinciMissionSelectItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pRomanNumeral)
		m_pRomanNumeral->SetColorID(colorID);
}

void TDaVinciMissionSelectItem::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);

	if (m_pRomanNumeral)
		m_pRomanNumeral->SetRunTimeAlpha(alpha);
}

void TDaVinciMissionSelectItem::OnRemoveFocus()
{
	TDaVinciScrollingSelectItem::OnRemoveFocus();
	m_pRightMissionBar->SetVisible(false);
	m_pLeftMissionBar->SetVisible(false);
	m_pRightNumeralBar->SetVisible(false);
	m_pLeftNumeralBar->SetVisible(false);
}

void TDaVinciMissionSelectItem::TurnOnElements()
{
	m_pMissionSelectSubWindow->SetVisible(true);
	m_pRightMissionBar->SetVisible(true);
	m_pLeftMissionBar->SetVisible(true);
	m_pRightNumeralBar->SetVisible(true);
	m_pLeftNumeralBar->SetVisible(true);
}

void TDaVinciMissionSelectItem::OnReturnedFromPopup(TGuiPopupMessage* pPopup)
{
	if (pPopup->m_popupReturnCode == POPUP_YES)
	{
		TDaVinciLoadSaveInterface::GetInstance()->ClearCheckpoint();
		GetManager()->LaunchMap(*m_mapLaunchName);
	}
}














// UNWRITTEN: unsigned char TDaVinciMissionSelectItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopup;
//   TGuiPopupMessage* pPopup;





























// }

void TDaVinciMissionSelectItem::XML_Serialize(TXMLPropertyFormatter& f)
{
	TDaVinciScrollingSelectItem::XML_Serialize(f);
	f.XML_Attr("MapName", m_mapLaunchName);
	f.XML_Attr("MapIndex", m_mapIndex);
}





TDaVinciConceptArtSelectItem::TDaVinciConceptArtSelectItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciScrollingSelectItem(pGui, pParent)
{

}

void TDaVinciConceptArtSelectItem::Init()
{
	m_pRightMissionBar = GetParentGui()->FindItem(TIDStringLiteral("RightMissionBar"));
	m_pLeftMissionBar = GetParentGui()->FindItem(TIDStringLiteral("LeftMissionBar"));

	TDaVinciScrollingSelectItem::Init();
}

void TDaVinciConceptArtSelectItem::OnSetFocus()
{
	TDaVinciScrollingSelectItem::OnSetFocus();
	m_sActiveGallery = m_galleryName;
}

void TDaVinciConceptArtSelectItem::OnRemoveFocus()
{
	TDaVinciScrollingSelectItem::OnRemoveFocus();
	m_pRightMissionBar->SetVisible(false);
	m_pLeftMissionBar->SetVisible(false);
}

void TDaVinciConceptArtSelectItem::TurnOnElements()
{
	m_pMissionSelectSubWindow->SetVisible(true);
	m_pRightMissionBar->SetVisible(true);
	m_pLeftMissionBar->SetVisible(true);
}

bool TDaVinciConceptArtSelectItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (command == COMMAND_UI_SELECT)
	{
		if (TDaVinciConceptArtGallery::GetPicturesUnlocked(m_galleryName) <= 0)
		{
			TGuiPopupMessage* pPopup = GetManager()->GetPopupMessage(TIDStringLiteral("DefaultPopup"));
			pPopup->Activate(this, IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_CONCEPTART_LOCKED"), 0));
			return true;
		}
	}

	return TDaVinciScrollingSelectItem::ProcessInput(command, inputStream);
}

void TDaVinciConceptArtSelectItem::XML_Serialize(TXMLPropertyFormatter& f)
{
	TDaVinciMenuItem::XML_Serialize(f);
	f.XML_Attr("GalleryName", m_galleryName);
}



TDaVinciConceptArtGallery::TDaVinciConceptArtGallery(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent)
{

}

// UNWRITTEN: /* static */ int TDaVinciConceptArtGallery::GetPicturesUnlocked(TIDString gallery)
// {
//   int total;
//   unsigned char bBonusArt;




























// }

void TDaVinciConceptArtGallery::Init()
{
	TTextureScreenItem::Init();
	SetVisible(false);

	m_pRightSide = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("GalleryRightSide")));
}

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

bool TDaVinciConceptArtGallery::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (TTextureScreenItem::ProcessInput(command, inputStream) == true)
		return true;

	if (command == COMMAND_UI_LEFT)
	{
		int currentIndex = m_textureIndex;

		if (currentIndex > 0)
			currentIndex--;

		SetTextureIndex(currentIndex);

		if (m_pRightSide)
			m_pRightSide->SetTextureIndex(currentIndex);

		return true;
	}

	if (command == COMMAND_UI_RIGHT)
	{
		int currentIndex = m_textureIndex;
		int maxIndex = GetPicturesUnlocked(GetName());

		if (currentIndex < m_dTextureList.Length() - 1 && currentIndex < maxIndex)
			currentIndex++;

		SetTextureIndex(currentIndex);

		if (m_pRightSide)
			m_pRightSide->SetTextureIndex(currentIndex);

		return true;
	}

	return false;
}




TDaVinciCreditsTitleLine::TDaVinciCreditsTitleLine(TString text)
{
	m_text = text;
}

// UNWRITTEN: void TDaVinciCreditsTitleLine::Render(float alpha, int x, int y)
// {
//   int width;




// }




TDaVinciCreditsTextLine::TDaVinciCreditsTextLine(TString leftText, TString rightText)
{
	m_leftText = leftText;
	m_rightText = rightText;
}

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

TDaVinciCreditsItem::~TDaVinciCreditsItem()
{
	ClearAndDelete(m_dPages);
}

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
