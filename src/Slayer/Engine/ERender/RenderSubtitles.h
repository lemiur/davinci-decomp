#ifndef RENDERSUBTITLES_H
#define RENDERSUBTITLES_H

#include "StdGlobalSubtitleRenderer.h"
#include "StdGlobalCinematicSubtitleInstance.h"
#include "StdGlobalMovieSubtitles.h"

class TIF_SubtitleRenderer_Implement;
class TFont;

class TRenderExtFontAdapter : public CFontInterfaceAbstractor
{
public:



	void Setup(TIF_SubtitleRenderer_Implement* pSubtitleRenderer) { m_pSubtitleRenderer = pSubtitleRenderer; }

	virtual float GetStringWidth(int, const unsigned char* pszText);
	virtual float GetHeight(int);
	virtual void DrawStringAbsoluteCoordinate(int, float x, float y, const unsigned char* pszText, const TColor& color, float angle);
	virtual void DrawString(int, float x, float y, const unsigned char* pszText, const TColor& color, float angle);

	TIF_SubtitleRenderer_Implement* m_pSubtitleRenderer;
};

class TIF_SubtitleRenderer_Implement : public TIF_SubtitleRenderer
{
public:















	virtual ~TIF_SubtitleRenderer_Implement() {}
	virtual bool Init(const TFileName& movieFilename, const char* pFontFilename);
	virtual void Update(int frameNum);
	virtual void Enable(bool enabled);

	void* LoadSubtitleFont(const char* pFontFilename);

	TRenderExtFontAdapter m_fontAdapter;
	TCinematicSubtitleInstance m_subtitleInstance;
	TFont* m_pFont;
	TArray<TMovieSubtitleManager::TLineEntry> m_subtitleLines;
	int m_subtitleIdx;
	float m_totalTime;
	bool m_drawSubtitle;
	unsigned int m_lastUpdateTicks;
	bool m_disableSubtitle;
	bool m_showSubtitle;
	TArray<localization::TText> m_pSpeakerNames;
	TArray<localization::TText> m_pLines;
};

#endif
