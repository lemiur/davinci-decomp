#ifndef PS2_CLIP_H
#define PS2_CLIP_H

#include "RenderInterface.h"
#include "stdGlobalProjectorLight.h"

class TProjection
{
public:
	float projFactorX;
	float projFactorY;
	float projDX;
	float projDY;
};

class TClipState
{
public:
	TFastClipPlanes screenClip;
	TPlane dClip[8];
	int nClip;
	int dCustomClip[2];
	int nCustomClip;
	float fovHoriz;
	float fovVert;
	bool fullViewport;
	bool m_bOrthogonal;
	TRectangle viewport;
	float clipNearUnscaled;
	float clipNear;
	float clipFar;
	float clipFarRcp;
	float scaleIncoming;
	TProjection StP_glide;
	TProjection StP_sensible;
	TProjection PtS;

	void CalcScreenClipPlanes();
	void CalcGuardBandClipPlanes();
};

extern TClipState gClipState;

#endif
