#ifndef TDAVINCIPISCONTROLDISPLAY_H
#define TDAVINCIPISCONTROLDISPLAY_H

#include "ShellCommonScreenItems.h"

enum PI_ControlDirection { };
class TPisHUD : public TGuiScreen
{
public:
	GUI_XML_NAME("PisHUD")
	PROPERTY_RTTI(TPisHUD, TGuiScreen)
	virtual void Init();
	virtual void Tick(float elapsed);
	bool m_isDirectorInteractive;
	bool m_resetMashOffest;
	unsigned char m_pisControlTypes[4];
	float m_elapsed;
	float m_fadeTime;
	bool m_fadingIn;
	bool m_showCancel;
	TNewScreenItem* m_pisControls;
	TButtonIcon* m_mashButton;
	TTextureScreenItem* m_mashArrow;
	TColoredTexture* m_mashGlow;
	TColoredTexture* m_mashSpark;
	TFadingScreenItem* m_mashFade;
	TTextureScreenItem* m_leftThumbArrow;
	TTextureScreenItem* m_rightThumbArrow;
	TTextureScreenItem* m_leftThumbSpark;
	TTextureScreenItem* m_rightThumbSpark;
	TFadingScreenItem* m_thumbsticks;
	bool m_isActive;
	void Hide();
	void SetColor(float r, float g, float b);
	void ShowCancelButton(bool show, float manualAlpha);
	void ShowDoubleThumbRotation(bool show, float deg, float fadeInTime, float fadeOutTime);
	void ShowThumbRotation(bool show, float deg, float fadeInTime, float fadeOutTime);
	void ShowThumbsticks(bool show, PI_ControlDirection leftArrowDirection, PI_ControlDirection rightArrowDirection, float fadeTime, float fadeInTime, float fadeOutTime);
	void ShowButtonMash(bool show, float fadeInTime, float fadeOutTime);
	void Show();
	TPisHUD(TNewGui* gui, TNewScreenItem* parent);
};

#endif // TDAVINCIPISCONTROLDISPLAY_H
