#include "LoadingScreens_DaVinci.h"

static TDaVinciGenericLoadingScreen* s_pGlobalInstance;

















TDaVinciGenericLoadingScreen::TDaVinciGenericLoadingScreen()
	: m_renderElapsed(0), m_disabledForMemory(false),
	  m_missionNameTextColor(255, 255, 195, 0),
	  m_missionNameTextureColor(255, 255, 255, 255),
	  m_missionNameTextureHalfAlphaColor(120, 255, 255, 255),
	  m_currentCryptexStep(0), m_resolutionWidthScale(1), m_resolutionHeightScale(1),
	  m_pLoadingScreenFont(0), m_bFinished(false), m_bSetup(false)
{
	s_pGlobalInstance = this;

	m_cryptexTextures = 0;
}

TDaVinciGenericLoadingScreen::~TDaVinciGenericLoadingScreen()
{
	DumpData();
}

// UNWRITTEN: void TDaVinciGenericLoadingScreen::DumpData()
// {










































// }














// UNWRITTEN: void TDaVinciGenericLoadingScreen::InitBackground()
// {















































































// }

// UNWRITTEN: void TDaVinciGenericLoadingScreen::InitFont()
// {
//   TTextReaderParams textparams;
//   TString textFileName;
//   TString fontFileName;
//   int textureWidth;
//   int textureHeight;
//   TETexture* pTexture;
//   TTextReader* pReader;







// }



























// UNWRITTEN: void TDaVinciGenericLoadingScreen::InitWindow()
// {







// }

// UNWRITTEN: void TDaVinciGenericLoadingScreen::Init(bool initSimple)
// {
















// }

void TDaVinciGenericLoadingScreen::End()
{
	m_bFinished = true;
}

// UNWRITTEN: void TDaVinciGenericLoadingScreen::ClearBackBuffer()
// {

























// }

// UNWRITTEN: void TDaVinciGenericLoadingScreen::RenderTexture(void* pTexture, float upperLeftCornerX, float upperLeftCornerY, float lowerRightCornerX, float lowerRightCornerY, const TColor& textureColor, bool bFlipVertically, bool bFlipHorizontally)
// {


























// }





























// UNWRITTEN: void TDaVinciGenericLoadingScreen::RenderWindow()
// {























// }

















// UNWRITTEN: void TDaVinciGenericLoadingScreen::RenderText()
// {
//   float xCordinate;
//   float yCordinate;
















// }

// UNWRITTEN: unsigned char TDaVinciGenericLoadingScreen::Render(TIF_Render_Implement*, float rElapsed, float)
// {










































// }







































void DumpDaVinciLoadingScreen()
{
	if (s_pGlobalInstance)
		s_pGlobalInstance->End();
}
