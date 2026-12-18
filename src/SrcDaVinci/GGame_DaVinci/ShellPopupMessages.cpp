#include "ShellPopupMessages.h"
#include "TDaVinciDeviceManager.h"
#include "EngineMain.h"
#include "StdSimple.h"
#include "StdGlobalIDStringTable.h"
#include "Main.h"
#include "GO.h"

TDaVinciPopupMessage::TDaVinciPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TGuiPopupMessage(pGui, pParent), m_backgroundVeilColor(0.0f, 0.0f, 0.0f, 0.0f),
	  m_maxAnimationTime(0.3f), m_currentAnimationTime(0.0f), m_backgroundVeilAlpha(0.75f)
{

}

void TDaVinciPopupMessage::Init()
{

	m_pWindow = rtti_cast<TDaVinciResizableWindow>(FindChild(TIDStringLiteral("PopupWindow")));
	m_pWindowBackground = rtti_cast<TDaVinciResizableBackgroundWindow>(FindChild(TIDStringLiteral("PopupWindowBackground")));
}

bool TDaVinciPopupMessage::ProcessInput(COMMAND command, INPUT_STREAM)
{
	if (m_ePopupAnimationState != POPUP_Displaying)
		return true;

	if (command == COMMAND_UI_SELECT)
	{
		if (TManager_DaVinci::m_gameMode == GAMEMODE_Game)
			GetManager()->PlaySound(8, false); // "keypad_enter" in IDaVinciGameShell::InitSounds
		else
			GetManager()->PlaySound(2, false); // "keypad_enter" in IDaVinciShell::InitSounds

		Deactivate();
		return true;
	}

	return false;
}

void TDaVinciPopupMessage::Render()
{
	TGORender::DrawScreenFilter(m_backgroundVeilColor, false, true);

	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
	{
		dChildren[i]->Render();
	}

	TLineWrappedTextScreenItem::Render();
}

void TDaVinciPopupMessage::UpdateAlpha()
{
	float currentAlpha = MClamp(m_currentAnimationTime / m_maxAnimationTime, 0.0f, 1.0f);

	SetRunTimeAlpha(currentAlpha);

	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
	{
		dChildren[i]->SetRunTimeAlpha(currentAlpha);
	}

	m_backgroundVeilColor.a = m_backgroundVeilAlpha * currentAlpha;
}

void TDaVinciPopupMessage::Tick(float elapsed) // NONMATCHING: our CW auto-inlines UpdateAlpha here (retail calls it); bytes otherwise as retail with -inline on
{
	TNewScreenItem::Tick(elapsed);

	if (m_ePopupAnimationState == POPUP_Opening)
	{
		m_currentAnimationTime += elapsed;

		if (m_currentAnimationTime > m_maxAnimationTime)
		{
			m_ePopupAnimationState = POPUP_Displaying;
			m_currentAnimationTime = m_maxAnimationTime;
		}
	}
	else if (m_ePopupAnimationState == POPUP_Closing)
	{
		m_currentAnimationTime -= elapsed;

		if (m_currentAnimationTime < 0.0f)
		{
			Terminate();
		}
	}
	else if (m_ePopupAnimationState == POPUP_Displaying)
	{
		if (m_autoDeactivateTime > 0.0f)
		{
			m_autoDeactivateTime -= elapsed;

			if (m_autoDeactivateTime < 0.0f)
			{
				Deactivate();
			}
		}
	}

	UpdateAlpha();

	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); i++)
	{
		dChildren[i]->Tick(elapsed);
	}
}

void TDaVinciPopupMessage::UpdateButtons()
{
	TNewScreenItem* pSelectButton = FindChild(TIDStringLiteral("SelectButton"));

	if (pSelectButton)
	{
		pSelectButton->m_verticalOffset = GetPopupHeight() - 76.0f;

		if (m_autoDeactivateTime > 0.0f)
			pSelectButton->SetVisible(false);
		else
			pSelectButton->SetVisible(true);
	}
}

void TDaVinciPopupMessage::UpdateSize()
{
	float popupHeight = GetPopupHeight();

	m_verticalOffset = -popupHeight / 2.0f;

	if (m_pWindow)
		m_pWindow->ResizeHeight((int)popupHeight);

	if (m_pWindowBackground)
		m_pWindowBackground->ResizeHeight((int)(popupHeight - 64.0f));
}

// UNWRITTEN: void TDaVinciPopupMessage::OnActivated()
// {
//   TNewScreenItem* pSelectButton;













// }

void TDaVinciPopupMessage::Deactivate()
{
	if (m_ePopupAnimationState == POPUP_Closing)
		return;



	m_currentAnimationTime = m_maxAnimationTime;
	m_ePopupAnimationState = POPUP_Closing;
}

int TDaVinciPopupMessage::GetPopupHeight()
{
	TNewScreenItem* pSelectButton = FindChild(TIDStringLiteral("SelectButton"));

	if (pSelectButton && pSelectButton->m_bIsVisible)
		return 24.0f + (m_lineWrapper.m_numLines + 1) * m_lineHeightOverride;
	else
		return (m_lineWrapper.m_numLines + 1) * m_lineHeightOverride;
}



TDaVinciChoicePopupMessage::TDaVinciChoicePopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciPopupMessage(pGui, pParent)
{
	m_yesText = IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_YES"), 0).UnicodeString();
	m_noText = IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_NO"), 0).UnicodeString();
}









void TDaVinciChoicePopupMessage::UpdateButtons()
{
	TDaVinciPopupMessage::UpdateButtons();

	TNewScreenItem* pDPadIcon = FindChild(TIDStringLiteral("DPadIcon"));
	TNewScreenItem* pScrollText = FindChild(TIDStringLiteral("ScrollText"));

	if (pDPadIcon)
		pDPadIcon->m_verticalOffset = GetPopupHeight() - 76.0f;

	if (pScrollText)
		pScrollText->m_verticalOffset = GetPopupHeight() - 76.0f;
}

int TDaVinciChoicePopupMessage::GetPopupHeight()
{
	return 30.0f + TDaVinciPopupMessage::GetPopupHeight();
}

void TDaVinciChoicePopupMessage::OnActivated()
{
	TDaVinciPopupMessage::OnActivated();
	m_bSelectedYes = false;
	UpdateReturnCode();
}

// UNWRITTEN: void TDaVinciChoicePopupMessage::Render()
// {
//   TVector2 location;























// }

bool TDaVinciChoicePopupMessage::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (m_ePopupAnimationState != POPUP_Displaying)
		return true;

	if (TDaVinciPopupMessage::ProcessInput(command, inputStream) == true)
		return true;

	if (command == COMMAND_UI_RIGHT || command == COMMAND_UI_LEFT)
	{
		if (m_bSelectedYes == true)
			m_bSelectedYes = false;
		else
			m_bSelectedYes = true;

		GetParentGui()->m_pGuiMan->PlaySound(1, false); // "keypad_move" in IDaVinciShell::InitSounds ("button_fail" in IDaVinciGameShell's)
		UpdateReturnCode();

		return true;
	}

	return false;
}

void TDaVinciChoicePopupMessage::ProcessClick(TVector2& pos)
{
	int button;
	TVector2 location;


	button = -1; GetRenderPosition(location);

	location.y += GetPopupHeight() - 74.0f;

	if (pos.x < location.x && pos.x > location.x - 60.0f && pos.y > location.y && pos.y < location.y + 40.0f)
		button = 0;

	if (pos.x > location.x && pos.x < location.x + 120.0f && pos.y > location.y && pos.y < location.y + 40.0f)
		button = 1;


	if (button == 0)
	{
		m_bSelectedYes = true;
		UpdateReturnCode();
		ProcessInput(COMMAND_UI_SELECT, INPUT_STREAM_0);
		return;
	}
	if (button == 1)
	{
		m_bSelectedYes = false;
		UpdateReturnCode();
		ProcessInput(COMMAND_UI_SELECT, INPUT_STREAM_0);
	}
}



TDaVinciControllerPopupMessage::TDaVinciControllerPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciPopupMessage(pGui, pParent)
{

}











void TDaVinciControllerPopupMessage::Tick(float elapsed)
{
	TDaVinciPopupMessage::Tick(elapsed);

	if (TDaVinciControllerManager::IsPrimaryControllerAvailable() == true)
	{

		Deactivate();
	}

}



















bool TDaVinciControllerPopupMessage::ProcessInput(COMMAND, INPUT_STREAM) { return false; }










void TDaVinciMemoryCardPopup::OnActivated()
{
	TDaVinciPopupMessage::OnActivated();

	m_totalMemoryCardElapsed = 0.0f;
	m_popupReturnCode = 0;
	m_readyToSaveCountdown = 0.1f;
}

void TDaVinciMemoryCardPopup::Tick(float elapsed)
{
	TDaVinciPopupMessage::Tick(elapsed);

	Sessions::TMemoryUnit* memoryUnit = TDaVinciMemoryUnitManager::GetInstance()->GetMemoryUnit(TDaVinciMemoryUnitManager::GetInstance()->GetMemoryCardPort());

	if (!memoryUnit && m_popupReturnCode == POPUP_PENDING)

		m_popupReturnCode = POPUP_FAILURE;


	if (m_ePopupAnimationState != POPUP_Displaying)
		return;


	if (m_readyToSaveCountdown >= 0.0f)
		m_readyToSaveCountdown -= elapsed;

	if (!memoryUnit && m_popupReturnCode == POPUP_PENDING && m_ePopupAnimationState == POPUP_Displaying) // QUIRK: the earlier null check already set POPUP_FAILURE
	{
		m_popupReturnCode = POPUP_FAILURE;
		Deactivate();
	}

	m_totalMemoryCardElapsed += elapsed;

	if (m_totalMemoryCardElapsed > 3.0f && m_ePopupAnimationState == POPUP_Displaying)

		Deactivate();

}





bool TDaVinciMemoryCardPopup::ProcessInput(COMMAND, INPUT_STREAM) { return true; }

void TDaVinciMemoryCardPopup::Deactivate()
{
	TDaVinciPopupMessage::Deactivate();
}



TDaVinciFormattingPopupMessage::TDaVinciFormattingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryCardPopup(pGui, pParent)
{

}

void TDaVinciFormattingPopupMessage::Tick(float elapsed)
{
	TDaVinciMemoryCardPopup::Tick(elapsed);

	if (IsReadyToSave() == false)
		return;

	if (m_popupReturnCode == POPUP_PENDING)
	{
		if (TDaVinciMemoryUnitManager::GetInstance()->FormatMemoryUnit(TDaVinciMemoryUnitManager::GetInstance()->GetMemoryCardPort()) == true)
			m_popupReturnCode = POPUP_SUCCESS;
		else
			m_popupReturnCode = POPUP_FAILURE;
	}
}




TDaVinciLoadingPopupMessage::TDaVinciLoadingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryCardPopup(pGui, pParent)
{

}

void TDaVinciLoadingPopupMessage::Tick(float elapsed)
{
	TDaVinciMemoryCardPopup::Tick(elapsed);

	if (IsReadyToSave() == false)
		return;

	if (m_popupReturnCode == POPUP_PENDING)
	{
		if (TDaVinciMemoryUnitManager::GetInstance()->LoadSession(TDaVinciMemoryUnitManager::GetInstance()->GetNameToLoad()) == true)
			m_popupReturnCode = POPUP_SUCCESS;
		else
			m_popupReturnCode = POPUP_FAILURE;
	}
}



TDaVinciSavingPopupMessage::TDaVinciSavingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryCardPopup(pGui, pParent)
{

}

void TDaVinciSavingPopupMessage::Tick(float elapsed)
{
	TDaVinciMemoryCardPopup::Tick(elapsed);

	if (IsReadyToSave() == false)
		return;

	if (m_popupReturnCode == POPUP_PENDING)
	{
		if (TDaVinciMemoryUnitManager::GetInstance()->SaveCurrentSession() == true)
			m_popupReturnCode = POPUP_SUCCESS;
		else
			m_popupReturnCode = POPUP_FAILURE;
	}
}



TDaVinciDeletingPopupMessage::TDaVinciDeletingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryCardPopup(pGui, pParent)
{

}

void TDaVinciDeletingPopupMessage::Tick(float elapsed)
{
	TDaVinciMemoryCardPopup::Tick(elapsed);

	if (IsReadyToSave() == false)
		return;

	if (m_popupReturnCode == POPUP_PENDING)
	{
		if (TDaVinciMemoryUnitManager::GetInstance()->DeleteSession(TDaVinciMemoryUnitManager::GetInstance()->GetNameToDelete()) == true)
			m_popupReturnCode = POPUP_SUCCESS;
		else
			m_popupReturnCode = POPUP_FAILURE;
	}
}



TDaVinciLoadingPreviewsPopupMessage::TDaVinciLoadingPreviewsPopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMemoryCardPopup(pGui, pParent)
{

}

void TDaVinciLoadingPreviewsPopupMessage::Tick(float elapsed)
{
	TDaVinciMemoryCardPopup::Tick(elapsed);

	if (IsReadyToSave() == false)
		return;

	if (m_popupReturnCode == POPUP_PENDING)
	{
		if (TDaVinciMemoryUnitManager::GetInstance()->UpdateSessionHeadersInMemory() == true)
			m_popupReturnCode = POPUP_SUCCESS;
		else
			m_popupReturnCode = POPUP_FAILURE;
	}
}
