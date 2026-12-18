#ifndef SHELLSTARTSCREEN_H
#define SHELLSTARTSCREEN_H

#include "INewGuiManager.h"


class TDaVinciStartScreen : public TGuiScreen
{
public:
	GUI_XML_NAME("StartScreen")
	PROPERTY_RTTI(TDaVinciStartScreen, TGuiScreen)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	TDaVinciStartScreen(TNewGui* pGui, TNewScreenItem* pParent);
	static bool AttractModeInputCallback();
	static bool m_sbIgnoreInput;
	TArray<TTextureScreenItem*> m_dBackgroundImages;
	TArray<TTextureScreenItem*> m_dForegroundImages;
	float m_attractModeCountdown;
};











class TDaVinciScrollingTexture : public TTiledTexture
{
public:
	GUI_XML_NAME("ScrollingTexture")
	PROPERTY_RTTI(TDaVinciScrollingTexture, TTiledTexture)
	virtual void Tick(float elapsed);
	virtual void OnScreenSetFocus();
	virtual unsigned int GetRenderFlags() const;
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	static float m_sGlobalOffset;
	TDaVinciScrollingTexture(TNewGui* pGui, TNewScreenItem* pParent);
	float m_scrollSpeed;
	bool m_bUsesGlobalOffset;
	bool m_additiveBlend;
};





class TDaVinciFlashingTexture : public TTextureScreenItem
{
public:
	GUI_XML_NAME("FlashingTexture")
	PROPERTY_RTTI(TDaVinciFlashingTexture, TTextureScreenItem)
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciFlashingTexture(TNewGui* pGui, TNewScreenItem* pParent);
	void Restart() { SetVisible(true); SetRunTimeAlpha(0.0f); m_flashElapsed = 0.0f; } // name not recorded
	float m_flashElapsed;
	float m_flashSpeed;
};




class TDaVinciRotatingTexture : public TTextureScreenItem
{
public:
	GUI_XML_NAME("RotatingTexture")
	PROPERTY_RTTI(TDaVinciRotatingTexture, TTextureScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciRotatingTexture(TNewGui* pGui, TNewScreenItem* pParent);
	TDaVinciFlashingTexture* m_pSymbolItem;
	float m_rotationSpeed;
};




class TDaVinciPlanet : public TTextureScreenItem
{
public:
	GUI_XML_NAME("Planet")
	PROPERTY_RTTI(TDaVinciPlanet, TTextureScreenItem)
	virtual void Tick(float elapsed);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciPlanet(TNewGui* pGui, TNewScreenItem* pParent);
	float m_orbitRadius;
	float m_orbitSpeed;
	float m_orbitElapsed;
};



class TDaVinciPressStartText : public TTextScreenItem
{
public:
	GUI_XML_NAME("PressStartText")
	PROPERTY_RTTI(TDaVinciPressStartText, TTextScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void OnScreenSetFocus();
	virtual const TRGBA& GetColor() const;
	TDaVinciPressStartText(TNewGui* pGui, TNewScreenItem* pParent);
	TRGBA m_interpolatedColor;
	TTextureScreenItem* m_pGlow;
	float m_pulseElapsed;
};





class TDaVinciLocalizedTexture : public TTextureScreenItem
{
public:
	GUI_XML_NAME("LocalizedTexture")
	PROPERTY_RTTI(TDaVinciLocalizedTexture, TTextureScreenItem)
	virtual void Init();
	TDaVinciLocalizedTexture(TNewGui* pGui, TNewScreenItem* pParent);
};

#endif // SHELLSTARTSCREEN_H
