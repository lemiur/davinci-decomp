#ifndef FONTINTERFACE_TGOFONT_H
#define FONTINTERFACE_TGOFONT_H

// CFontInterfaceAbstractor belongs to the line-wrapped text interface.
// The adapter can be enabled once that base and the TGOFont methods are declared.




















// class CFontInterface_TGOFont : public CFontInterfaceAbstractor
// {
// public:


// 	virtual float GetStringWidth(int font, const unsigned char* pszText) { return TGOFont::GetStringWidth(font, pszText, 1.0f); } // NONMATCHING: needs GetStringWidth in GO.h

// 	virtual float GetHeight(int font) // NONMATCHING: needs GetHeight and GetMasterScale in GO.h
// 	{
// 		return TGOFont::GetHeight(font, 1.0f) * TGOFont::GetMasterScale(font);
// 	}

// 	virtual void DrawStringAbsoluteCoordinate(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle) // NONMATCHING: needs DrawStringAbsoluteCoordinate in GO.h
// 	{
// 		TGOFont::DrawStringAbsoluteCoordinate(font, x, y, pszText, color, 1.0f, 1.0f, angle);
// 	}

// 	virtual void DrawString(int font, float x, float y, const unsigned char* pszText, const TColor& color, float angle) // NONMATCHING: needs DrawString in GO.h
// 	{
// 		TGOFont::DrawString(font, x, y, pszText, color, 1.0f, 1.0f, angle);
// 	}
// };
#endif // FONTINTERFACE_TGOFONT_H
