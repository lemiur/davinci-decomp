#ifndef CINEMATICSUBTITLE_H
#define CINEMATICSUBTITLE_H
#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdColor.h"
#include "StdMathVector.h"

class TCinematic2DItemManager;

// TCinematic2DItem -- A line of text or an image drawn over a cinematic for a while, fading in and out.
class TCinematic2DItem
{
public:
	virtual void Tick(float elapsed);
	virtual void PostRender();

	float m_xCordinate;
	float m_yCordinate;
	float m_duration;
	float m_fadeInTime;
	float m_fadeOutTime;
	float m_totalElapsed;
	TCinematic2DItemManager* m_pManager;
};

class TCinematicText : public TCinematic2DItem
{
public:
	TCinematicText(int fontID, float xCordinate, float yCordinate, TIDString textTag, float duration, float fadeInTime, float fadeOutTime, const TColor& color, bool bCenterJustify);

	int m_fontID;
	TColor m_color;
	unsigned char* m_text;
};

class TCinematicTexture : public TCinematic2DItem
{
public:
	TCinematicTexture(void* textureHandle, float xCordinate, float yCordinate, float height, float width, float duration, float fadeInTime, float fadeOutTime);

	TVector2 m_upperLeftCorner;
	TVector2 m_lowerRightCorner;
	void* m_textureHandle;
};

// TCinematic2DItemManager -- The 2D items a cinematic is showing.
class TCinematic2DItemManager
{
public:
	void AddCinematic2DItem(TCinematic2DItem* pCinematicText);

	TArray<TCinematic2DItem*> m_dCinematic2DItemList;
};

#endif
