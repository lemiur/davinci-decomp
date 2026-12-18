#ifndef SHELLPAUSESCREEN_H
#define SHELLPAUSESCREEN_H

#include "ShellInventoryScreen.h"
#include "FontInterface_TGOFont.h"
#include "ITriggerObjective.h"



class TDaVinciPauseScreen : public TDaVinciDirectoryScreen
{
public:
	GUI_XML_NAME("PauseScreen")
	PROPERTY_RTTI(TDaVinciPauseScreen, TDaVinciDirectoryScreen)
	virtual void Init();
	TDaVinciPauseScreen(TNewGui* pGui, TNewScreenItem* pParent);
};

class TDaVinciLDScreen : public TDaVinciDirectoryScreen
{
public:
	GUI_XML_NAME("LDScreen")
	PROPERTY_RTTI(TDaVinciLDScreen, TDaVinciDirectoryScreen)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnScreenRemoveFocus();
	TDaVinciLDScreen(TNewGui* pGui, TNewScreenItem* pParent);
	IObject* m_pTriggerWhenFinished;
	IObject* m_pTriggerWhenPageNext;
};


enum PauseMenuType { PauseMenuType_Default, PauseMenuType_Resume, PauseMenuType_Quit, PauseMenuType_Restart, PauseMenuType_SaveGame, PauseMenuType_Continue };














class TDaVinciPauseMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("PauseMenuItem")
	PROPERTY_RTTI(TDaVinciPauseMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	virtual void OnFinishedLoadingPreviews();
	TDaVinciPauseMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	PauseMenuType m_eMenuType;
};


class TDaVinciPauseObjectivesList : public TNewScreenItem
{
public:
	GUI_XML_NAME("ObjectivesList")
	PROPERTY_RTTI(TDaVinciPauseObjectivesList, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	TDaVinciPauseObjectivesList(TNewGui* pGui, TNewScreenItem* pParent);
	void RenderHeading(int yCordinate, bool bCompleted);
	TArray<TObjective> m_dObjectives;
	TArray<TLineWrappedText> m_dLineWrappedObjectives;
	TRGBA m_activeColor;
	TRGBA m_completeColor;
	CFontInterface_TGOFont m_TGOFontInterface;
	void* m_shieldOnTexture;
	void* m_shieldOffTexture;
	void* m_lineTexture;
	int m_currentObjectiveIndex;
	int m_activeObjectives;
};









class TNotePageThroughItem : public TLineWrappedTextScreenItem
{
public:
	GUI_XML_NAME("PageThroughItem")
	PROPERTY_RTTI(TNotePageThroughItem, TLineWrappedTextScreenItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TNotePageThroughItem(TNewGui* pGui, TNewScreenItem* pParent);
	TButtonPrompt* m_pNextButton;
	TButtonPrompt* m_pPreviousButton;
	TIDString m_nextPage;
	TIDString m_previousPage;
	bool m_oldMouseVis;
};

#endif // SHELLPAUSESCREEN_H
