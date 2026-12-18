#ifndef SHELLCOMMONSCREENITEMS_H
#define SHELLCOMMONSCREENITEMS_H

#include "INewGuiManager.h"
class ITeabingCryptexPuzzleTrigger;
class TInstRenderData;
#include "ITrigger.h"





class TAdditiveBlendingTextureScreenItem : public TTextureScreenItem
{
public:
	GUI_XML_NAME("AdditiveBlendingTexture")
	PROPERTY_RTTI(TAdditiveBlendingTextureScreenItem, TTextureScreenItem)
	virtual unsigned int GetRenderFlags() const;
	TAdditiveBlendingTextureScreenItem(TNewGui* pGui, TNewScreenItem* pParent);
};


class TDarkeningVeil : public TTextureScreenItem
{
public:
	GUI_XML_NAME("DarkeningVeil")
	PROPERTY_RTTI(TDarkeningVeil, TTextureScreenItem)
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const;
	TDarkeningVeil(TNewGui* pGui, TNewScreenItem* pParent);
	float m_upperLeftAlpha;
	float m_upperRightAlpha;
	float m_lowerLeftAlpha;
	float m_lowerRightAlpha;
};









class TButtonIcon : public TTextureScreenItem
{
public:
	GUI_XML_NAME("ButtonIcon")
	PROPERTY_RTTI(TButtonIcon, TTextureScreenItem)
	virtual void Init();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TButtonIcon(TNewGui* pGui, TNewScreenItem* pParent);
	void AddButton(const TString& buttonName);
	TString m_buttonName;
	float m_width;
	float m_height;
	bool m_allowAltTextures;
	bool m_bUseShellRepresentation;
	bool m_bUsePCRepresentation;
};
class TDPadInfo
{
public:
	TDPadInfo() : bUpArrowOn(false), bDownArrowOn(false), bRightArrowOn(false), bLeftArrowOn(false) {}
	bool bUpArrowOn;
	bool bDownArrowOn;
	bool bRightArrowOn;
	bool bLeftArrowOn;
};











class TDPadIcon : public TNewScreenItem
{
public:
	void SetDPadInfo(const TDPadInfo& info);

	GUI_XML_NAME("DPadIcon")
	PROPERTY_RTTI(TDPadIcon, TNewScreenItem)
	virtual void Init();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetVisible(bool visible);
	virtual void SetHierarchyVisible(bool visible);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDPadIcon(TNewGui* pGui, TNewScreenItem* pParent);
	TDPadInfo m_dpadInfo;
	TNewScreenItem* m_pUpArrow;
	TNewScreenItem* m_pDownArrow;
	TNewScreenItem* m_pRightArrow;
	TNewScreenItem* m_pLeftArrow;
};
inline void TDPadIcon::SetDPadInfo(const TDPadInfo& info) {
	m_dpadInfo = info;
	m_pUpArrow->SetVisible(info.bUpArrowOn);
	m_pDownArrow->SetVisible(info.bDownArrowOn);
	m_pLeftArrow->SetVisible(info.bLeftArrowOn);
	m_pRightArrow->SetVisible(info.bRightArrowOn);
}
class TButtonPrompt : public TNewScreenItem
{
public:
	GUI_XML_NAME("ButtonPrompt")
	PROPERTY_RTTI(TButtonPrompt, TNewScreenItem)
	virtual ~TButtonPrompt();
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetItemBounds(TVector2& min, TVector2& max);
	virtual void SetText(TIDString text);
	virtual void SetText(localization::TText text);
	virtual void SetText(const unsigned char* text);
	virtual void SetTextureText(localization::TText text);
	virtual void SetAlpha(float alpha);
	virtual void SetTextureIndex(int index);
	TButtonPrompt(TNewGui* pGui, TNewScreenItem* pParent);
	TIDString m_name;
	TString m_buttonName;
	float m_width;
	float m_height;
	float m_buttonScale;
	bool m_bUseShellRepresentation;
	bool m_bUsePCRepresentation;
	bool m_allowAltTextures;
	TString m_glowColor;
	float m_glowWidth;
	float m_glowHeight;
	float m_glowXOffset;
	float m_glowYOffset;
	bool m_glow;
	TIDString m_textTag;
	bool m_dropShadow;
	unsigned short* m_text;
	TextJustification m_eTextJustification;
	TVector2 m_textPos;
	TVector2 m_textOffset;
	bool m_scaleText;
	float m_textScale;
	short m_fontID;
	short m_colorID;
	bool m_manualAlpha;
	TTextScreenItem* m_textItem;
	TTextureScreenItem* m_glowItem;
	TButtonIcon* m_buttonItem;
	TTextScreenItem* m_textureTextItem;
};




















class TAsciiTextureCombo : public TNewScreenItem
{
public:
	GUI_XML_NAME("AsciiTextureCombo")
	PROPERTY_RTTI(TAsciiTextureCombo, TNewScreenItem)
	virtual ~TAsciiTextureCombo();
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void SetLetterAlpha(float alpha);
	TAsciiTextureCombo(TNewGui* pGui, TNewScreenItem* pParent);
	void SetText(const TString& text);
	void GetTextureRenderPosition(TVector2& renderPosition) const;
	TString m_text;
	short m_fontID;
	short m_colorID;
	TextJustification m_eTextJustification;
	TString m_textureName;
	TAsciiTextScreenItem* m_textItem;
	TTextureScreenItem* m_texture;
};
template <class T> class TScreenItemTextFader
{
public:
	TScreenItemTextFader(T* screenItem) : m_screenItem(screenItem), m_targetAlpha(0.0f) {}
	void SetText(const TIDString& tag);
	void Tick(float elapsed);
	T* m_screenItem;
	float m_targetAlpha;
	TIDString m_targetTextTag;
};








class TFadingTextItem : public TTextScreenItem
{
public:
	GUI_XML_NAME("FadingTextItem")
	PROPERTY_RTTI(TFadingTextItem, TTextScreenItem)
	virtual void Tick(float elapsed);
	TFadingTextItem(TNewGui* pGui, TNewScreenItem* pParent);
	void Hide();
	void UpdateText(TIDString text);
	TScreenItemTextFader<TFadingTextItem> m_fader;
};


class TFadingButtonPrompt : public TButtonPrompt
{
public:
	GUI_XML_NAME("FadingButtonPrompt")
	PROPERTY_RTTI(TFadingButtonPrompt, TButtonPrompt)
	virtual void Tick(float elapsed);
	TFadingButtonPrompt(TNewGui* pGui, TNewScreenItem* pParent);
	void Hide();
	void UpdateText(TIDString text);
	TScreenItemTextFader<TFadingButtonPrompt> m_fader;
};


class TDaVinciTitleItem : public TTextScreenItem
{
public:
	GUI_XML_NAME("TitleItem")
	PROPERTY_RTTI(TDaVinciTitleItem, TTextScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void OnScreenSetFocus();
	TDaVinciTitleItem(TNewGui* pGui, TNewScreenItem* pParent);
	void Trigger();
	void SetTitle(TIDString title) // name not recorded
	{
		m_originalText = title;
	}
	TTextureScreenItem* m_pLeftTitleBar;
	TTextureScreenItem* m_pRightTitleBar;
	TIDString m_originalText;
	localization::TTextModified m_modifiedText;
	float m_animationTime;
	float m_totalAnimationTime;
	float m_maxAnimationTime;
	int m_currentIndex;
	bool m_bTriggerOnScreenFocus;
};







class TDaVinciMenuItem : public TLineWrappedTextScreenItem
{
public:
	GUI_XML_NAME("MenuItem")
	PROPERTY_RTTI(TDaVinciMenuItem, TLineWrappedTextScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnNavigateUp();
	virtual void OnNavigateDown();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	float m_pulseElapsed;
	int m_offColor;
	int m_onColor;
};




class TDaVinciMenuHighlight : public TNewScreenItem
{
public:
	GUI_XML_NAME("MenuHighLight")
	PROPERTY_RTTI(TDaVinciMenuHighlight, TNewScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void OnScreenSetFocus();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetVisible(bool visible);
	TDaVinciMenuHighlight(TNewGui* pGui, TNewScreenItem* pParent);
	TNewScreenItem* m_pGlowLeft;
	TNewScreenItem* m_pGlowRight;
	float m_fadeRate;
	float m_startOffset;
	float m_targetOffset;
	float m_movementElapsed;
	bool m_bTriggered;
};






class TDaVinciQuestionMenuItem : public TDaVinciMenuItem
{
public:
	GUI_XML_NAME("QuestionMenuItem")
	PROPERTY_RTTI(TDaVinciQuestionMenuItem, TDaVinciMenuItem)
	virtual void Tick(float elapsed);
	virtual void OnSetFocus();
	virtual void Trigger(ITeabingCryptexPuzzleTrigger* pPuzzle, localization::TText text, unsigned short answerIndex);
	TDaVinciQuestionMenuItem(TNewGui* pGui, TNewScreenItem* pParent);
	ITeabingCryptexPuzzleTrigger* m_pPuzzle;
	float m_inputCountdown;
	unsigned short m_answerIndex;
};




class TDaVinciResizableWindow : public TNewScreenItem
{
public:
	GUI_XML_NAME("ResizableWindow")
	PROPERTY_RTTI(TDaVinciResizableWindow, TNewScreenItem)
	virtual void Init();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void SetVisible(bool visible);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void UpdateSize();
	TDaVinciResizableWindow(TNewGui* pGui, TNewScreenItem* pParent);
	void ResizeHeight(int newHeight);
	TTextureScreenItem* m_pTopLeftCorner;
	TTextureScreenItem* m_pTopRightCorner;
	TTextureScreenItem* m_pBottomLeftCorner;
	TTextureScreenItem* m_pBottomRightCorner;
	TTextureScreenItem* m_pTopLine;
	TTextureScreenItem* m_pBottomLine;
	TTextureScreenItem* m_pLeftLine;
	TTextureScreenItem* m_pRightLine;
	int m_resizedHeight;
	int m_resizedWidth;
};









class TDaVinciResizableBackgroundWindow : public TDaVinciResizableWindow
{
public:
	GUI_XML_NAME("ResizableBackgroundWindow")
	PROPERTY_RTTI(TDaVinciResizableBackgroundWindow, TDaVinciResizableWindow)
	virtual void Init();
	virtual void UpdateSize();
	TDaVinciResizableBackgroundWindow(TNewGui* pGui, TNewScreenItem* pParent);
	TTextureScreenItem* m_pInside;
};






class ITriggerXMLFile : public ITrigger
{
public:
	GUI_SCRIPT_RTTI(ITriggerXMLFile, ITrigger, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	ITriggerXMLFile();
	TString m_xmlFileName;
	TString m_xmlName;
	IObject* m_pTriggerWhenFinished;
	IObject* m_pTriggerWhenPageNext;
	TIDString m_onscreenTextTag;
};

class ITriggerPuzzleAnimation : public ITrigger
{
public:
	GUI_SCRIPT_RTTI(ITriggerPuzzleAnimation, ITrigger, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	ITriggerPuzzleAnimation();
	IObject* m_pTriggerWhenFinished;
	TIDString m_textTag;
};

class IPuzzleHint : public IEntity
{
public:
	GUI_SCRIPT_RTTI(IPuzzleHint, IEntity, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;

	virtual bool Init();
	virtual void Trigger();
	virtual void Tick(const TGTickParams& params);
	IPuzzleHint();
	bool IsHintValid();
	int m_currentHintIndex;
	int m_maxHints;
	int m_playingThread;
	TString m_hintIdentifier;
	TString m_lineTag;
};

#endif // SHELLCOMMONSCREENITEMS_H
