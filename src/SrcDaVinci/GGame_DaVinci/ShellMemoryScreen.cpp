#include "ShellMemoryScreen.h"
#include "ShellBonusContentScreen.h"
#include "TDaVinciDeviceManager.h"
#include "TDaVinciLoadSaveInterface.h"
#include "EGInterface.h"
#include "GameAPI.h"
#include "GameExec.h"
const char* SLOT_NAMES[] =
{
	"Save1", "Save2", "Save3", "Save4", "Save5",
	"Save6", "Save7", "Save8", "Save9", "Save10", 0
};
bool TDaVinciNewGameMenuItem::m_sbMissionEndSave;
bool TDaVinciMemoryFlowItem::m_sbMemoryCardRemoved;
TDaVinciMemoryScreen::TDaVinciMemoryScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TGuiScreen(pGui, pParent)
{

}
#include "Main.h"
void TDaVinciMemoryScreen::Init()
{


	AddScreenItemToFade(TIDStringLiteral("NewGame"));
	AddScreenItemToFade(TIDStringLiteral("LoadGame"));
	AddScreenItemToFade(TIDStringLiteral("QuitGame"));

	AddScreenItemToFade(TIDStringLiteral("Title"));

	AddScreenItemToFade(TIDStringLiteral("MenuHightlightLeftPointer"));
	AddScreenItemToFade(TIDStringLiteral("MenuHightlightRightPointer"));

	AddScreenItemToFade(TIDStringLiteral("ScrollText"));
	AddScreenItemToFade(TIDStringLiteral("SelectButton"));
	AddScreenItemToFade(TIDStringLiteral("DPadIcon"));
}
#include "StdGlobalIDStringTable.h"








void TDaVinciMemoryScreen::StartTransitionIn()
{
	TGuiScreen::StartTransitionIn();

	if (GetManager()->GetLastGui() && GetManager()->GetLastGui()->m_name == TIDStringLiteral("start_screen"))
	{
		m_bNeedsToFadeIn = true;
		m_transitionTime = 1.0f;
	}
	else
	{
		m_bNeedsToFadeIn = false;
		m_transitionTime = 0.25f;
	}

	if (m_bNeedsToFadeIn == true)
	{
		for (int i = 0; i < m_dItemsToFade.Length(); i++)
		{
			m_dItemsToFade[i]->SetRunTimeAlpha(0.0f);
			m_dItemsToFade[i]->SetVisible(false);
		}
	}
}

void TDaVinciMemoryScreen::TransitionTick(float elapsed)
{
	TGuiScreen::TransitionTick(elapsed);

	if (m_bNeedsToFadeIn == true)
	{
		float alpha = m_totalElapsed / m_transitionTime;

		for (int i = 0; i < m_dItemsToFade.Length(); i++)
		{
			m_dItemsToFade[i]->SetRunTimeAlpha(alpha);
			m_dItemsToFade[i]->SetVisible(true);
		}
	}
}

void TDaVinciMemoryScreen::OnTransitionInCompleted()
{
	TGuiScreen::OnTransitionInCompleted();

	if (m_bNeedsToFadeIn == true)
	{
		for (int i = 0; i < m_dItemsToFade.Length(); i++)
		{
			m_dItemsToFade[i]->SetRunTimeAlpha(1.0f);
		}
	}

	m_bNeedsToFadeIn = false;
	m_transitionTime = 0.25f;


	GetManager()->ResetGuiStack();
	TDaVinciMemoryUnitManager::GetInstance()->ClearLastKnownMemoryCard();
}



TDaVinciMemoryScreenMenuItem::TDaVinciMemoryScreenMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent)
{

}

void TDaVinciMemoryScreenMenuItem::Init()
{
	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("LoadGame"))
		m_eMemoryScreenType = MemoryScreen_LoadGame;
	else if (m_name == TIDStringLiteral("NewGame"))
		m_eMemoryScreenType = MemoryScreen_NewGame;
	else
		m_eMemoryScreenType = MemoryScreen_QuitGame;


	if (m_eMemoryScreenType == MemoryScreen_QuitGame)
		SetVisible(false);

}




void TDaVinciMemoryScreenMenuItem::OnScreenSetFocus() { }


void TDaVinciMemoryScreenMenuItem::SetVisible(bool visible)
{
	if (m_eMemoryScreenType == MemoryScreen_QuitGame && visible == true)
		return;


	TNewScreenItem::SetVisible(visible);
}

void TDaVinciMemoryScreenMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
{


	if (m_eMemoryScreenType == MemoryScreen_QuitGame)
	{
		if (pPopupMessage->m_popupReturnCode == POPUP_YES)
		{
			g_pGInterface->pEngine->Sys_Quit();
		}

		return;
	}

	TDaVinciMemoryUnitManager::GetInstance()->HandlePopupReturnCode(this, pPopupMessage->m_popupReturnCode);
}

// UNWRITTEN: void TDaVinciMemoryScreenMenuItem::OnFinishedLoadingPreviews()
// {
//   TArray sessionHeaders;
//   TMemoryUnit* memoryUnit;
//   TGuiPopupMessage* popupMessage;
//   TGuiPopupMessage* popupMessage;

































// }

void TDaVinciMemoryScreenMenuItem::OnContinueWithoutSaving()
{
	TDaVinciLoadSaveInterface::GetInstance()->UnloadCurrentSession();
	GetParentGui()->GetScreen()->StartTransitionOut(TIDStringLiteral("main_menu"));
}

// UNWRITTEN: unsigned char TDaVinciMemoryScreenMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopupMessage;



























// }











































void TDaVinciMemoryFlowItem::Init()
{
	m_pNumber = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("SlotNumber")));
	m_pHeader = rtti_cast<TDaVinciMemoryScreenHeader>(GetParentGui()->FindItem(TIDStringLiteral("MemoryScreenHeader")));

	TDaVinciMenuItem::Init();
}

// UNWRITTEN: void TDaVinciMemoryFlowItem::OnSetFocus()
// {


// }

void TDaVinciMemoryFlowItem::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);

	if (m_pNumber)
		m_pNumber->SetRunTimeAlpha(alpha);
}

void TDaVinciMemoryFlowItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pNumber)
		m_pNumber->SetColorID(colorID);
}

// UNWRITTEN: void TDaVinciMemoryFlowItem::OnScreenSetFocus()
// {



// }

void TDaVinciMemoryFlowItem::Tick(float elapsed)
{
	TDaVinciMenuItem::Tick(elapsed);

	if (GetParentGui()->GetScreen()->m_transitionState == Screen_Transition_Out)
		return;


	if (!m_slotIndex && !m_sbMemoryCardRemoved)
	{
		if (TDaVinciMemoryUnitManager::GetInstance()->PollForMemoryCardStatus(this, 0) == false)
			m_sbMemoryCardRemoved = true;
	}
}



































void TDaVinciMemoryFlowItem::OnMemoryCardChanged() { OnNavigatePreviousPage(); }




void TDaVinciMemoryFlowItem::OnMemoryCardRemoved() { OnNavigatePreviousPage(); }


// UNWRITTEN: unsigned char TDaVinciMemoryFlowItem::FindSavedGameHeader(TPlayerSessionHeader& header) const
// {
//   TArray sessionHeaders;
//   int i;
//   TString headerName;













// }






void TDaVinciMemoryFlowItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage) // NONMATCHING: compiler fills the status branch delay slot
{


	if (TDaVinciMemoryUnitManager::GetInstance()->HandlePopupReturnCode(this, pPopupMessage->m_popupReturnCode) == true)
		return;

	if (m_sbMemoryCardRemoved == false && TDaVinciMemoryUnitManager::GetInstance()->PollForMemoryCardStatus(this, 0) == false)
	{
		m_sbMemoryCardRemoved = true;
	}

}

void TDaVinciMemoryFlowItem::XML_Serialize(TXMLPropertyFormatter& f)
{
	TDaVinciMenuItem::XML_Serialize(f);
	f.XML_Attr("SlotIndex", m_slotIndex);
}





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

void TDaVinciNewGameMenuItem::OnFinishedFormatting()
{
	TDaVinciMemoryUnitManager::GetInstance()->StartSessionSaving(this, SLOT_NAMES[m_slotIndex], 0, false, false);
}

void TDaVinciNewGameMenuItem::OnFinishedDeleting()
{
	TDaVinciMemoryUnitManager::GetInstance()->StartSessionPreviewsLoading(this, 0, true);
}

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

bool TDaVinciNewGameMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (command == COMMAND_UI_SELECT)
	{
		if (TManager_DaVinci::m_gameMode == GAMEMODE_Game)
			GetManager()->PlaySound(8, false); // "keypad_enter" in IDaVinciGameShell::InitSounds
		else
			GetManager()->PlaySound(2, false); // "keypad_enter" in IDaVinciShell::InitSounds

		TDaVinciPopupMessage* pPopupMessage = rtti_cast<TDaVinciPopupMessage>(GetManager()->GetPopupMessage(TIDStringLiteral("ChoicePopup")));
		pPopupMessage->Activate(this, IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_SAVE_CONFIRM"), 0));
		pPopupMessage->SetYesAsDefault();
		m_bConfirmSave = true;
		return true;
	}

	if (command == COMMAND_UI_DELETE || command == COMMAND_UI_X)
	{
		TPlayerSessionHeader header;
		if (FindSavedGameHeader(header) == false)
		{
			TGuiPopupMessage* pPopupMessage = GetManager()->GetPopupMessage(TIDStringLiteral("DefaultPopup"));
			pPopupMessage->Activate(this, IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_DELETING_EMPTY"), 0));
			return true;
		}

		TDaVinciMemoryUnitManager::GetInstance()->StartSessionDeleting(this, SLOT_NAMES[m_slotIndex], 0, false);
		return true;
	}


	return TDaVinciMenuItem::ProcessInput(command, inputStream) == true;


}



TDaVinciLoadGameMenuItem::TDaVinciLoadGameMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryFlowItem(pGui, pParent)
{

}



void TDaVinciLoadGameMenuItem::OnFinishedLoading() { OnNavigateNextPage(); }


bool TDaVinciLoadGameMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (command == COMMAND_UI_SELECT)
	{
		if (TManager_DaVinci::m_gameMode == GAMEMODE_Game)
			GetManager()->PlaySound(8, false); // "keypad_enter" in IDaVinciGameShell::InitSounds
		else
			GetManager()->PlaySound(2, false); // "keypad_enter" in IDaVinciShell::InitSounds

		TPlayerSessionHeader header;
		if (FindSavedGameHeader(header) == false)
		{
			TGuiPopupMessage* pPopupMessage = GetManager()->GetPopupMessage(TIDStringLiteral("DefaultPopup"));
			pPopupMessage->Activate(this, IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_LOADING_EMPTY"), 0));
			return true;
		}

		TDaVinciMemoryUnitManager::GetInstance()->StartSessionLoading(this, SLOT_NAMES[m_slotIndex], 0);
		return true;
	}


	return TDaVinciMenuItem::ProcessInput(command, inputStream) == true;


}



TDaVinciMemoryScreenHeader::TDaVinciMemoryScreenHeader(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{

}

void TDaVinciMemoryScreenHeader::Init()
{

	m_pDate = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("Date")));
	m_pTime = rtti_cast<TAsciiTextScreenItem>(FindChild(TIDStringLiteral("Time")));
	m_pThumbnail = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("Thumbnail")));
}




void TDaVinciMemoryScreenHeader::OnScreenSetFocus() { SetChildrenVisible(false); }

























void TDaVinciMemoryScreenHeader::UpdateDateTime(TPlayerSessionHeader& header)
{
	TString time;
	TString date;
	TString sessionName;
	header.GetSessionName(sessionName);

	TDaVinciMemoryUnitManager::GetInstance()->GetSessionLastModifiedTimestamp(sessionName, date, time, 0);

	if (m_pTime)
		m_pTime->SetText(time);

	if (m_pDate)
		m_pDate->SetText(date);
}
