#ifndef STDGLOBALCINEMATICSUBTITLEINSTANCE_H
#define STDGLOBALCINEMATICSUBTITLEINSTANCE_H

#include "StdGlobalLineWrappedText.h"
#include "StdGlobalLocalizedText.hpp"

class TCinematicSubtitleInstance
{
public:
	enum eState { STATE_FADEIN, STATE_RESTING, STATE_SWITCHING_LINES, STATE_FADEOUT, STATE_DEAD };

	void DoCreate(CFontInterfaceAbstractor* pFontInterface, int font, int screenOrBoxWidth, int horzPosition, int vertPosition, localization::TText* pSpeaker, localization::TText text, float time, bool bUseAltPositionLogic, bool bShouldCenter, int maxLinesToDisplayAtOnce, bool bCenterOneLiners, int lineHeight);
	void Create(CFontInterfaceAbstractor* pFontInterface, int font, int screenWidth, int vertPosition, localization::TText text, float time);
	void Create(CFontInterfaceAbstractor* pFontInterface, int font, int screenWidth, int vertPosition, localization::TText speaker, localization::TText text, float time);
	void CreateAtPosition(CFontInterfaceAbstractor* pFontInterface, int font, int textBoxWidth, int horzPosition, int vertPosition, localization::TText speaker, localization::TText text, float time, int lineHeight);
	void CreateAtPosition(CFontInterfaceAbstractor* pFontInterface, int font, int textBoxWidth, int horzPosition, int vertPosition, localization::TText text, float time, int lineHeight);
	void Tick(float elapsed);
	void Draw();
	static bool OnCustomGlyph(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int&, bool, void*);
	static void OnLineBreak(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int& newCursorY, unsigned char, int, bool, void*);

	TRGBA m_speakerColor;
	TRGBA m_textColor;
	localization::TText m_text;
	localization::TText m_speaker;
	bool m_bShouldCenter;
	bool m_bCenterOneLiners;
	int m_maxLinesToDisplayAtOnce;
	int m_screenOrBoxWidth;
	bool m_bHasSpeaker;
	float m_timeToDisplay;
	TLineWrappedText m_TextWrapper;
	TRectangle m_textRect;
	eState m_state;
	float m_stateElapsed;
	unsigned char m_firstDisplayedLine;
	unsigned char m_lineCursor;
	float m_beatTime;
	int m_speakerWidth;
	int m_font;
	CFontInterfaceAbstractor* m_pFontInterface;
};

#endif
