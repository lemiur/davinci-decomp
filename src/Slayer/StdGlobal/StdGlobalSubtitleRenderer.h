#ifndef STDGLOBALSUBTITLERENDERER_H
#define STDGLOBALSUBTITLERENDERER_H

class TFileName;





class TIF_SubtitleRenderer
{
public:
	TIF_SubtitleRenderer() {}
	virtual ~TIF_SubtitleRenderer() {}
	virtual bool Init(const TFileName& movieFilename, const char* pFontFilename) = 0;
	virtual void Update(int frameNum) = 0;
	virtual void Enable(bool enabled) = 0;
};

#endif
