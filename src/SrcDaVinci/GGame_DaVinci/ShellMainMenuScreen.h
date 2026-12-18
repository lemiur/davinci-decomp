#ifndef SHELLMAINMENUSCREEN_H
#define SHELLMAINMENUSCREEN_H

#include "ShellCommonScreenItems.h"
#include "TDaVinciLoadSaveInterface.h"

class TDaVinciMainMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("MainMenuItem")
	PROPERTY_RTTI(TDaVinciMainMenuItem, TDaVinciMenuItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage);
	TDaVinciMainMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	bool m_bExitVersion;
	bool m_bResumeVersion;
};


class TDaVinciScrollingSelectItem : public TDaVinciMenuItem
{
public:
	PROPERTY_RTTI(TDaVinciScrollingSelectItem, TDaVinciMenuItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void TurnOnElements();
	TDaVinciScrollingSelectItem(TNewGui* pGui, TNewScreenItem* pParent)
		: TDaVinciMenuItem(pGui, pParent) {}
	TNewScreenItem* m_pContainer;
	TNewScreenItem* m_pMissionSelectSubWindow;
	TTextureScreenItem* m_pThumbnail;
	float m_movementElapsed;
	float m_startOffset;
	float m_targetOffset;
};





class TDaVinciMissionSelectItem : public TDaVinciScrollingSelectItem
{
public:
	GUI_XML_NAME("MissionSelectItem")
	PROPERTY_RTTI(TDaVinciMissionSelectItem, TDaVinciScrollingSelectItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	virtual void OnReturnedFromPopup(TGuiPopupMessage* pPopup);
	virtual void SetRunTimeAlpha(float alpha);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SetColorID(short colorID);
	virtual void TurnOnElements();
	bool IsUnlocked() const // name not recorded
	{
		if (TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_bLevelsCheatEnabled == true) return true;
		if (TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_bEverythingUnlockedCheatEnabled == true) return true;
		return TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->IsLevelUnlocked(m_mapIndex);
	}
	TDaVinciMissionSelectItem(TNewGui* pGui, TNewScreenItem* pParent);
	TString m_mapLaunchName;
	int m_mapIndex;
	TAsciiTextScreenItem* m_pRomanNumeral;
	TNewScreenItem* m_pLeftNumeralBar;
	TNewScreenItem* m_pRightNumeralBar;
	TNewScreenItem* m_pLeftMissionBar;
	TNewScreenItem* m_pRightMissionBar;
};

class TDaVinciConceptArtSelectItem : public TDaVinciScrollingSelectItem
{
public:
	GUI_XML_NAME("ConceptArtSelectItem")
	PROPERTY_RTTI(TDaVinciConceptArtSelectItem, TDaVinciScrollingSelectItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void TurnOnElements();
	TDaVinciConceptArtSelectItem(TNewGui* pGui, TNewScreenItem* pParent);
	TNewScreenItem* m_pLeftMissionBar;
	TNewScreenItem* m_pRightMissionBar;
	TIDString m_galleryName;
	static TIDString m_sActiveGallery;
};






class TDaVinciConceptArtGallery : public TTextureScreenItem
{
public:
	GUI_XML_NAME("ConceptArtGallery")
	PROPERTY_RTTI(TDaVinciConceptArtGallery, TTextureScreenItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnScreenSetFocus();
	virtual void SetVisible(bool visible);
	TDaVinciConceptArtGallery(TNewGui* pGui, TNewScreenItem* pParent);
	static int GetPicturesUnlocked(TIDString gallery);
	TTextureScreenItem* m_pRightSide;
};
class TDaVinciCreditsPage;

class TDaVinciCreditsLine
{
public:
	virtual void Render(float alpha, int x, int y) {}
};

class TDaVinciCreditsTitleLine : public TDaVinciCreditsLine
{
public:
	TDaVinciCreditsTitleLine(TString text);
	virtual void Render(float alpha, int x, int y);
	TString m_text;
};

class TDaVinciCreditsTextLine : public TDaVinciCreditsLine
{
public:
	TDaVinciCreditsTextLine(TString leftText, TString rightText);
	virtual void Render(float alpha, int x, int y);
	TString m_leftText;
	TString m_rightText;
};


































class TDaVinciCreditsItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("CreditsItem")
	PROPERTY_RTTI(TDaVinciCreditsItem, TNewScreenItem)
	virtual ~TDaVinciCreditsItem();
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	TDaVinciCreditsItem(TNewGui* pGui, TNewScreenItem* pParent);
	TArray<TDaVinciCreditsPage*> m_dPages;
	int m_currentPage;
	float m_animationElapsed;
	float m_maxAnimationElapsed;
	float m_fadeTime;
};

#endif // SHELLMAINMENUSCREEN_H
