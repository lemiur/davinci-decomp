#ifndef STDGLOBALLINEWRAPPEDTEXT_H
#define STDGLOBALLINEWRAPPEDTEXT_H

#include "GameAPIRender.h"

class CFontInterfaceAbstractor
{
public:
	virtual float GetStringWidth(int font, const unsigned char* pszText) = 0;
	virtual float GetHeight(int font) = 0;
	virtual void DrawStringAbsoluteCoordinate(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle) = 0;
	virtual void DrawString(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle) = 0;
};

class TLineWrappedText
{
public:
	typedef bool (*CustomGlyphCB)(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int&, bool, void*);
	typedef void (*LineBreakCB)(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int&, unsigned char, int, bool, void*);
	enum eOpcode { CHUNKOP_NORMALTEXT, CHUNKOP_CUSTOMGLYPH, CHUNKOP_LINEBREAK };
	struct TChunkSpecifier
	{
		unsigned short m_pixelWidth;
		unsigned short m_startNdx;
		unsigned short m_endNdx;
		unsigned char m_line;
		eOpcode m_Opcode;
	};

	CFontInterfaceAbstractor* m_pFontInterface;
	bool m_bCenterJustify;
	bool m_bRightJustify;
	const unsigned char* m_pStrText;
	int m_Font;
	CustomGlyphCB m_pCustomGlyphCBFunc;
	LineBreakCB m_pLineBreakCBFunc;
	void* m_pCallbackArg;
	int m_nLineHeight;
	int m_nTextVertOffset;
	int m_nMaxGlyphWidth;
	int m_Width;
	int m_Height;
	float m_Angle;
	unsigned char m_numLines;
	TArray<TChunkSpecifier> m_Chunks;
	void RenderAllLines(int offsetX, int offsetY, TRGBA color, bool bCenterJustify, bool bRightJustify);
	void RenderLine(int lineNum, int leftMargin, int topMargin, int& cursorX, int& cursorY, TRGBA& color);
	int GetLineWidth(int lineNum) const;
	unsigned int GetNumLines() const { return m_numLines; }
	void Initialize(CFontInterfaceAbstractor*, int, int&, const unsigned char*, int, unsigned char, unsigned char, unsigned char, bool, CustomGlyphCB, LineBreakCB, void*, float);
	TLineWrappedText() : m_bCenterJustify(false), m_bRightJustify(false), m_numLines(0) {}
};

#endif
