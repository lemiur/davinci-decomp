#include "ShellMemoryScreen.h"
#include "ShellBonusContentScreen.h"


bool TDaVinciNewGameMenuItem::m_sbMissionEndSave;









TDaVinciMemoryScreen::TDaVinciMemoryScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TGuiScreen(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciMemoryScreen::Init()
// {














// }









// UNWRITTEN: void TDaVinciMemoryScreen::StartTransitionIn()
// {
//   int i;




















// }

// UNWRITTEN: void TDaVinciMemoryScreen::TransitionTick(float elapsed)
// {
//   float alpha;
//   int i;










// }

// UNWRITTEN: void TDaVinciMemoryScreen::OnTransitionInCompleted()
// {
//   int i;















// }



TDaVinciMemoryScreenMenuItem::TDaVinciMemoryScreenMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent)
{

}

void TDaVinciMemoryScreenMenuItem::Init()
{
	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("LoadGame"))
		m_eMemoryScreenType = MEMORY_LOAD;
	else if (m_name == TIDStringLiteral("NewGame"))
		m_eMemoryScreenType = MEMORY_NEW;
	else
		m_eMemoryScreenType = MEMORY_OTHER;


	if (m_eMemoryScreenType == MEMORY_OTHER)
		SetVisible(false);

}




void TDaVinciMemoryScreenMenuItem::OnScreenSetFocus() { }


void TDaVinciMemoryScreenMenuItem::SetVisible(bool visible)
{
	if (m_eMemoryScreenType == MEMORY_OTHER && visible == true)
		return;


	TNewScreenItem::SetVisible(visible);
}

// UNWRITTEN: void TDaVinciMemoryScreenMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {













// }

// UNWRITTEN: void TDaVinciMemoryScreenMenuItem::OnFinishedLoadingPreviews()
// {
//   TArray sessionHeaders;
//   TMemoryUnit* memoryUnit;
//   TGuiPopupMessage* popupMessage;
//   TGuiPopupMessage* popupMessage;

































// }

// UNWRITTEN: void TDaVinciMemoryScreenMenuItem::OnContinueWithoutSaving()
// {


// }

// UNWRITTEN: unsigned char TDaVinciMemoryScreenMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopupMessage;



























// }











































// UNWRITTEN: void TDaVinciMemoryFlowItem::Init()
// {




// }

// UNWRITTEN: void TDaVinciMemoryFlowItem::OnSetFocus()
// {


// }

// UNWRITTEN: void TDaVinciMemoryFlowItem::SetRunTimeAlpha(float alpha)
// {




// }

void TDaVinciMemoryFlowItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pNumber)
		m_pNumber->SetColorID(colorID);
}

// UNWRITTEN: void TDaVinciMemoryFlowItem::OnScreenSetFocus()
// {



// }

// UNWRITTEN: void TDaVinciMemoryFlowItem::Tick(float elapsed)
// {











// }



































void TDaVinciMemoryFlowItem::OnMemoryCardChanged() { OnNavigatePreviousPage(); }




void TDaVinciMemoryFlowItem::OnMemoryCardRemoved() { OnNavigatePreviousPage(); }


// UNWRITTEN: unsigned char TDaVinciMemoryFlowItem::FindSavedGameHeader(TPlayerSessionHeader& header) const
// {
//   TArray sessionHeaders;
//   int i;
//   TString headerName;













// }






// UNWRITTEN: void TDaVinciMemoryFlowItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {










// }

// UNWRITTEN: void TDaVinciMemoryFlowItem::XML_Serialize(TXMLPropertyFormatter& f)
// {


// }





TDaVinciNewGameMenuItem::TDaVinciNewGameMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryFlowItem(pGui, pParent), m_bConfirmSave(false), m_bContinueWithoutSaving(false)
{


}

void TDaVinciNewGameMenuItem::OnContinueWithoutSaving()
{
	if (m_sbMissionEndSave == true)
	{
		TDaVinciMissionEndItem::m_sbCloseGameHud = true;
		OnNavigatePreviousPage();
	}
	else
		OnNavigateNextPage();
}

// UNWRITTEN: void TDaVinciNewGameMenuItem::OnFinishedFormatting()
// {

// }

// UNWRITTEN: void TDaVinciNewGameMenuItem::OnFinishedDeleting()
// {

// }

// UNWRITTEN: void TDaVinciNewGameMenuItem::OnFinishedLoadingPreviews()
// {



// }

void TDaVinciNewGameMenuItem::OnFinishedSaving()
{
	if (m_sbMissionEndSave == true)
	{
		TDaVinciMissionEndItem::m_sbCloseGameHud = true;
		OnNavigatePreviousPage();
	}
	else
		OnNavigateNextPage();
}

// UNWRITTEN: void TDaVinciNewGameMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {
//   TString sessionName;
//   TGuiPopupMessage* pPopupMessage;


































// }

// UNWRITTEN: unsigned char TDaVinciNewGameMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TPlayerSessionHeader header;
//   TGuiPopupMessage* pPopupMessage;






























// }



TDaVinciLoadGameMenuItem::TDaVinciLoadGameMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryFlowItem(pGui, pParent)
{

}



void TDaVinciLoadGameMenuItem::OnFinishedLoading() { OnNavigateNextPage(); }


// UNWRITTEN: unsigned char TDaVinciLoadGameMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TPlayerSessionHeader header;
//   TGuiPopupMessage* pPopupMessage;





















// }



TDaVinciMemoryScreenHeader::TDaVinciMemoryScreenHeader(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciMemoryScreenHeader::Init()
// {




// }




void TDaVinciMemoryScreenHeader::OnScreenSetFocus() { SetChildrenVisible(false); }

























// UNWRITTEN: void TDaVinciMemoryScreenHeader::UpdateDateTime(TPlayerSessionHeader& header)
// {
//   TString time;
//   TString date;
//   TString sessionName;









// }
