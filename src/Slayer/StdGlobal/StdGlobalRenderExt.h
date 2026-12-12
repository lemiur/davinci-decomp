#ifndef STDGLOBALRENDEREXT_H
#define STDGLOBALRENDEREXT_H



class TRectangle;
class TETexture;
class TTextReader;
class TColor;
class TIF_Render_Ext
{
public:
	virtual ~TIF_Render_Ext() {}
	virtual bool CloseVideoMode() = 0;
	virtual bool OpenVideoMode() = 0;
	virtual bool Draw2D_Rectangle(const TRectangle* lpRect, bool fFill, TColor color, bool fAlphaBlend, float depth, bool ignoreDepthRead) = 0;
	virtual bool Font_Init() = 0;
	virtual void* Font_CreateFixedWidth(TETexture* pImage, float kerning, float masterScale, int numChars, int charWidth, int charHeight, int numCharsPerLine) = 0;
	virtual void* Font_CreateFromFile(TETexture* pImage, TTextReader* pReader, float masterScale) = 0;
	virtual bool Font_Destroy(void* fontHandle) = 0;
	virtual bool Font_SetFont(void* fontHandle) = 0;
	virtual bool Font_SetDefaultFont(void* fontHandle) = 0;
	virtual float Font_GetDesiredScaleX(void* fontHandle, int desiredCharWidth) = 0;
	virtual float Font_GetDesiredScaleY(void* fontHandle, int desiredCharHeight) = 0;
	virtual float Font_GetHeight(void* fontHandle, float scaleY) = 0;
	virtual float Font_GetMasterScale(void* fontHandle) = 0;
	virtual float Font_GetStringWidth(void* fontHandle, const unsigned char* string, float scaleX) = 0;
	virtual bool Font_DrawString(float x, float y, const unsigned char* string, TColor color, float scaleX, float scaleY, int nChars, float angle) = 0;
	virtual bool Font_DrawStringList(float x, float y, int yDelta, const unsigned char** string, int nString, TColor color, float scaleX, float scaleY, int nChars) = 0;
	virtual float Font_GetASCIIStringWidth(void* fontHandle, const char* string, float scaleX) = 0;
	virtual bool Font_DrawASCIIString(float x, float y, const char* string, TColor color, float scaleX, float scaleY, int nChars, float angle) = 0;
	virtual bool Font_DrawASCIIStringList(float x, float y, int yDelta, const char** string, int nString, TColor color, float scaleX, float scaleY, int nChars) = 0;
};
#endif
