#ifndef FONTINTERFACE_TGOFONT_H
#define FONTINTERFACE_TGOFONT_H

#include "StdGlobalLineWrappedText.h"





















class CFontInterface_TGOFont : public CFontInterfaceAbstractor
{
public:
	// Inline bodies below need the corresponding TGOFont declarations in GO.h.
	virtual float GetStringWidth(int font, const unsigned char* pszText);
// 	virtual float GetStringWidth(int font, const unsigned char* pszText) { return TGOFont::GetStringWidth(font, pszText, 1.0f); } // NONMATCHING: needs GetStringWidth in GO.h
	virtual float GetHeight(int font);
// 	virtual float GetHeight(int font) // NONMATCHING: needs GetHeight and GetMasterScale in GO.h
// 	{
// 		return TGOFont::GetHeight(font, 1.0f) * TGOFont::GetMasterScale(font);
// 	}
	virtual void DrawStringAbsoluteCoordinate(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle);
// 	virtual void DrawStringAbsoluteCoordinate(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle) // NONMATCHING: needs DrawStringAbsoluteCoordinate in GO.h
// 	{
// 		TGOFont::DrawStringAbsoluteCoordinate(font, x, y, pszText, color, 1.0f, 1.0f, angle);
// 	}
	virtual void DrawString(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle);
// 	virtual void DrawString(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle) // NONMATCHING: needs DrawString in GO.h
// 	{
// 		TGOFont::DrawString(font, x, y, pszText, color, 1.0f, 1.0f, angle);
// 	}
};
#endif // FONTINTERFACE_TGOFONT_H
