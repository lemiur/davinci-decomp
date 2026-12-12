#include "Common.h"
#include "GameAPIScene.h"
#include "StdTextReader.h"
#include "EGInterface.h"
#include "StdFileName.h"
#include "ps2_materialsort.h"
#include <algorithm>

static TFont* currentFont;
static TFont* defaultFont;
TETexture* g_pBumpLightingTexture;
TETexture* g_pFlatBumpTexture;
TETexture* g_pFlatGlossTexture;
static TArray<TFont*> fonts;
// Remove a font registered in the handle list.
static inline void RemoveFont(TFont* font)
{
	TFont** i = fonts.Begin();
	TFont** end = fonts.End();
	while (i != end && *i != font)
		++i;
	fonts.Erase(i, i + 1);
}








// flags: -inline deferred,noauto
// Both map constructors expand the later RemapLowerToUpperCase helper.
// Retail calls the non-inline TFont destructor at all three deletion sites.
#include <string.h>


















namespace
{
class TUnicodeMapRec
{
public:
	unsigned short unicode, index;
	TUnicodeMapRec(unsigned short u, unsigned short i = 0) : unicode(u), index(i) {}
	bool operator<(const TUnicodeMapRec& other) const { return unicode < other.unicode; }
};
}

class TFont::TUnicodeMap
{
public:
	TArray<TUnicodeMapRec> m_map;
	int m_refCounter;
	TUnicodeMap(int numChars);
	TUnicodeMap(const unsigned short* characterMap, int numChars);
	int Lookup(unsigned short c) const;
	void RemapLowerToUpperCase();
};















inline int TFont::TUnicodeMap::Lookup(unsigned short c) const
{
	const TUnicodeMapRec* i = std::lower_bound(m_map.Begin(), m_map.End(), TUnicodeMapRec(c));
	if (m_map.End() != i && i->unicode == c)
		return i->index;
	else
		return 0;
}






TFont::TUnicodeMap::TUnicodeMap(int numChars) // NONMATCHING: needs Std::Copy, Inserter and Sort in StdAlg.h
	: m_refCounter(1)
{

	m_map.Reserve(numChars);
	for (int i = 0, c = 32; i != numChars; ++i, ++c)
		m_map.Add(TUnicodeMapRec(c, i));
	RemapLowerToUpperCase();
}
TFont::TUnicodeMap::TUnicodeMap(const unsigned short* characterMap, int numChars) // NONMATCHING: needs Std::Copy, Inserter and Sort in StdAlg.h
	: m_refCounter(1)
{

	m_map.Reserve(numChars);
	for (int i = 0; i != numChars; ++i)
		m_map.Add(TUnicodeMapRec(characterMap[i], i));
	std::sort(m_map.Begin(), m_map.End());
	RemapLowerToUpperCase();
}

inline void TFont::TUnicodeMap::RemapLowerToUpperCase()
{
	static const unsigned short s_pRemap[][2] =
	{
		{ 'a', 'A' }, { 'b', 'B' }, { 'c', 'C' }, { 'd', 'D' },
		{ 'e', 'E' }, { 'f', 'F' }, { 'g', 'G' }, { 'h', 'H' },
		{ 'i', 'I' }, { 'j', 'J' }, { 'k', 'K' }, { 'l', 'L' },
		{ 'm', 'M' }, { 'n', 'N' }, { 'o', 'O' }, { 'p', 'P' },
		{ 'q', 'Q' }, { 'r', 'R' }, { 's', 'S' }, { 't', 'T' },
		{ 'u', 'U' }, { 'v', 'V' }, { 'w', 'W' }, { 'x', 'X' },
		{ 'y', 'Y' }, { 'z', 'Z' }, { 0xe0, 0xc0 }, { 0xe1, 0xc1 },
		{ 0xe2, 0xc2 }, { 0xe3, 0xc3 }, { 0xe4, 0xc4 }, { 0xe8, 0xc8 },
		{ 0xe9, 0xc9 }, { 0xea, 0xca }, { 0xeb, 0xcb }, { 0xec, 0xcc },
		{ 0xed, 0xcd }, { 0xee, 0xce }, { 0xef, 0xcf }, { 0xf2, 0xd2 },
		{ 0xf3, 0xd3 }, { 0xf4, 0xd4 }, { 0xf5, 0xd5 }, { 0xf6, 0xd6 },
		{ 0xf9, 0xd9 }, { 0xfa, 0xda }, { 0xfb, 0xdb }, { 0xfc, 0xdc },
		{ 0xe7, 0xc7 }, { 0xf1, 0xd1 }, { 0x92, 0x27 }, { 0xb0, 0xba }
	};

	TArray<TUnicodeMapRec> extra;
	extra.Reserve(m_map.Length());
	for (int i = 0; i < sizeof(s_pRemap) / sizeof(s_pRemap[0]); ++i)
	{
		unsigned short c = s_pRemap[i][0];
		if (!Lookup(c))
		{
			int index = Lookup(s_pRemap[i][1]);
			if (index)
				extra.Add(TUnicodeMapRec(c, index));
		}
	}
	m_map.Reserve(m_map.Length() + extra.Length());
	m_map.Add(extra.Begin(), extra.End());
	std::sort(m_map.Begin(), m_map.End());
}

namespace
{
class TUnicodeMapFactory
{
	typedef TFont::TUnicodeMap TUnicodeMap;
	TArray<TUnicodeMap*> m_maps;

public:
	TUnicodeMap* Acquire(int numChars);
	TUnicodeMap* Acquire(const unsigned short* characterMap, int numChars);
	void Release(TUnicodeMap* map);
	~TUnicodeMapFactory()
	{
		for (TUnicodeMap** i = m_maps.Begin(), **end = m_maps.End(); i != end; ++i)
			delete *i;
	}
};

TUnicodeMapFactory unicodeMapFactory;

inline void TUnicodeMapFactory::Release(TUnicodeMap* map)
{
	for (TUnicodeMap** i = m_maps.Begin(), **end = m_maps.End(); i != end; ++i)
	{
		TUnicodeMap* entry = *i;
		if (map == entry)
		{
			if (!--entry->m_refCounter)
			{
				delete entry;
				m_maps.Erase(i, i + 1);
			}
			return;
		}
	}
}


inline TFont::TUnicodeMap* TUnicodeMapFactory::Acquire(int numChars)
{
	for (int i = 0, end = m_maps.Length(); i != end; ++i)
	{
		TUnicodeMap* map = m_maps[i];
		const TArray<TUnicodeMapRec>& records = map->m_map;
		if (numChars != records.Length())
			continue;
		int j;
		for (j = 0; j < numChars; ++j)
		{
			const TUnicodeMapRec& rec = records[i]; // BUG: original indexes the record with the factory index, not j.
			if (rec.unicode != j + 32)
				break;
		}
		if (j == numChars)
		{
			++map->m_refCounter;
			return map;
		}
	}

	TUnicodeMap* map = new TUnicodeMap(numChars);
	m_maps.Add(map);
	return map;
}



inline TFont::TUnicodeMap* TUnicodeMapFactory::Acquire(const unsigned short* characterMap, int numChars)
{
	for (int i = 0, end = m_maps.Length(); i != end; ++i)
	{
		TUnicodeMap* map = m_maps[i];
		const TArray<TUnicodeMapRec>& records = map->m_map;
		if (numChars != records.Length())
			continue;
		int j;
		for (j = 0; j < numChars; ++j)
		{
			const TUnicodeMapRec& rec = records[i]; // BUG: original indexes the record with the factory index, not j.
			if (rec.unicode != characterMap[rec.index])
				break;
		}
		if (j == numChars)
		{
			++map->m_refCounter;
			return map;
		}
	}

	TUnicodeMap* map = new TUnicodeMap(characterMap, numChars);
	m_maps.Add(map);
	return map;
}

}

inline void TFont::BuildAsciiMap()
{
	memset(m_asciiMap, 0, sizeof(m_asciiMap));
	const TArray<TUnicodeMapRec>& map = m_unicodeMap->m_map;
	int count = 0;
	for (int i = 0, end = map.Length(); i < end; ++i)
	{
		if (map[i].unicode < 128)
		{
			m_asciiMap[map[i].unicode] = map[i].index;
			++count;
		}
	}
	if (count == map.Length())
	{
		unicodeMapFactory.Release(m_unicodeMap);
		m_unicodeMap = 0;
	}
}






inline int TFont::UnicodeCharLookup(unsigned short c) const
{
	if (m_unicodeMap)
		return m_unicodeMap->Lookup(c);
	else
		return 0;
}

TFont::TFont(TIF_Render* pInterface, TImage* pImage, TMaterial* pMaterial, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, int numCharsPerLine) // NONMATCHING: map factory and coordinate conversion inlining
	: m_pInterface(pInterface),
	  m_pImage(pImage),
	  m_pMaterial(pMaterial),
	  m_Kerning(kerning),
	  m_id(id),
	  m_MasterScale(masterScale),
	  m_charWidth(charWidth),
	  m_charHeight(charHeight),
	  m_unicodeMap(unicodeMapFactory.Acquire(numChars))
{

	m_naturalCharWidths.Reserve(numChars);
	m_normalizedCharCoords.Reserve(numChars);


	int height = pImage->m_createdHeight;

	int normalWidth = pImage->m_createdWidth;

	if (pImage->m_imageType == 5) normalWidth *= 4;

	int i = 0;
	for (int h = 0; h < height; h += charHeight)
	{
		for (int w = 0, nc = 0; i != numChars && nc != numCharsPerLine; w += charWidth, ++nc, ++i)
		{
			m_normalizedCharCoords.Add(TNormalizedCharCoords(TCharCoords(w, h, w + charWidth - 1, h + charHeight - 1), normalWidth, height));
			m_naturalCharWidths.Add(charWidth);
		}
	}
	BuildAsciiMap();


}
TFont::TFont(TIF_Render* pInterface, TImage* pImage, TMaterial* pMaterial, float kerning, float masterScale, unsigned int id, int numChars, int charWidth, int charHeight, TCharCoords* characterUV, const unsigned short* characterMap) // NONMATCHING: map factory and coordinate conversion inlining
	: m_pInterface(pInterface),
	  m_pImage(pImage),
	  m_pMaterial(pMaterial),
	  m_Kerning(kerning),
	  m_id(id),
	  m_MasterScale(masterScale),
	  m_charWidth(charWidth),
	  m_charHeight(charHeight),
	  m_unicodeMap(unicodeMapFactory.Acquire(characterMap, numChars))
{



	int normalWidth = pImage->m_createdWidth;
	if (pImage->m_imageType == 5) normalWidth *= 4;
	m_naturalCharWidths.Reserve(numChars);
	m_normalizedCharCoords.Reserve(numChars);
	int height = pImage->m_createdHeight;

	for (int i = 0; i != numChars; ++i)
	{
		TCharCoords& uv = characterUV[i];
		m_normalizedCharCoords.Add(TNormalizedCharCoords(uv, normalWidth, height));
		m_naturalCharWidths.Add(uv.coords[2] - uv.coords[0] + 1);
	}
	BuildAsciiMap();



}

TFont::~TFont()
{
	if (m_unicodeMap)
		unicodeMapFactory.Release(m_unicodeMap);
	if (m_pMaterial)
	{
		delete m_pMaterial;

		m_pMaterial = 0;
	}
}



























TIF_Render_Ext_Implement::TIF_Render_Ext_Implement(TIF_Render* pRender)

{
	this->pRender = pRender;

	g_pBumpLightingTexture = 0;
	g_pFlatBumpTexture = 0;
	g_pFlatGlossTexture = 0;
}
TIF_Render_Ext_Implement::~TIF_Render_Ext_Implement()
{
	delete defaultFont;
	defaultFont = 0;
	currentFont = 0;

	if (g_pBumpLightingTexture)
	{
		gI->pRes->Unlock(g_pBumpLightingTexture);
		g_pBumpLightingTexture = 0;
	}

	if (g_pFlatBumpTexture)
	{
		gI->pRes->Unlock(g_pFlatBumpTexture);
		g_pFlatBumpTexture = 0;
	}

	if (g_pFlatGlossTexture)
	{
		gI->pRes->Unlock(g_pFlatGlossTexture);
		g_pFlatGlossTexture = 0;
	}


	fonts.SetAllocLength(0);
}


























void TIF_Render_Ext_Implement::LoadBumpLightingTexture() { }

void* TIF_Render_Ext_Implement::GetBumpLightingTexture()
{
	return g_pBumpLightingTexture->mipmap;
}













bool TIF_Render_Ext_Implement::Font_Init()
{
	Font_SetFont(0);
	return true;
}



bool TIF_Render_Ext_Implement::CloseVideoMode() { return true; }



bool TIF_Render_Ext_Implement::OpenVideoMode() { return true; }



void* TIF_Render_Ext_Implement::Font_CreateFixedWidth(TETexture* pImage, float kerning, float masterScale, int numChars, int charWidth, int charHeight, int numCharsPerLine)
{
	TMaterial* material = new TMaterial;
	material->m_flags |= 0x60;


	material->m_renderLayer.m_descriptor = gI->pRender->GetDefaultDescriptorByIndex(32);
	material->m_renderLayer.m_numTextures = 1;
	material->m_renderLayer.m_dLayer[0].m_texture = pImage->mipmap;
	TFont* font = new TFont(pRender, pImage->pImage, material, kerning, masterScale, fonts.Length(), numChars, charWidth, charHeight, numCharsPerLine);
	fonts.Add(font);
	return font;
}

void* TIF_Render_Ext_Implement::Font_CreateFromFile(TETexture* pImage, TTextReader* pReader, float masterScale) // NONMATCHING: needs strtol in stdlib.h
{
	if (!pReader)
		return 0;

	unsigned int iString = 0;
	AToI(pReader->GetString(iString++));
	AToI(pReader->GetString(iString++));
	int charWidth = AToI(pReader->GetString(iString++));
	int charHeight = AToI(pReader->GetString(iString++));
	AToI(pReader->GetString(iString++));
	int kerning = AToI(pReader->GetString(iString++));

	TArray<unsigned short> characterMap;
	characterMap.Reserve(pReader->nLines);

	TArray<TCharCoords> characterUVs;
	characterUVs.Reserve(pReader->nLines);


	char* tok = pReader->GetString(iString);
	if (tok[0] != '0' || tok[1] != 'x')
	{
		characterMap.Add(' ');
		int uv0 = AToI(pReader->GetString(iString++));
		int uv1 = AToI(pReader->GetString(iString++));
		int uv2 = AToI(pReader->GetString(iString++));
		int uv3 = AToI(pReader->GetString(iString++));
		characterUVs.Add(TCharCoords(uv0, uv1, uv2, uv3));
	}



	int iLine = 0;
	for (; iLine < pReader->nLines; iLine++)
		if (pReader->dLine[iLine].indexFirstString == iString)
			break;
	for (; iLine < pReader->nLines; iLine++) { // RULE-EXCEPTION: R23, loop test and first body row are consecutive at 542 and 543.
		if (pReader->dLine[iLine].indexStringCount < 4)
			continue;
		int iString = pReader->dLine[iLine].indexFirstString;

		char* tok = pReader->GetString(iString++);
		if (tok[0] == '0' && tok[1] == 'x')
			characterMap.Add(strtol(tok, 0, 0));
		else
			characterMap.Add(tok[0]);
		int uv0 = AToI(pReader->GetString(iString++));
		int uv1 = AToI(pReader->GetString(iString++));
		int uv2 = AToI(pReader->GetString(iString++));
		int uv3 = AToI(pReader->GetString(iString++));
		characterUVs.Add(TCharCoords(uv0, uv1, uv2, uv3));
	}


	TMaterial* material = new TMaterial;
	material->m_flags |= 0x60;
	material->m_renderLayer.m_descriptor = gI->pRender->GetDefaultDescriptorByIndex(32);
	material->m_renderLayer.m_numTextures = 1;
	material->m_renderLayer.m_dLayer[0].m_texture = pImage->mipmap;
	TFont* font = new TFont(pRender, pImage->pImage, material, kerning, masterScale, fonts.Length(), characterUVs.Length(), charWidth, charHeight, characterUVs.Begin(), characterMap.Begin());
	fonts.Add(font);
	return font;
}

void Font_DestroyDefault()
{
	if (defaultFont)
	{
		delete defaultFont;
		defaultFont = 0;
		currentFont = 0;
	}
}

void Font_LoadSelectDefault(TIF_Render_Ext* render)
{
	if (!defaultFont)
	{
		TString strTmp;


		strTmp.Set("cdrom0:\\engine\\interfc\\stdfont.st2");




		TImage* pImage = TImage::LoadTImageFromFile(TFileName(strTmp));
		if (!pImage)
			return;


		TETexture* pTexture = new TETexture(pImage);

		if (pTexture && pTexture->pImage)
		{
			pTexture->LayersConstruct();
		}

		defaultFont = (TFont*)render->Font_CreateFixedWidth(pTexture, 0.0f, 1.0f, 160, 15, 24, 16);
	}



	currentFont = defaultFont;
}




bool TIF_Render_Ext_Implement::Font_Destroy(void* fontHandle)
{
	if (!fontHandle)
		return false;

	TFont* font = (TFont*)fontHandle;
	RemoveFont(font);
	delete font;

	return true;
}




bool TIF_Render_Ext_Implement::Font_SetFont(void* fontHandle)
{
	if (fontHandle)
	{
		currentFont = (TFont*)fontHandle;
	}
	else
	{
		if (!defaultFont)
		{
			if (gI->pRes)
			{

				TString str("%s\\stdfont", "Interfc");
				TETexture* pTexture = (TETexture*)gI->pRes->Lock(TFileName(str), 0, 0);
				if (!pTexture)
				{
					TString str2("interface\\stdfont");
					pTexture = (TETexture*)gI->pRes->Lock(TFileName(str2), 0, 0);
				}

				Font_SetDefaultFont(Font_CreateFixedWidth(pTexture, 0.0f, 1.0f, 160, 15, 24, 16));
			}
		}


		currentFont = defaultFont;
	}

	return currentFont != 0;
}


bool TIF_Render_Ext_Implement::Font_SetDefaultFont(void* fontHandle)
{
	defaultFont = (TFont*)fontHandle;

	return true;
}



float TIF_Render_Ext_Implement::Font_GetDesiredScaleX(void* fontHandle, int desiredCharWidth)
{
	if (!fontHandle)
	{
		if (!defaultFont)
			Font_SetFont(0);
		fontHandle = defaultFont;
	}
	TFont* font = (TFont*)fontHandle;



	return desiredCharWidth / (font->m_charWidth * font->m_MasterScale);
}



float TIF_Render_Ext_Implement::Font_GetDesiredScaleY(void* fontHandle, int desiredCharHeight)
{
	if (!fontHandle)
	{
		if (!defaultFont)
			Font_SetFont(0);
		fontHandle = defaultFont;
	}
	TFont* font = (TFont*)fontHandle;



	return desiredCharHeight / (font->m_charHeight * font->m_MasterScale);
}


float TIF_Render_Ext_Implement::Font_GetHeight(void* fontHandle, float scaleY)
{
	if (!fontHandle)
	{
		if (!defaultFont)
			Font_SetFont(0);
		fontHandle = defaultFont;
	}
	TFont* font = (TFont*)fontHandle;


	return scaleY * (font->m_charHeight * font->m_MasterScale);
}


float TIF_Render_Ext_Implement::Font_GetMasterScale(void* fontHandle)
{
	if (!fontHandle)
	{
		if (!defaultFont)
			Font_SetFont(0);
		fontHandle = defaultFont;
	}
	TFont* font = (TFont*)fontHandle;


	return font->m_MasterScale;
}






float TIF_Render_Ext_Implement::Font_GetStringWidth(void* fontHandle, const unsigned char* string, float scaleX)
{
	if (!fontHandle)
	{
		if (!defaultFont)
			Font_SetFont(0);
		fontHandle = defaultFont;
	}
	TFont* font = (TFont*)fontHandle;







	float w = 0.0f;
	for (; *string; ++string)
	{
		int i = font->CharLookup(*string);
		w += font->m_MasterScale * (unsigned int)font->m_naturalCharWidths[i] + font->m_Kerning * font->m_MasterScale;
	}
	return w * scaleX;

}


float TIF_Render_Ext_Implement::Font_GetASCIIStringWidth(void* fontHandle, const char* string, float scaleX)
{
	if (!fontHandle)
	{
		if (!defaultFont)
			Font_SetFont(0);
		fontHandle = defaultFont;
	}
	TFont* font = (TFont*)fontHandle;







	float w = 0.0f;
	for (; *string; ++string)
	{
		int i = font->CharLookup(*string);
		w += font->m_MasterScale * (unsigned int)font->m_naturalCharWidths[i] + font->m_Kerning * font->m_MasterScale;
	}
	return w * scaleX;

}















































































































bool TIF_Render_Ext_Implement::Font_DrawString(float x, float y, const unsigned char* string, TColor color, float scaleX, float scaleY, int nChars, float angle)
{

	if (!currentFont)
	{
		Font_SetFont(0);
	}



	TColor aAdjustedColor = color;















	return pRender->RenderString(currentFont, TVector2(x, y), string, aAdjustedColor, scaleX, scaleY, nChars, angle);









}




bool TIF_Render_Ext_Implement::Font_DrawASCIIString(float x, float y, const char* string, TColor color, float scaleX, float scaleY, int nChars, float angle)
{

	if (!currentFont)
	{
		Font_SetFont(0);
	}



	TColor aAdjustedColor = color;















	return pRender->RenderASCIIString(currentFont, TVector2(x, y), string, aAdjustedColor, scaleX, scaleY, nChars, angle);









}

bool TIF_Render_Ext_Implement::Font_DrawASCIIStringList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars)
{

	for (int i = 0; i < nString; i++)
	{
		Font_DrawASCIIString(x, y, string[i], color, scaleX, scaleY, nChars, 0.0f);
		y += yDelta;
	}
	return true;


























}




bool TIF_Render_Ext_Implement::Font_DrawStringList(float x, float y, int yDelta, const unsigned char** string, int nString, TColor color, float scaleX, float scaleY, int nChars)
{

	for (int i = 0; i < nString; i++)
	{
		Font_DrawString(x, y, string[i], color, scaleX, scaleY, nChars, 0.0f);
		y += yDelta;
	}
	return true;


























}


bool TIF_Render_Ext_Implement::Draw2D_Rectangle(const TRectangle* lpRect, bool fFill, TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead)
{













































































































	TMaterial* material = pRender->GetDefaultMaterial((EDefaultMaterial)7);




	TMaterialSortManager::SetMaterial(material, 15);


	pRender->SetRender_ReferenceValue(color);

	pRender->RenderRectangle(lpRect, fFill, color, fAlphaBlend, depth, ignoreDepthRead);

	return true;
}

