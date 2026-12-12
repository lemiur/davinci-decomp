#include "ShellPopupMessages.h"
#include "TDaVinciDeviceManager.h"






TDaVinciPopupMessage::TDaVinciPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
	: TGuiPopupMessage(pGui, pParent), m_backgroundVeilColor(0.0f, 0.0f, 0.0f, 0.0f),
	  m_maxAnimationTime(0.3f), m_currentAnimationTime(0.0f), m_backgroundVeilAlpha(0.75f)
{

}

void TDaVinciPopupMessage::Init()
{

	m_pWindow = rtti_cast<TDaVinciResizableWindow>(FindChild(TIDStringLiteral("PopupWindow")));
	m_pWindowBackground = rtti_cast<TDaVinciResizableBackgroundWindow>(FindChild(TIDStringLiteral("PopupWindowBackground")));
}

// UNWRITTEN: unsigned char TDaVinciPopupMessage::ProcessInput(COMMAND command, INPUT_STREAM)
// {















// }

// UNWRITTEN: void TDaVinciPopupMessage::Render()
// {
//   TArray dChildren;
//   int i;









// }

void TDaVinciPopupMessage::UpdateAlpha() // NONMATCHING: needs the PS2 float clamp in StdMath.h
{
	float currentAlpha = m_currentAnimationTime / m_maxAnimationTime;
	currentAlpha = currentAlpha < 0.0f ? 0.0f : (currentAlpha > 1.0f ? 1.0f : currentAlpha);
	SetRunTimeAlpha(currentAlpha);

	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
	{
		dChildren[i]->SetRunTimeAlpha(currentAlpha);
	}

	m_backgroundVeilColor.a = m_backgroundVeilAlpha * currentAlpha;
}

// UNWRITTEN: void TDaVinciPopupMessage::Tick(float elapsed)
// {
//   TArray dChildren;
//   int i;









































// }

// UNWRITTEN: void TDaVinciPopupMessage::UpdateButtons()
// {
//   TNewScreenItem* pSelectButton;










// }

// UNWRITTEN: void TDaVinciPopupMessage::UpdateSize()
// {
//   float popupHeight;








// }

// UNWRITTEN: void TDaVinciPopupMessage::OnActivated()
// {
//   TNewScreenItem* pSelectButton;













// }

void TDaVinciPopupMessage::Deactivate()
{
	if (m_ePopupAnimationState == POPUP_CLOSING)
		return;



	m_currentAnimationTime = m_maxAnimationTime;
	m_ePopupAnimationState = POPUP_CLOSING;
}

// UNWRITTEN: int TDaVinciPopupMessage::GetPopupHeight()
// {
//   TNewScreenItem* pSelectButton;





// }



// UNWRITTEN: TDaVinciChoicePopupMessage::TDaVinciChoicePopupMessage(TNewGui* pGui, TNewScreenItem* pParent)
// {



// }









// UNWRITTEN: void TDaVinciChoicePopupMessage::UpdateButtons()
// {
//   TNewScreenItem* pDPadIcon;
//   TNewScreenItem* pScrollText;








// }

int TDaVinciChoicePopupMessage::GetPopupHeight() // NONMATCHING: base popup height needs TLineWrappedText in StdGlobalLineWrappedText.h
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

// UNWRITTEN: unsigned char TDaVinciChoicePopupMessage::ProcessInput(COMMAND command, INPUT_STREAM)
// {




















// }

// UNWRITTEN: void TDaVinciChoicePopupMessage::ProcessClick(TVector2& pos)
// {
//   int button;
//   TVector2 location;


























// }



TDaVinciControllerPopupMessage::TDaVinciControllerPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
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


	if (m_ePopupAnimationState != POPUP_ACTIVE)
		return;


	if (m_readyToSaveCountdown >= 0.0f)
		m_readyToSaveCountdown -= elapsed;

	if (!memoryUnit && m_popupReturnCode == POPUP_PENDING && m_ePopupAnimationState == POPUP_ACTIVE) // QUIRK: the earlier null check already set POPUP_FAILURE
	{
		m_popupReturnCode = POPUP_FAILURE;
		Deactivate();
	}

	m_totalMemoryCardElapsed += elapsed;

	if (m_totalMemoryCardElapsed > 3.0f && m_ePopupAnimationState == POPUP_ACTIVE)

		Deactivate();

}





bool TDaVinciMemoryCardPopup::ProcessInput(COMMAND, INPUT_STREAM) { return true; }

void TDaVinciMemoryCardPopup::Deactivate()
{
	TDaVinciPopupMessage::Deactivate();
}



TDaVinciFormattingPopupMessage::TDaVinciFormattingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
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




TDaVinciLoadingPopupMessage::TDaVinciLoadingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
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



TDaVinciSavingPopupMessage::TDaVinciSavingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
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



TDaVinciDeletingPopupMessage::TDaVinciDeletingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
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



TDaVinciLoadingPreviewsPopupMessage::TDaVinciLoadingPreviewsPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs the original TRGBA component store order in StdColor.h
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
