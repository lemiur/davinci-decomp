#include "ShellGameScreen.h"
#include "TXMLPropertyFormatter.h"



























































































TLineWrappedTextButtonIcon TDaVinciTip::m_buttonIcons[27];
bool TDaVinciTip::m_bIconsCached;

TDaVinciTip::TDaVinciTip(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_bTriggered(false), m_bFreezeGame(false),
	  m_displayCountdown(0.0f), m_pText(0)
{

}

void TDaVinciTip::Init() // NONMATCHING: retail fills the CacheIcons call's delay slot with a0 = this (CacheIcons is static); ours leaves a nop
{
	int i;

	for (i = 0; i < 27; i++)
	{
		m_buttonIcons[i].m_parentTip = this;
	}

	CacheIcons();

	m_pBackgroundWindowBlue = rtti_cast<TDaVinciResizableWindow>(FindChild("TipWindowBackground"));
	m_pWindowBlue = rtti_cast<TDaVinciResizableWindow>(FindChild("TipWindow"));

	m_pBackgroundWindowYellow = rtti_cast<TDaVinciResizableWindow>(FindChild("TipWindowBackgroundYellow"));
	m_pWindowYellow = rtti_cast<TDaVinciResizableWindow>(FindChild("TipWindowYellow"));

	SetChildrenVisible(false);
}

// UNWRITTEN: void TDaVinciTip::Render()
// {
//   TVector2 location;
























// }
















// UNWRITTEN: void TDaVinciTip::Tick(float elapsed)
// {
//   IObject* player;
//   float percentage;
//   float percentage;










































// }

// UNWRITTEN: void TDaVinciTip::UntriggerTip()
// {
//   TWaitingTip waitingTip;
















// }



// UNWRITTEN: void TDaVinciTip::TriggerTip(TIDString textTag, float timeToDisplay, bool bFreezeGameWhileDisplaying, COMMAND cancelCommand, bool bYellowVersion)
// {
//   TWaitingTip waitingTip;
//   TText localizedText;
//   char commandText[128];
//   int commandIndex;
//   int destIndex;
//   unsigned char inprogressTextBuf[2048];
//   eParsingState state;
//   unsigned char* pCharacter;
//   unsigned char srcChar;
//   int textLength;


































































































































// }

// UNWRITTEN: void TDaVinciTip::AdjustTipDimensions()
// {
//   float tipHeight;


























// }




























void TDaVinciTip::OnLineBreak(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int&, unsigned char, int, bool, void*) { }






// UNWRITTEN: /* static */ unsigned char TDaVinciTip::OnCustomGlyph(const unsigned char* pStrText, unsigned short& textIndex, TRGBA& color, const TRectangle&, int& cursorX, int& cursorY, bool bMeasureOnly, void*)
// {
//   int glyphIndex;
//   TLineWrappedTextButtonIcon& thisGlyph;
//   TImage* image;
//   float height;
//   float width;
//   TVector2 upperLeft;
//   TVector2 lowerRight;
//   TRGBA textureColor;
//   TVector2 parentPos;



























































// }





// UNWRITTEN: void TDaVinciTip::AppendAppropriateIcon(const char* commandText, int& destNdx, unsigned char* inprogressTextBuf, int textBufLen)
// {
//   INPUT_STREAM playerInputStream;
//   COMMAND command;
//   TCommandStateContainer& CommandMap;
//   int button;
//   int j;
//   unsigned char CommandBindIndex;




































































// }





































































































// UNWRITTEN: /* static */ void TDaVinciTip::CacheIcons()
// {


















































































































































// }








TDaVinciSubtitleItem::TDaVinciSubtitleItem(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TCinematicSubtitleInstance constructor in StdGlobalCinematicSubtitleInstance.h
	: TNewScreenItem(pGui, pParent), m_subtitleFontID(5), m_displayCountdown(0.0f),
	  m_displayElapsed(0.0f), m_bTriggered(false)
{

}




void TDaVinciSubtitleItem::Init() { SetChildrenAlpha(0.0f); }


// UNWRITTEN: void TDaVinciSubtitleItem::Tick(float elapsed)
// {



































// }

void TDaVinciSubtitleItem::Render()
{
	if (!m_bTriggered)
		return;

	m_dropShadow.Draw();
	m_subtitle.Draw();
}





















// UNWRITTEN: void TDaVinciSubtitleItem::TriggerSubtitle(localization::TText speaker, localization::TText text, float timeToDisplay)
// {
//   TPlayerSession* playerSession;
//   TWaitingSubtitle subtitle;
//   int speakerTextWidth;
//   int totalWidth;
//   TVector2 location;
































































// }



TDaVinciObjectiveItem::TDaVinciObjectiveItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_maxFadeTime(0.5f), m_maxDisplayTime(5.0f), m_bTriggered(false)
{


}

void TDaVinciObjectiveItem::Init()
{


	SetVisible(false);
	SetChildrenVisible(false);
}

// UNWRITTEN: void TDaVinciObjectiveItem::Tick(float elapsed)
// {
//   float alpha;










































// }

// UNWRITTEN: void TDaVinciObjectiveItem::Render()
// {
//   TVector2 location;

























// }

// UNWRITTEN: void TDaVinciObjectiveItem::TriggerObjective(TIDString objectiveText, float timeToDisplay, bool bFreezeGameWhileRendering)
// {
//   TWaitingObjective objective;
//   float lineWidth;
//   TNewScreenItem* pObjectiveIcon;






































// }





















TDaVinciPickupWindow::TDaVinciPickupWindow(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_animationTime(0.0f), m_maxFadeTime(0.5f),
	  m_maxDisplayTime(3.0f), m_cutsceneCountdown(0.0f), m_bWaitingForCutsceneToFinish(false),
	  m_eAnimationState(0)
{
}

void TDaVinciPickupWindow::Init()
{


	m_pItemTitle = rtti_cast<TDaVinciTitleItem>(FindChild(TIDStringLiteral("ItemTitle")));
	m_pPickupTextureItem = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("PickupTexture")));
	SetChildrenVisible(false);

	if (m_pItemTitle)
		m_pItemTitle->m_bTriggerOnScreenFocus = false;
}

// UNWRITTEN: void TDaVinciPickupWindow::Start()
// {
//   TIDString tag;
//   signed char @31664;






















// }

// UNWRITTEN: void TDaVinciPickupWindow::End()
// {






















// }

// UNWRITTEN: void TDaVinciPickupWindow::Tick(float elapsed)
// {
//   float currentAlpha;

























































// }













void TDaVinciPickupWindow::TriggerWindow(IPickupDaVinci* pPickup)
{
	m_dPickupQueue.Add(pPickup);

	if (m_dPickupQueue.Length() == 1)
		Start();
}






void TDaVinciPickupWindow::XML_Serialize(TXMLPropertyFormatter& f)
{
	TNewScreenItem::XML_Serialize(f);

	f.XML_Attr("DisplayTime", m_maxDisplayTime);
	f.XML_Attr("FadeTime", m_maxFadeTime);
}




TDaVinciInfoIcon::TDaVinciInfoIcon(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_maxFadeTime(0.5f), m_maxDisplayTime(3.0f),
	  m_maxHorizontalOffset(100.0f), m_bTriggered(false), m_bRightSide(true)
{

}

void TDaVinciInfoIcon::Init()
{
	TTextureScreenItem::Init();
	m_pIconFlash = FindChild(TIDStringLiteral("IconFlash"));

	SetVisible(false);
	SetChildrenVisible(false);
}

// UNWRITTEN: void TDaVinciInfoIcon::Tick(float elapsed)
// {
//   float percentage;
//   float percentage;





























































// }

// UNWRITTEN: void TDaVinciInfoIcon::Trigger()
// {

















// }

void TDaVinciInfoIcon::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: the inlined bool attribute keeps each StrICmp test as a materialized bool (XML_DeserializationDelegate(bool&) shape open)
{
	TTextureScreenItem::XML_Serialize(f);

	f.XML_Attr("RightSide", m_bRightSide);
}



TDaVinciHealthBar::TDaVinciHealthBar(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_untriggerCountdown(0.0f), m_bTriggered(false)
{


}

void TDaVinciHealthBar::Init()
{


	m_pBarItem = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("ColorBar")));
	m_pGlowItem = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("GlowBar")));

	SetRunTimeAlpha(0.0f);
}

void TDaVinciHealthBar::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);
	SetChildrenVisible(visible);
}

void TDaVinciHealthBar::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);
	SetChildrenAlpha(alpha);
}

// UNWRITTEN: void TDaVinciHealthBar::Tick(float elapsed)
// {
//   float alpha;
//   float currentHealth;
//   float maxHealth;
//   float percentage;


















































































// }

// UNWRITTEN: void TDaVinciHealthBar::TriggerHealthBar(float untriggerCountdown)
// {
//   float currentHealth;
//   float maxHealth;




























// }




void TDaVinciHealthBar::UntriggerHealthBar() { m_bTriggered = false; }



TDaVinciPuzzleSolvedAnimation::TDaVinciPuzzleSolvedAnimation(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_blackColor(1.0f, 0.0f, 0.0f, 0.0f), m_waitingTime(8.0f),
	  m_blackFadeTime(1.0f), m_textFadeInTimeStart(2.0f), m_textFadeInTimeEnd(3.0f),
	  m_textFadeOutTimeStart(4.0f), m_textFadeOutTimeEnd(5.0f), m_bTriggered(false)
{
}

void TDaVinciPuzzleSolvedAnimation::Init()
{


	m_pSolvedText = rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("PuzzleSolvedText")));

	if (m_pSolvedText)
		m_pSolvedText->SetRunTimeAlpha(0.0f);
}

// UNWRITTEN: void TDaVinciPuzzleSolvedAnimation::Tick(float elapsed)
// {













































































// }

// UNWRITTEN: void TDaVinciPuzzleSolvedAnimation::Render()
// {
//   TGRenderParams params;
















// }

// UNWRITTEN: void TDaVinciPuzzleSolvedAnimation::TriggerAnimation(TIDString textTag, IObject* pTriggerWhenFinished, bool bPlayerDied)
// {












































// }























void TDaVinciPuzzleSolvedAnimation::XML_Serialize(TXMLPropertyFormatter& f)
{
	TNewScreenItem::XML_Serialize(f);

	f.XML_Attr("WaitingTime", m_waitingTime);
	f.XML_Attr("FadeToBlackTime", m_blackFadeTime);

	f.XML_Attr("TextFadeInStartTime", m_textFadeInTimeStart);
	f.XML_Attr("TextFadeInEndTime", m_textFadeInTimeEnd);
	f.XML_Attr("TextFadeOutStartTime", m_textFadeOutTimeStart);
	f.XML_Attr("TextFadeOutEndTime", m_textFadeOutTimeEnd);
}
