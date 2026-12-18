#include "ShellPauseScreen.h"
#include "TDaVinciLoadSaveInterface.h"
#include "IDaVinciGameShell.h"
#include "ShellPopupMessages.h"
#include "EGInterface.h"
#include "EGlobalInterfaceTexture.h"
#include "TXMLPropertyFormatter.h"








TDaVinciPauseScreen::TDaVinciPauseScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryScreen(pGui, pParent)
{

}

void TDaVinciPauseScreen::Init()
{
	TDaVinciDirectoryScreen::Init();

	AddScreenItemToFade(TIDStringLiteral("PauseScreenWindowBackground"));
	AddScreenItemToFade(TIDStringLiteral("PauseScreenWindow"));
	AddScreenItemToFade(TIDStringLiteral("Resume"));
	AddScreenItemToFade(TIDStringLiteral("Objectives"));
	AddScreenItemToFade(TIDStringLiteral("Options"));
	AddScreenItemToFade(TIDStringLiteral("Secrets"));
	AddScreenItemToFade(TIDStringLiteral("Restart"));
	AddScreenItemToFade(TIDStringLiteral("Quit"));
}




TDaVinciLDScreen::TDaVinciLDScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryScreen(pGui, pParent), m_pTriggerWhenFinished(0)
{


}

void TDaVinciLDScreen::Init()
{
	TDaVinciDirectoryScreen::Init();

	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
	{
		AddScreenItemToFade(dChildren[i]->GetName());
	}
}

bool TDaVinciLDScreen::ProcessInput(COMMAND command, INPUT_STREAM)
{
	if (command == COMMAND_UI_SELECT)
	{
		TNotePageThroughItem* pNotePage = rtti_cast<TNotePageThroughItem>(m_pParentGui->m_pFocusScreenItem);

		if (pNotePage)
			return false;

		IDaVinciGameShell::GetInstance()->CloseGameHud(m_pParentGui);


		return true;
	}

	return false;
}







void TDaVinciLDScreen::OnScreenRemoveFocus()
{


	if (m_pTriggerWhenFinished)
		IObject::GlobalSendTrigger(m_pTriggerWhenFinished, false, 0, false, 0, false);
}



TDaVinciPauseMenuItem::TDaVinciPauseMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent), m_eMenuType(PauseMenuType_Default)
{


}

void TDaVinciPauseMenuItem::Init()
{
	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("Resume"))
		m_eMenuType = PauseMenuType_Resume;
	else if (m_name == TIDStringLiteral("Restart"))
		m_eMenuType = PauseMenuType_Restart;
	else if (m_name == TIDStringLiteral("Quit"))
		m_eMenuType = PauseMenuType_Quit;
	else if (m_name == TIDStringLiteral("Save"))
		m_eMenuType = PauseMenuType_SaveGame;
	else if (m_name == TIDStringLiteral("Continue"))
		m_eMenuType = PauseMenuType_Continue;
}

void TDaVinciPauseMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
{


	if (pPopupMessage->m_popupReturnCode == POPUP_YES)
	{
		if (m_eMenuType == PauseMenuType_Quit)
		{
			IDaVinciGameShell::GetInstance()->QuitLevel();
		}
		else if (m_eMenuType == PauseMenuType_Restart)
		{
			TDaVinciLoadSaveInterface::GetInstance()->ClearCheckpoint();
			IDaVinciGameShell::GetInstance()->RestartLevel();
		}
	}

	if (m_eMenuType == PauseMenuType_SaveGame)
		TDaVinciMemoryUnitManager::GetInstance()->HandlePopupReturnCode(this, pPopupMessage->m_popupReturnCode);
}




void TDaVinciPauseMenuItem::OnFinishedLoadingPreviews() { OnNavigateNextPage(); }


void TDaVinciPauseMenuItem::OnSetFocus()
{
	TDaVinciMenuItem::OnSetFocus();
}

void TDaVinciPauseMenuItem::OnRemoveFocus()
{
	TDaVinciMenuItem::OnRemoveFocus();
}

// UNWRITTEN: unsigned char TDaVinciPauseMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopupMessage;
//   TGuiPopupMessage* pPopupMessage;




















































// }







TDaVinciPauseObjectivesList::TDaVinciPauseObjectivesList(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{

}

void TDaVinciPauseObjectivesList::Init()
{
	int dummyHeight;
	int dummyWidth;



	m_shieldOffTexture = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\objectives\\dvc_obj_shield_off"), &dummyWidth, &dummyHeight, true, false, true);
	m_shieldOnTexture = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\objectives\\dvc_obj_shield_on"), &dummyWidth, &dummyHeight, true, false, true);
	m_lineTexture = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\objectives\\dvc_obj_streamline"), &dummyWidth, &dummyHeight, true, false, true);

	m_activeColor = GetManager()->GetColor(10);
	m_completeColor = GetManager()->GetColor(9);
}

// UNWRITTEN: void SortObjectives(TArray<TObjective>& dObjectives)
// {
//   int length;
//   int i;
//   int j;
//   TObjective temp;











// }

// UNWRITTEN: void TDaVinciPauseObjectivesList::OnScreenSetFocus()
// {
//   int i;
//   TText localizedText;
//   int maxWidth;
//   TLineWrappedText lineWrappedText;




















// }

// UNWRITTEN: void TDaVinciPauseObjectivesList::RenderHeading(int yCordinate, bool bCompleted)
// {
//   unsigned int renderFlags;
//   TVector2 shieldUpperLeftCorner;
//   TVector2 shieldLowerRightCorner;
//   TRGBA shieldColor;
//   TRGBA lineColor;
//   TVector2 rightBarUpperLeftCorner;
//   TVector2 rightBarLowerRightCorner;
//   TVector2 leftBarUpperLeftCorner;
//   TVector2 leftBarLowerRightCorner;













// }

// UNWRITTEN: void TDaVinciPauseObjectivesList::Render()
// {
//   TVector2 location;
//   int totalRenderedLines;
//   int objectiveIndex;
//   TLineWrappedText currentObjective;
//   int lineIndex;
//   int leftMargin;
//   int topMargin;





































// }

bool TDaVinciPauseObjectivesList::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (TNewScreenItem::ProcessInput(command, inputStream) == true)
		return true;

	if (command == COMMAND_UI_DOWN)
	{
		if (m_currentObjectiveIndex < m_activeObjectives - 1)
			m_currentObjectiveIndex++;

		return true;
	}

	if (command == COMMAND_UI_UP)
	{
		if (m_currentObjectiveIndex > 0)
			m_currentObjectiveIndex--;

		return true;
	}

	return false;
}




TNotePageThroughItem::TNotePageThroughItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TLineWrappedTextScreenItem(pGui, pParent)
{

}

void TNotePageThroughItem::Init()
{


	m_pNextButton = rtti_cast<TButtonPrompt>(GetParentGui()->FindItem(TIDStringLiteral("NextButton")));
	m_pPreviousButton = rtti_cast<TButtonPrompt>(GetParentGui()->FindItem(TIDStringLiteral("PreviousButton")));
}

void TNotePageThroughItem::OnScreenSetFocus()
{


	SetVisible(false);

	if (m_pNextButton)
		m_pNextButton->SetVisible(false);

	if (m_pPreviousButton)
		m_pPreviousButton->SetVisible(false);
}

// UNWRITTEN: void TNotePageThroughItem::OnSetFocus()
// {



































// }





void TNotePageThroughItem::OnRemoveFocus() { SetVisible(false); }


bool TNotePageThroughItem::ProcessInput(COMMAND command, INPUT_STREAM)
{
	if (command == COMMAND_UI_SELECT && (m_nextPage == TIDString()) == false)
	{
		TDaVinciLDScreen* pScreen = rtti_cast<TDaVinciLDScreen>(GetParentGui()->GetScreen());

		if (pScreen)
			if (pScreen->m_pTriggerWhenPageNext) IObject::GlobalSendTrigger(pScreen->m_pTriggerWhenPageNext, false, 0, false, 0, false);

		GetParentGui()->SetFocus(m_nextPage);
		return true;
	}

	if (command == COMMAND_UI_BACK && (m_previousPage == TIDString()) == false)
	{
		GetParentGui()->SetFocus(m_previousPage);
		return true;
	}

	if (command == COMMAND_UI_SELECT)
	{
		IDaVinciGameShell::GetInstance()->CloseGameHud(GetParentGui());











		return true;
	}

	return false;
}

void TNotePageThroughItem::XML_Serialize(TXMLPropertyFormatter& f)
{
	TLineWrappedTextScreenItem::XML_Serialize(f);

	f.XML_Attr("NextPage", m_nextPage);
	f.XML_Attr("PreviousPage", m_previousPage);
}
