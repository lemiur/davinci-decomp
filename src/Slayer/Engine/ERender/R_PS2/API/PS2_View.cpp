// flags: -inline auto,level=1
// The plane helper expands but its vector operations stay out of line.
#include "PS2_Clip.h"

static inline void SetClipPlane(TPlane& plane, float x, float y, float z, float d)
{
	plane.n.x = x;
	plane.n.y = y;
	plane.n.z = z;
	plane.d = d;
}

static inline void SetClipPlane(TPlane& plane, const TVector& a, const TVector& b, const TVector& c)
{
	plane.n = Cross(b - a, b - c);
	plane.n.Normalize();
	plane.d = Dot(plane.n, a);
}


// UNWRITTEN: TMatrix4x4* TIF_Render_Implement::GetRender_CameraToScreenMatrix() { }





// UNWRITTEN: TMatrix4x4* TIF_Render_Implement::GetRender_WorldToCameraMatrix() { }
















// UNWRITTEN: unsigned char TIF_Render_Implement::SetRender_TextureTransform(int, TMatrix4x4*) { }

// UNWRITTEN: /* static */ unsigned char TIF_Render_Implement::View_InternalSetup(bool forceViewportToFullSize, bool updateProjection)
// {
//   float x2;
//   float y2;
//   _PS2ViewPort viewport;
//   PS2ProjectionData projection;
























































































































// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_GetParams(TRViewParams& dst)
// {











// }

// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetMatrix(unsigned int type, const TMatrix4* pData)
// {













































// }

// UNWRITTEN: unsigned char TIF_Render_Implement::View_PushMatrix(unsigned int type)
// {















// }

// UNWRITTEN: unsigned char TIF_Render_Implement::View_PopMatrix(unsigned int type)
// {
//   TMatrix4* pPtr;



















// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetClipBound(const TRectangle* pRect, float nearZ, float farZ)
// {
//   float scaleWidth;
//   float scaleHeight;
//   int x;
//   int y;
//   int w;
//   int h;
























// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetClipNear(float z)
// {












// }

// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetClipFar(float z)
// {












// }

// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetViewport(const TRectangle* pRect)
// {
















// }

// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetFOV(float fullFOVinRadians)
// {
//   float ratio;





























// }

// UNWRITTEN: void TIF_Render_Implement::View_SetProjectionType(unsigned int projType)
// {
//   unsigned char bIsOrthogonal;


















// }

void TClipState::CalcScreenClipPlanes() // NONMATCHING: frustum scale and corner register allocation
{































	float nearDist = gClipState.clipNear;
	float farDist = gClipState.clipFar;


	if (m_bOrthogonal)
	{

		float w = gClipState.fovHoriz;
		float h = gClipState.fovVert;


		SetClipPlane(dClip[0], 0, 0, 1, nearDist);
		SetClipPlane(dClip[1], 0, 0, -1, -farDist);


		SetClipPlane(dClip[2], 1, 0, 0, -w);
		SetClipPlane(dClip[3], -1, 0, 0, -w);
		SetClipPlane(dClip[4], 0, -1, 0, -h);
		SetClipPlane(dClip[5], 0, 1, 0, -h);
	}
	else
	{
		TVector corner[4];
		TVector near_corner[4];
		float w = Vu0Tangent(gClipState.fovHoriz);
		float h = Vu0Tangent(gClipState.fovVert);
		float nw = w * nearDist;
		float nh = h * nearDist;
		w = w * farDist;
		h = h * farDist;



		SetClipPlane(dClip[0], 0, 0, 1, nearDist);
		SetClipPlane(dClip[1], 0, 0, -1, -farDist);



		corner[0].Set(-w, h, farDist);
		corner[1].Set(w, h, farDist);
		corner[2].Set(-w, -h, farDist);
		corner[3].Set(w, -h, farDist);

		near_corner[0].Set(-nw, nh, nearDist);
		near_corner[1].Set(nw, nh, nearDist);
		near_corner[2].Set(-nw, -nh, nearDist);
		near_corner[3].Set(nw, -nh, nearDist);

		SetClipPlane(dClip[2], near_corner[0], corner[2], corner[0]);
		SetClipPlane(dClip[3], near_corner[1], corner[1], corner[3]);
		SetClipPlane(dClip[4], near_corner[0], corner[0], corner[1]);
		SetClipPlane(dClip[5], near_corner[2], corner[3], corner[2]);
	}

	screenClip.Set(dClip);

}

void TClipState::CalcGuardBandClipPlanes() // NONMATCHING: temporary plane constructors remain out of line
{




	float c_left = StP_glide.projDX + (float)0 * StP_glide.projFactorX;
	float c_top = StP_glide.projDY + (float)0 * StP_glide.projFactorY;
	float c_right = StP_glide.projDX + (float)4095 * StP_glide.projFactorX;
	float c_bottom = StP_glide.projDY + (float)4095 * StP_glide.projFactorY;

	TVector zero;
	zero.Set(0, 0, 0);
	TVector corner[4];
	TPlane tmpPlanes[4];

	corner[0].Set(c_left, c_top, 1);
	corner[1].Set(c_left, c_bottom, 1);
	corner[2].Set(c_right, c_bottom, 1);
	corner[3].Set(c_right, c_top, 1);


	for (int i = 0; i < 4; ++i)
	{
		SetClipPlane(tmpPlanes[i], zero, corner[(i + 1) & 3], corner[i]);


		screenClip.tplane[8].fl32[i] = tmpPlanes[i].n.x;
		screenClip.tplane[9].fl32[i] = tmpPlanes[i].n.y;
		screenClip.tplane[10].fl32[i] = tmpPlanes[i].n.z;
		screenClip.tplane[11].fl32[i] = -tmpPlanes[i].d;
	}
}


void TFastClipPlanes::Set(const TPlane* pPlanes)
{
	tplane[0].fl32[0] = pPlanes[0].n.x;
	tplane[1].fl32[0] = pPlanes[0].n.y;
	tplane[2].fl32[0] = pPlanes[0].n.z;
	tplane[3].fl32[0] = -pPlanes[0].d;


	tplane[0].fl32[1] = pPlanes[1].n.x;
	tplane[1].fl32[1] = pPlanes[1].n.y;
	tplane[2].fl32[1] = pPlanes[1].n.z;
	tplane[3].fl32[1] = -pPlanes[1].d;


	tplane[0].fl32[2] = pPlanes[2].n.x;
	tplane[1].fl32[2] = pPlanes[2].n.y;
	tplane[2].fl32[2] = pPlanes[2].n.z;
	tplane[3].fl32[2] = -pPlanes[2].d;


	tplane[4].fl32[0] = pPlanes[3].n.x;
	tplane[5].fl32[0] = pPlanes[3].n.y;
	tplane[6].fl32[0] = pPlanes[3].n.z;
	tplane[7].fl32[0] = -pPlanes[3].d;


	tplane[4].fl32[1] = pPlanes[4].n.x;
	tplane[5].fl32[1] = pPlanes[4].n.y;
	tplane[6].fl32[1] = pPlanes[4].n.z;
	tplane[7].fl32[1] = -pPlanes[4].d;


	tplane[4].fl32[2] = pPlanes[5].n.x;
	tplane[5].fl32[2] = pPlanes[5].n.y;
	tplane[6].fl32[2] = pPlanes[5].n.z;
	tplane[7].fl32[2] = -pPlanes[5].d;
}
