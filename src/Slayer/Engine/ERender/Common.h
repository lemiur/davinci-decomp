#ifndef RENDER_COMMON_H
#define RENDER_COMMON_H
#include "RenderInterface.h"
#include "StdDynArray.h"

extern "C" long strtol(const char*, char**, int); // Pending declaration in stdlib.h.

class TCharCoords
{
public:
	unsigned short coords[4];
	TCharCoords(unsigned short x0, unsigned short y0, unsigned short x1, unsigned short y1)
	{
		coords[0] = x0;
		coords[1] = y0;
		coords[2] = x1;
		coords[3] = y1;
	}
};

class TFont
{
public:
	class TUnicodeMap;
	class TNormalizedCharCoords
	{
	public:
		float coords[4];
		TNormalizedCharCoords(const TCharCoords& uv, int width, int height)
		{
			coords[0] = (0.5f + uv.coords[0]) / width;
			coords[1] = (0.5f + uv.coords[1]) / height;
			coords[2] = (1.5f + uv.coords[2]) / width;
			coords[3] = (1.5f + uv.coords[3]) / height;
		}
	};

	TIF_Render* m_pInterface;
	TImage* m_pImage;
	TMaterial* m_pMaterial;
	float m_Kerning;
	unsigned int m_id;
	float m_MasterScale;
	int m_charWidth;
	int m_charHeight;
	void* m_texture;
	TUnicodeMap* m_unicodeMap;
	unsigned char m_asciiMap[128];
	TArray<TNormalizedCharCoords> m_normalizedCharCoords;
	TArray<char> m_naturalCharWidths;

	TFont(TIF_Render*, TImage*, TMaterial*, float, float, unsigned int, int, int, int, int);
	TFont(TIF_Render*, TImage*, TMaterial*, float, float, unsigned int, int, int, int,
		TCharCoords*, const unsigned short*);
	~TFont();
	void BuildAsciiMap();
	int UnicodeCharLookup(unsigned short c) const;
	int CharLookup(unsigned short c) const
	{
		return c < 128 ? m_asciiMap[c] : UnicodeCharLookup(c);
	}
};

class TIF_Render_Ext_Implement : public TIF_Render_Ext
{
public:
	TIF_Render* pRender;
	TIF_Render_Ext_Implement(TIF_Render* pRender);
	virtual ~TIF_Render_Ext_Implement();
	virtual bool CloseVideoMode();
	virtual bool OpenVideoMode();
	virtual bool Draw2D_Rectangle(const TRectangle* lpRect, bool fFill, TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead);
	virtual bool Font_Init();
	virtual void* Font_CreateFixedWidth(TETexture* pImage, float kerning, float masterScale, int numChars, int charWidth, int charHeight, int numCharsPerLine);
	virtual void* Font_CreateFromFile(TETexture* pImage, TTextReader* pReader, float masterScale);
	virtual bool Font_Destroy(void* fontHandle);
	virtual bool Font_SetFont(void* fontHandle);
	virtual bool Font_SetDefaultFont(void* fontHandle);
	virtual float Font_GetDesiredScaleX(void* fontHandle, int desiredCharWidth);
	virtual float Font_GetDesiredScaleY(void* fontHandle, int desiredCharHeight);
	virtual float Font_GetHeight(void* fontHandle, float scaleY);
	virtual float Font_GetMasterScale(void* fontHandle);
	virtual float Font_GetStringWidth(void* fontHandle, const unsigned char* string, float scaleX);
	virtual bool Font_DrawString(float x, float y, const unsigned char* string, TColor color, float scaleX, float scaleY, int nChars, float angle);
	virtual bool Font_DrawStringList(float x, float y, int yDelta, const unsigned char** string, int nString, TColor color, float scaleX, float scaleY, int nChars);
	virtual float Font_GetASCIIStringWidth(void* fontHandle, const char* string, float scaleX);
	virtual bool Font_DrawASCIIString(float x, float y, const char* string, TColor color, float scaleX, float scaleY, int nChars, float angle);
	virtual bool Font_DrawASCIIStringList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars);
	virtual void LoadBumpLightingTexture();
	virtual void* GetBumpLightingTexture();
};

void Font_LoadSelectDefault(TIF_Render_Ext* render);
void Font_DestroyDefault();
#endif
