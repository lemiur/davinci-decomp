#ifndef SHELLMEMORYSCREEN_H
#define SHELLMEMORYSCREEN_H
#include "ShellPopupMessages.h"
#include "ShellCommonScreenItems.h"
class TPlayerSessionHeader;
class TDaVinciMemoryScreenHeader;
enum MemoryScreenType { MemoryScreen_NewGame, MemoryScreen_LoadGame, MemoryScreen_QuitGame };
#include "TXMLPropertyFormatter.h"








class TDaVinciMemoryScreen : public TGuiScreen
{
public:
	GUI_XML_NAME("MemoryScreen")
	PROPERTY_RTTI(TDaVinciMemoryScreen, TGuiScreen)
	virtual void Init();
	virtual void TransitionTick(float elapsed);
	virtual void StartTransitionIn();
	virtual void OnTransitionInCompleted();
	TDaVinciMemoryScreen(TNewGui* pGui, TNewScreenItem* pParent);
	TArray<TNewScreenItem*> m_dItemsToFade;
	bool m_bNeedsToFadeIn;
	void AddScreenItemToFade(TIDString screenItem)
	{
		TNewScreenItem* pScreenItem = GetParentGui()->FindItem(screenItem);

		if (pScreenItem)
			m_dItemsToFade.Add(pScreenItem);
	}
};
class TDaVinciMemoryScreenMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("MemoryMenuItem")
	PROPERTY_RTTI(TDaVinciMemoryScreenMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void OnFinishedLoadingPreviews();
	virtual void OnContinueWithoutSaving();
	virtual void SetVisible(bool visible);
	TDaVinciMemoryScreenMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	MemoryScreenType m_eMemoryScreenType;
};


class TDaVinciMemoryFlowItem : public TDaVinciMenuItem
{
public:
	PROPERTY_RTTI(TDaVinciMemoryFlowItem, TDaVinciMenuItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void OnSetFocus();
	virtual void OnScreenSetFocus();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void OnMemoryCardChanged();
	virtual void OnMemoryCardRemoved();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SetColorID(short colorID);
	TDaVinciMemoryFlowItem(TNewGui* pGui, TNewScreenItem* pParent)
		: TDaVinciMenuItem(pGui, pParent), m_pNumber(0), m_slotIndex(0) {}
	bool FindSavedGameHeader(TPlayerSessionHeader& header) const;
	TAsciiTextScreenItem* m_pNumber;
	TDaVinciMemoryScreenHeader* m_pHeader;
	int m_slotIndex;
	static bool m_sbMemoryCardRemoved;
};










class TDaVinciNewGameMenuItem : public TDaVinciMemoryFlowItem
{
public:
	GUI_XML_NAME("NewGameMenuItem")
	PROPERTY_RTTI(TDaVinciNewGameMenuItem, TDaVinciMemoryFlowItem)
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void OnFinishedSaving();
	virtual void OnFinishedDeleting();
	virtual void OnFinishedFormatting();
	virtual void OnFinishedLoadingPreviews();
	virtual void OnContinueWithoutSaving();
	TDaVinciNewGameMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	bool m_bConfirmSave;
	bool m_bContinueWithoutSaving;
	static bool m_sbMissionEndSave;
};



class TDaVinciLoadGameMenuItem : public TDaVinciMemoryFlowItem
{
public:
	GUI_XML_NAME("LoadGameMenuItem")
	PROPERTY_RTTI(TDaVinciLoadGameMenuItem, TDaVinciMemoryFlowItem)
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnFinishedLoading();
	TDaVinciLoadGameMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
};

class TDaVinciMemoryScreenHeader : public TNewScreenItem
{
public:
	GUI_XML_NAME("MemoryScreenHeader")
	PROPERTY_RTTI(TDaVinciMemoryScreenHeader, TNewScreenItem)
	virtual void Init();
	virtual void OnScreenSetFocus();
	TDaVinciMemoryScreenHeader(TNewGui* pGui, TNewScreenItem* pParent);
	void UpdateDateTime(TPlayerSessionHeader& header);
	TAsciiTextScreenItem* m_pDate;
	TAsciiTextScreenItem* m_pTime;
	TTextureScreenItem* m_pThumbnail;
};

#endif // SHELLMEMORYSCREEN_H
