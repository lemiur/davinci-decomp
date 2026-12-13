#ifndef SHELLPOPUPMESSAGES_H
#define SHELLPOPUPMESSAGES_H

#include "ShellCommonScreenItems.h"

enum PopupAnimationState { POPUP_None, POPUP_Displaying, POPUP_Opening, POPUP_Closing };
enum { POPUP_PENDING, POPUP_SUCCESS, POPUP_FAILURE, POPUP_YES, POPUP_NO = 4 };























class TDaVinciPopupMessage : public TGuiPopupMessage
{
public:
	GUI_XML_NAME("DefaultPopup")
	PROPERTY_RTTI(TDaVinciPopupMessage, TGuiPopupMessage)
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnActivated();
	virtual void Deactivate();
	virtual void ProcessClick(TVector2&) { }
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual int GetPopupHeight();
	TDaVinciPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
	void UpdateAlpha();
	void UpdateSize();
	PopupAnimationState m_ePopupAnimationState;

	virtual void SetYesAsDefault() { }
	virtual void UpdateButtons();
	TDaVinciResizableWindow* m_pWindow;
	TDaVinciResizableBackgroundWindow* m_pWindowBackground;
	TRGBA m_backgroundVeilColor;
	float m_maxAnimationTime;
	float m_currentAnimationTime;
	float m_backgroundVeilAlpha;
	float m_autoDeactivateTime;
};










class TDaVinciChoicePopupMessage : public TDaVinciPopupMessage
{
public:
	GUI_XML_NAME("ChoicePopup")
	PROPERTY_RTTI(TDaVinciChoicePopupMessage, TDaVinciPopupMessage)
	virtual void Render();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnActivated();
	virtual void ProcessClick(TVector2& pos);
	virtual int GetPopupHeight();
	TDaVinciChoicePopupMessage(TNewGui* pGui, TNewScreenItem* pParent);

	virtual void SetYesAsDefault() { m_bSelectedYes = true; UpdateReturnCode(); }
	virtual void UpdateButtons();
	const unsigned char* m_yesText;
	const unsigned char* m_noText;
	bool m_bSelectedYes;
	void UpdateReturnCode()
	{
		if (m_bSelectedYes == true) m_popupReturnCode = POPUP_YES;
		else m_popupReturnCode = POPUP_NO;
	}
};

class TDaVinciControllerPopupMessage : public TDaVinciPopupMessage
{
public:
	GUI_XML_NAME("ControllerPopup")
	PROPERTY_RTTI(TDaVinciControllerPopupMessage, TDaVinciPopupMessage)
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND, INPUT_STREAM);
	TDaVinciControllerPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
};





class TDaVinciMemoryCardPopup : public TDaVinciPopupMessage
{
public:
	PROPERTY_RTTI(TDaVinciMemoryCardPopup, TDaVinciPopupMessage)
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND, INPUT_STREAM);
	virtual void OnActivated();
	virtual void Deactivate();
	TDaVinciMemoryCardPopup(TNewGui* pGui, TNewScreenItem* pParent)
		: TDaVinciPopupMessage(pGui, pParent), m_totalMemoryCardElapsed(0.0f) {}
	float m_totalMemoryCardElapsed;
	float m_readyToSaveCountdown;
	bool IsReadyToSave() const { return m_readyToSaveCountdown <= 0.0f; }
};





class TDaVinciFormattingPopupMessage : public TDaVinciMemoryCardPopup
{
public:
	GUI_XML_NAME("FormattingPopup")
	PROPERTY_RTTI(TDaVinciFormattingPopupMessage, TDaVinciMemoryCardPopup)
	virtual void Tick(float elapsed);
	TDaVinciFormattingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
};


class TDaVinciLoadingPopupMessage : public TDaVinciMemoryCardPopup
{
public:
	GUI_XML_NAME("LoadingPopup")
	PROPERTY_RTTI(TDaVinciLoadingPopupMessage, TDaVinciMemoryCardPopup)
	virtual void Tick(float elapsed);
	TDaVinciLoadingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
};


class TDaVinciSavingPopupMessage : public TDaVinciMemoryCardPopup
{
public:
	GUI_XML_NAME("SavingPopup")
	PROPERTY_RTTI(TDaVinciSavingPopupMessage, TDaVinciMemoryCardPopup)
	virtual void Tick(float elapsed);
	TDaVinciSavingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
};


class TDaVinciDeletingPopupMessage : public TDaVinciMemoryCardPopup
{
public:
	GUI_XML_NAME("DeletingPopup")
	PROPERTY_RTTI(TDaVinciDeletingPopupMessage, TDaVinciMemoryCardPopup)
	virtual void Tick(float elapsed);
	TDaVinciDeletingPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
};


class TDaVinciLoadingPreviewsPopupMessage : public TDaVinciMemoryCardPopup
{
public:
	GUI_XML_NAME("LoadingPreviewsPopup")
	PROPERTY_RTTI(TDaVinciLoadingPreviewsPopupMessage, TDaVinciMemoryCardPopup)
	virtual void Tick(float elapsed);
	TDaVinciLoadingPreviewsPopupMessage(TNewGui* pGui, TNewScreenItem* pParent);
};

#endif // SHELLPOPUPMESSAGES_H
