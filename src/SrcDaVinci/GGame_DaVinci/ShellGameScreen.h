#ifndef SHELLGAMESCREEN_H
#define SHELLGAMESCREEN_H

#include "ShellCommonScreenItems.h"
#include "FontInterface_TGOFont.h"
class IPickupDaVinci;
#include "StdGlobalCinematicSubtitleInstance.h"
class TLineWrappedTextButtonIcon
{
public:
	TTextScreenItem* m_pcKeyText;
	TNewScreenItem* m_parentTip;
	bool m_renderTexture;
	int m_width;
	int m_height;
	char* m_identifier;
	void* m_texture;

	TLineWrappedTextButtonIcon() : m_pcKeyText(0), m_renderTexture(true) {}
};


// These queue elements are recorded only in ShellGameScreen.cpp.
struct TWaitingTip
{
	TIDString m_textTag;
	float m_timeToDisplay;
	bool m_bFreezeGameWhileDisplaying;
	bool m_bYellowVersion;
	COMMAND m_cancelCommand;
};

struct TWaitingSubtitle
{
	localization::TText m_textTag;
	localization::TText m_speakerTag;
	float m_timeToDisplay;
};

struct TWaitingObjective
{
	TIDString m_objectiveText;
	float m_timeToDisplay;
	bool m_bFreezeGameWhileRendering;
};


















class TDaVinciTip : public TNewScreenItem
{
public:
	GUI_XML_NAME("Tip")
	PROPERTY_RTTI(TDaVinciTip, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	TDaVinciTip(TNewGui* pGui, TNewScreenItem* pParent);
	void UntriggerTip();
	void TriggerTip(TIDString textTag, float timeToDisplay, bool bFreezeGameWhileDisplaying, COMMAND cancelCommand, bool bYellowVersion);
	void AdjustTipDimensions();
	static void OnLineBreak(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int&, unsigned char, int, bool, void*);
	static bool OnCustomGlyph(const unsigned char* pStrText, unsigned short& textIndex, TRGBA& color, const TRectangle&, int& cursorX, int& cursorY, bool bMeasureOnly, void*);
	void AppendAppropriateIcon(const char* commandText, int& destNdx, unsigned char* inprogressTextBuf, int textBufLen);
	static void CacheIcons();
	static TLineWrappedTextButtonIcon m_buttonIcons[27];
	static bool m_bIconsCached;
	TLineWrappedText m_lineWrapper;
	CFontInterface_TGOFont m_TGOFontInterface;
	TDaVinciResizableWindow* m_pWindowBlue;
	TDaVinciResizableWindow* m_pBackgroundWindowBlue;
	TDaVinciResizableWindow* m_pWindowYellow;
	TDaVinciResizableWindow* m_pBackgroundWindowYellow;
	COMMAND m_cancelCommand;
	bool m_bTriggered;
	bool m_bFreezeGame;
	bool m_bYellowVersion;
	float m_displayCountdown;
	float m_displayElapsed;
	int m_textBoxWidth;
	int m_textBoxTotalLines;
	unsigned char* m_pText;
	TArray<TWaitingTip> m_dWaitingTips;
};






















































class TDaVinciSubtitleItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("SubtitleItem")
	PROPERTY_RTTI(TDaVinciSubtitleItem, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	TDaVinciSubtitleItem(TNewGui* pGui, TNewScreenItem* pParent);
	void TriggerSubtitle(localization::TText speaker, localization::TText text, float timeToDisplay);
	TArray<TWaitingSubtitle> m_dWaitingSubtitles;
	TCinematicSubtitleInstance m_subtitle;
	TCinematicSubtitleInstance m_dropShadow;
	CFontInterface_TGOFont m_TGOFontInterface;
	int m_subtitleFontID;
	float m_displayCountdown;
	float m_displayElapsed;
	bool m_bTriggered;
};



































class TDaVinciObjectiveItem : public TNewScreenItem
{
public:
	GUI_XML_NAME("ObjectiveItem")
	PROPERTY_RTTI(TDaVinciObjectiveItem, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	TDaVinciObjectiveItem(TNewGui* pGui, TNewScreenItem* pParent);
	void TriggerObjective(TIDString objectiveText, float timeToDisplay, bool bFreezeGameWhileRendering);
	TArray<TWaitingObjective> m_dWaitingObjectives;
	TLineWrappedText m_lineWrapper;
	CFontInterface_TGOFont m_TGOFontInterface;
	localization::TTextModified m_modifiedText;
	int m_eAnimationState; // ObjectiveItemAnimation
	float m_maxFadeTime;
	float m_maxDisplayTime;
	float m_animationTime;
	int m_textBoxWidth;
	bool m_bTriggered;
	bool m_bFreezeGameWhileRendering;
};




















class TDaVinciPickupWindow : public TNewScreenItem
{
public:
	GUI_XML_NAME("PickupWindow")
	PROPERTY_RTTI(TDaVinciPickupWindow, TNewScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciPickupWindow(TNewGui* pGui, TNewScreenItem* pParent);
	void Start();
	void End();
	void TriggerWindow(IPickupDaVinci* pPickup);
	TArray<IPickupDaVinci*> m_dPickupQueue;
	TDaVinciTitleItem* m_pItemTitle;
	IPickupDaVinci* m_pCurrentPickup;
	TNewTexture* m_pCurrentPickupTexture;
	TTextureScreenItem* m_pPickupTextureItem;
	float m_animationTime;
	float m_maxFadeTime;
	float m_maxDisplayTime;
	float m_cutsceneCountdown;
	bool m_bWaitingForCutsceneToFinish;
	int m_eAnimationState; // PickupWindowAnimation
};






















class TDaVinciInfoIcon : public TTextureScreenItem
{
public:
	GUI_XML_NAME("InfoIcon")
	PROPERTY_RTTI(TDaVinciInfoIcon, TTextureScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciInfoIcon(TNewGui* pGui, TNewScreenItem* pParent);
	void Trigger();
	TNewScreenItem* m_pIconFlash;
	int m_eAnimationState; // DatabaseIcon_Animation
	float m_animationElapsed;
	float m_maxFadeTime;
	float m_maxDisplayTime;
	float m_maxHorizontalOffset;
	bool m_bTriggered;
	bool m_bRightSide;
};






class TDaVinciHealthBar : public TNewScreenItem
{
public:
	GUI_XML_NAME("HealthBar")
	PROPERTY_RTTI(TDaVinciHealthBar, TNewScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetVisible(bool visible);
	TDaVinciHealthBar(TNewGui* pGui, TNewScreenItem* pParent);
	void TriggerHealthBar(float untriggerCountdown);
	void UntriggerHealthBar();
	TTextureScreenItem* m_pBarItem;
	TTextureScreenItem* m_pGlowItem;
	float m_glowAlpha;
	float m_lastKnownPercentage;
	float m_untriggerCountdown;
	bool m_bTriggered;
	bool m_bGlowTriggered;
};











class TDaVinciPuzzleSolvedAnimation : public TNewScreenItem
{
public:
	GUI_XML_NAME("PuzzleSolvedAnimation")
	PROPERTY_RTTI(TDaVinciPuzzleSolvedAnimation, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciPuzzleSolvedAnimation(TNewGui* pGui, TNewScreenItem* pParent);
	void TriggerAnimation(TIDString textTag, IObject* pTriggerWhenFinished, bool bPlayerDied);
	TRGBA m_blackColor;
	TTextScreenItem* m_pSolvedText;
	IObject* m_pTriggerWhenFinished;
	int m_eAnimationState; // PuzzleSolvedAnimationState
	float m_animationElapsed;
	float m_totalAnimationElapsed;
	float m_waitingTime;
	float m_blackFadeTime;
	float m_textFadeInTimeStart;
	float m_textFadeInTimeEnd;
	float m_textFadeOutTimeStart;
	float m_textFadeOutTimeEnd;
	bool m_bTriggered;
	bool m_bPlayerDied;
};

#endif // SHELLGAMESCREEN_H
