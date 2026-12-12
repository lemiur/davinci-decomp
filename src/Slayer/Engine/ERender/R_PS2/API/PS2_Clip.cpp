#include "PS2_Clip.h"

TClipState gClipState;












unsigned int TFastClipPlanes::TestSphere(const TMatrix4& cameraMatrix, const TVector& center, float radius, bool) // NONMATCHING: VU0 clip test has an extra return branch and needs R18 review
{
	TVector localSpace;
	localSpace = cameraMatrix * center;

	qwd128 theRadius;
	unsigned int clip_flags;

	theRadius.fl32[3] = radius;






























	// The first six planes are transposed into two groups of three.

	const void *pCenter = &localSpace, *pRadius = &theRadius;
	asm
	{
		lqc2 vf9, 0(pCenter)
		lqc2 vf1, 0(this)
		lqc2 vf2, 16(this)
		lqc2 vf3, 32(this)
		lqc2 vf4, 48(this)
		lqc2 vf5, 64(this)
		lqc2 vf6, 80(this)
		lqc2 vf7, 96(this)
		lqc2 vf8, 112(this)
		lqc2 vf12, 0(pRadius)
		vmulax.xyz ACC, vf1, vf9x
		vmadday.xyz ACC, vf2, vf9y
		vmaddaz.xyz ACC, vf3, vf9z
		vmaddw.xyz vf10, vf4, vf0w
		vmulax.xyz ACC, vf5, vf9x
		vmadday.xyz ACC, vf6, vf9y
		vmaddaz.xyz ACC, vf7, vf9z
		vmaddw.xyz vf11, vf8, vf0w
		vclipw.xyz vf10, vf12w
		lqc2 vf1, 128(this)
		lqc2 vf2, 144(this)
		vclipw.xyz vf11, vf12w
		lqc2 vf3, 160(this)
		lqc2 vf4, 176(this)
		vmulax.xyzw ACC, vf1, vf9x
		vmadday.xyzw ACC, vf2, vf9y
		vnop
		cfc2 clip_flags, vi18
	}



	if (clip_flags & 0xaaa) return 1;
	if ((clip_flags & 0x555) == 0x555) return 0;
	return 2;

















































}









































































































































































// UNWRITTEN: unsigned int TIF_Render_Implement::View_GetStatusBoundingBox(const TBoundBox& boundBox)
// {


































































































































// }

















// UNWRITTEN: unsigned int TIF_Render_Implement::View_GetStatusSphere(const TVector& center, float radius, bool guardBandTest)
// {

// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_ProcessSphereList(unsigned char* dOutputStatus, const TSimpleSphere* dSphere, int nSphere)
// {
//   TSimpleSphere* pCurrent;
//   int i;




























// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_ProcessSphereList(TRSphere* dSphere, int nSphere)
// {
//   TRSphere* pCurrent;
//   int i;






























// }












































































































// UNWRITTEN: TVertex** ExecClip(int& nVertexCount, TVertex** pSrc, int size, unsigned int clipFlags)
// {
//   TPlane* pClipPlane;
//   unsigned int bit;
//   int bufferSource;
//   TVertex** pDst;
//   float distance1;
//   int nDstVertex;
//   TVertex* pVertex1;
//   int i;
//   TVertex* pVertex2;
//   float distance2;
//   TVertex* pWrite;
//   float t;
//   int j;
//   TVertex* pWrite;
//   float t;
//   int j;































































// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_ProjectAndClip(float& nearestZ, TRectangle& outputRect, TArray<TVector2>* dOutputScreen, TArray<TVector>* dOutputCamera, const TArray<TVector>& dInput, const TRectangle* pInScreenBoundRect, bool ignoreNearAndFar)
// {
//   int nVertex;
//   int iStart;
//   unsigned char clipOr;
//   unsigned char clipAnd;
//   int i;
//   TVector& vector;
//   unsigned char flags;
//   unsigned char bit;
//   TPlane* pPlane;
//   int j;
//   TVertex* pPtr[128];
//   int i;
//   TVertex** pResult;
//   int i;
//   int i;
//   int i;
//   float w;
//   TVector2 myBoundRect[2];
//   int i;
//   TVector2 cmp;
//   int minX;
//   int minY;
//   int maxX;
//   int maxY;
//   int i;
//   int i;
//   int i;
//   TVector dTransform[128];
//   TVector2 dScreen[128];
//   TVector dTemp[128];
//   unsigned char dClip[128];
//   signed char @16076;
//   signed char @16071;
//   signed char @16066;


































































































// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_Project(TVector2& screen, const TVector& local)
// {
//   TVector test;
//   int i;
//   float w;








// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_UnProject(TVector& world, const TVector2& screen, bool clipNearDepth, float depth)
// {
//   TVector test;
//   TMatrix4* cameraM;













// }


// UNWRITTEN: unsigned char TIF_Render_Implement::View_SetCustomClipPlane(int idx, const TPlane* pPlane)
// {
//   TPlane usePlane;
//   TVector v1Source;
//   TVector v2Source;
//   TVector v1Dst;
//   TVector v2Dst;
//   int i;
//   int i;






































// }
