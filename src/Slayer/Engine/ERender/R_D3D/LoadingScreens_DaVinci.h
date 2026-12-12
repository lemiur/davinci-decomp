#ifndef LOADINGSCREENS_DAVINCI_H
#define LOADINGSCREENS_DAVINCI_H

#include "LoadingScreens_Interface.h"
#include "StdColor.h"
#include "StdGlobalLocalizedText.hpp"

class TDaVinciGenericLoadingScreen : public TLoadingProcess
{
public:
	TDaVinciGenericLoadingScreen();
	virtual ~TDaVinciGenericLoadingScreen();






	virtual void Init(bool initSimple);
	virtual void Cleanup() {}
	virtual bool Render(TIF_Render_Implement*, float rElapsed, float);
	virtual void CriticalMemory() {}
	virtual void End();



	virtual bool IsPlaying() { return true; }

	void RenderText();
	void RenderWindow();
	void RenderTexture(void* pTexture, float upperLeftCornerX, float upperLeftCornerY,
		float lowerRightCornerX, float lowerRightCornerY, const TColor& textureColor,
		bool bFlipVertically, bool bFlipHorizontally);
	void ClearBackBuffer();
	void InitWindow();
	void InitFont();
	void InitBackground();
	void DumpData();

private:
	float m_renderElapsed;
	bool m_disabledForMemory;
	TColor m_missionNameTextColor;
	TColor m_missionNameTextureColor;
	TColor m_missionNameTextureHalfAlphaColor;
	void** m_cryptexTextures;
	int m_currentCryptexStep;
	float m_resolutionWidthScale;
	float m_resolutionHeightScale;
	float m_missionNameTextWidth;
	float m_loadingTextWidth;
	void* m_pLoadingScreenFont;
	void* m_cryptexBackgroundTexture;
	void* m_borderLeft;
	void* m_borderCenter;
	void* m_borderRight;
	void* m_goldenArrow;
	void* m_goldenLine;
	void* m_windowCorner;
	void* m_windowLineHorz;
	void* m_windowLineVert;
	void* m_windowBackgroundCorner;
	void* m_windowBackgroundLineHorz;
	void* m_windowBackgroundLineVert;
	void* m_missionImageLeft;
	void* m_missionImageRight;
	localization::TText m_missionNameText;
	localization::TText m_loadingText;
	bool m_bFinished;
	bool m_bSetup;
};

#endif
