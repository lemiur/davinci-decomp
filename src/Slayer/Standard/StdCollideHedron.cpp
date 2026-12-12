// flags: -inline auto,level=8,bottomup
#include "StdCollide.h"
#include "StdDynArray.h"
#include "stdMemory.h"
class TCollisionCache // Scratchpad views used during clipping and swept box tests.
{
public:
	TVector* m_cache[2];
	TVector m_tmp;
	unsigned char m_faceIndex[24][4];
	TVector* m_pBoundVec;
	TVector m_boundVec[16];
	union { unsigned char bytes[16]; unsigned int words[4]; unsigned long pairs[2]; } m_edgeTest[2];
	union
	{
		unsigned long m_edgeTestMasks[2];
		u_long128 m_edgeTestMask;
	};
	TPlane m_tmpPlane;
	unsigned char m_dRejectEdge[12][2];
	int m_dataCnt;
	TVector m_data[256];
	unsigned char m_genericData;
};
// Expand calls SetAllocLength even though Term uses it directly.
// StdCollideHedron.cpp -- swept box faces and convex clipping
// The second set of box corners follows the first in scratchpad. These count names are inferred.
enum { BOX_CORNERS = 8, BOX_FACES = 6, BOX_EDGES = 12 };







static signed char s_faceIndex[BOX_FACES][4] =
{
	{0,1,3,2}, {1,5,7,3}, {5,4,6,7},
	{4,0,2,6}, {2,3,7,6}, {4,5,1,0}
};
static signed char s_edgeIndex[BOX_EDGES][2] =
{
	{0,1}, {1,5}, {4,5}, {0,4}, {2,3}, {3,7},
	{6,7}, {2,6}, {0,2}, {1,3}, {5,7}, {4,6}
};
static unsigned char s_dRejectEdge[BOX_EDGES][2] =
{
	{0,2}, {4,6}, {0,4}, {2,6}, {0,1}, {2,3},
	{6,7}, {4,5}, {1,3}, {5,7}, {3,7}, {1,5}
};
// A joint edge keeps the indices of its endpoints and adjacent faces.
class TPartialHedronJointEdge
{
public:
	union { unsigned char iFace[4]; unsigned int iFaces; };
	union { unsigned char iVector[2]; unsigned short iVectors; };
	unsigned char iNumFaces;
};

#pragma cpp_extensions on
class TPartialHedronEdge
{
public:
	union
	{
		struct { unsigned char iVector1, iVector2; };
		unsigned short iVectors;
	};
};
#pragma cpp_extensions reset
// A face holds its clipping edges inline. The plane starts on a quadword boundary.
class TPartialHedronFace
{
public:
	TPartialHedronEdge dEdge[64];
	TPlane plane __attribute__((aligned(16)));
	int nEdge;
	float sortKey;
	int surfaceLookup;
	void RemoveEdge(int i)
	{
		nEdge--;
		for (; i < nEdge; i++) dEdge[i] = dEdge[i + 1];
	}
};
class TEdgeCalc
{
public:
	union
	{
		unsigned char m_edges[4][2];
		unsigned long m_all4Edges;
	};
	unsigned char m_vtxIndices[3];
};
// Precomputed box vertex and plane selections.
class TPlaneCalc
{
public:
	unsigned char m_numVerts;
	unsigned char m_boxIndices[7];
	unsigned char m_numPlanes;
	TEdgeCalc m_plane[3];






	TPlaneCalc();
};
// TPlaneCalc::TPlaneCalc
TPlaneCalc::TPlaneCalc()
	: m_numVerts(0), m_numPlanes(0)
{
}



static bool s_ignoreMotion;
static bool s_testWithin;
static TPlane s_dDynamicPlaneList[6];
// The face pointer list indexes storage owned by dAllocateFace.
class TPartialHedron
{
public:
	TArray<TVector> dVector;
	TArray<TPartialHedronJointEdge> dJointEdge;
	TArray<unsigned char> dVectorUsed;
	TPartialHedronFace* dAllocateFace;
	int nAllocateFace;
	int totalAllocateFace;
	TPartialHedronFace* dFace[256];
	int nFace;
	explicit TPartialHedron(int nFaces);
	~TPartialHedron() { delete[] dAllocateFace; }
	void Clear()
	{
		dVector.Clear();
		nFace = 0;
		dVectorUsed.Clear();
		dJointEdge.Clear();
		nAllocateFace = 0;
	}
	// AddFace
	void AddFace()
	{
		TPartialHedronFace* face = &dAllocateFace[nAllocateFace++];
		face->nEdge = 0;
		face->surfaceLookup = -1;
		dFace[nFace++] = face;
	}
	static bool TestOverlap(TCollision*, const TBspPolyhedron*, const TPlane*, const TPlane*, const TVector&);
	void RemoveFace(int i) { nFace--; for (; i < nFace; i++) dFace[i] = dFace[i + 1]; }
	static void Construct(TPartialHedron*, TPartialHedron*, const TVector&, float, float, const TVector&, TPlane*);
	static bool Construct(TPartialHedron*, const TBspPolyhedron*, const TPlane*, const TPartialHedron*, const TVector&);
	static void Construct1(unsigned int, TPartialHedron*, const TVector&, float, float, const TVector&);
	static void Construct2(unsigned int, TPartialHedron*, const TVector&, float, float, const TVector&);
	static void Construct3(unsigned int, TPartialHedron*, const TVector&, float, float, const TVector&);
	static void ConstructFaceSet(TPartialHedron*, const TVector&, float, float, unsigned int, TPlane*);
	static void ConstructParameterized(TPartialHedron*, unsigned char (*)[4], int);
	static void ConstructUniversalFaceListAve(TPartialHedron*, const TVector&, float, float, const TVector&, TVector&);
	static void NarrowStaticFaceCandidates(const TArray<TVector>&, const TPartialHedron*, const TVector&, short*, int&);
	static void ConstructInitialJointEdgeList(TArray<TPartialHedronJointEdge>&, TArray<TVector>&, const TPartialHedron*);
	static void BisectJointEdgeList(TArray<TPartialHedronJointEdge>&, TArray<TVector>&, const TPlane&);
	static bool ComputeFinalCollisionData(TCollision*, TArray<TPartialHedronJointEdge>&, TArray<TVector>&, const TPartialHedron*, const TPartialHedron*, const TVector&, const TPlane*);
};
static int s_nJointBisectPlane;
void ConstructParameterizedSimple(TPartialHedron*, unsigned char (*)[4], int);
static TPlane s_dJointBisectPlane[3];
static unsigned char s_rejectEdgeLookup[48];
static unsigned char s_planeIndexLookup[48];
static TPlaneCalc s_planeLookup[27];
static unsigned char s_boxFaceIndex[6][4] =
{
	{0,1,3,2}, {1,5,7,3}, {5,4,6,7},
	{4,0,2,6}, {2,3,7,6}, {4,5,1,0}
};
// PreCacheExpensiveHedronGubbins -- Cache the starting and ending box faces and the side swept by each edge in scratchpad.
void PreCacheExpensiveHedronGubbins()
{
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);


	unsigned int* pSrcFaceList = reinterpret_cast<unsigned int*>(s_faceIndex);
	unsigned int* pDestFaceList = reinterpret_cast<unsigned int*>(cacheData.m_faceIndex);

	for (int i = 0; i < BOX_FACES; i++)
	{
		unsigned int faceData = *pSrcFaceList;


		pDestFaceList[0] = faceData;
		pDestFaceList[BOX_FACES] = faceData;
		signed char* pFaceDest = reinterpret_cast<signed char*>(pDestFaceList + BOX_FACES);
		pFaceDest[0] += BOX_CORNERS;
		pFaceDest[1] += BOX_CORNERS;
		pFaceDest[2] += BOX_CORNERS;
		pFaceDest[3] += BOX_CORNERS;

		pSrcFaceList++;
		pDestFaceList++;
	}

	for (int i = 0; i < BOX_EDGES; i++)
	{
		int edge0 = s_edgeIndex[i][0];
		int edge1 = s_edgeIndex[i][1];
		unsigned char* pData = cacheData.m_faceIndex[i + 2 * BOX_FACES];

		pData[0] = edge0;
		pData[1] = edge1;
		pData[2] = edge1 + BOX_CORNERS;
		pData[3] = edge0 + BOX_CORNERS;
	}


	unsigned long* pRejectSrc = reinterpret_cast<unsigned long*>(s_dRejectEdge);
	unsigned long* pRejectDest = reinterpret_cast<unsigned long*>(cacheData.m_dRejectEdge);
	int lwCnt = sizeof(s_dRejectEdge) / sizeof(unsigned long);

	while (lwCnt--)
	{
		*pRejectDest++ = *pRejectSrc++;
	}
}













static bool s_initialized;
static TVector s_motion;
static TVector s_startPos;
static float s_height;
static TPartialHedron* s_hedronCylinder;
static TPartialHedron* s_hedronMotionFaces;
static TPartialHedron* s_hedronStatic;
static TArray<TVector> s_dVectorList;
static TArray<TPartialHedronJointEdge> s_dJointEdgeList;
static TArray<TVector> s_dVectorList2;
static TArray<unsigned char> s_dTempIndex;
static TArray<unsigned char> s_dTempOutIndex;

void StdCollide_HedronCylinder_Init();
























bool StdOverlap_HedronOBB(TCollision* pDstCollision, const TBspPolyhedron* hedron, const TPlane* pPlaneList, const TPlane* pOBBPlanes) // NONMATCHING: array append and VU0 operations
{
	const TVectorP* dVector = hedron->Vectors();
	const TBspFace* dFace = hedron->Faces();

	short dInsideFace[256];
	int nInsideFace = 0;

	TVector averagedPoint(0, 0, 0);
	int averagedPointCount = 0;
	TVector averagedNormal(0, 0, 0);
	float eval[256];
	signed char sign[256];


	for (int i = 0; i < hedron->nFace; i++)
	{
		const TBspFace* pFace = &dFace[i];
		const unsigned char* pFaceIndex = hedron->Indices() + pFace->offsetToVectorList;
		const TPlane& facePlane = pPlaneList[pFace->iPlane];

		s_dVectorList.Clear();

		for (int j = 0; j < pFace->nVector; j++)
			s_dVectorList.Add(TVector(dVector[pFaceIndex[j]]));

		for (int j = 0; j < 6; j++)
		{
			const TPlane& cutPlane = pOBBPlanes[j];

			bool anyOnBack = false;
			for (int k = 0; k < s_dVectorList.Length(); k++)
			{
				eval[k] = cutPlane * s_dVectorList[k];
				if (eval[k] < -0.02f)
				{
					sign[k] = -1;
					anyOnBack = true;
				}
				else if (eval[k] > 0.02f)
					sign[k] = 1;
				else
					sign[k] = 0;
			}
			if (!anyOnBack)
			{
				s_dVectorList.Clear();
				break;
			}

			int nVector = s_dVectorList.Length();

			eval[nVector] = eval[0];
			sign[nVector] = sign[0];
			s_dVectorList.Add(s_dVectorList[0]);

			for (int k = 0; k < nVector; k++)
			{
				if (sign[k] * sign[k + 1] == -1)
				{
					float t = eval[k] / (eval[k] - eval[k + 1]);
					s_dVectorList2.Add(s_dVectorList[k] + (s_dVectorList[k + 1] - s_dVectorList[k]) * t);
				}
				if (sign[k + 1] <= 0)
					s_dVectorList2.Add(s_dVectorList[k + 1]);
			}





















			s_dVectorList.Clear();
			for (int k = 0; k < s_dVectorList2.Length(); k++)
				s_dVectorList.Add(s_dVectorList2[k]);
			s_dVectorList2.Clear();
			if (!s_dVectorList.Length())
				break;
		}

		if (s_dVectorList.Length())
		{
			dInsideFace[nInsideFace++] = i;
			for (int j = 0; j < s_dVectorList.Length(); j++)
			{
				averagedPoint = averagedPoint + s_dVectorList[j];
				averagedPointCount++;
			}
			averagedNormal = averagedNormal + facePlane.n;
		}
	}







































	if (!averagedPointCount)
		return false;

	pDstCollision->t = 0.0f;
	pDstCollision->point = averagedPoint * (1.0f / averagedPointCount);
	pDstCollision->normal = Normal(averagedNormal);
	pDstCollision->surfaceId = dFace[dInsideFace[0]].surfaceLookup;
	pDstCollision->hedron = hedron;
	pDstCollision->detected = true;
	return true;
}


















































































































































































bool TPartialHedron::TestOverlap(TCollision* pDstCollision, const TBspPolyhedron* hedron, const TPlane* pPlaneList, const TPlane* dCylinderPlanes, const TVector& motion) // NONMATCHING: VU0 polygon clipping and normal accumulation
{
















































































































































































	const TVectorP* dVector = hedron->Vectors();
	const TBspFace* dFace = hedron->Faces();
	const TBspFace* pFace = dFace;
	short dInsideFace[256];



	TCollisionCache& cacheBuffer = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	int nInsideFace = 0;
	int averagedPointCount = 0;
	int faceCnt = hedron->nFace;
	cacheBuffer.m_cache[0] = cacheBuffer.m_data;
	cacheBuffer.m_cache[1] = cacheBuffer.m_data + 50;
	int faceIndex = 0;
	const unsigned char* pHedronFaces = hedron->Indices();
	TVector averagedPoint(0, 0, 0), averagedNormal(0, 0, 0);
	while (faceCnt--)
	{
		const unsigned char* pFaceIndex = pHedronFaces + pFace->offsetToVectorList;
		int buffIndex = 0;
		TVector* pVecDest = cacheBuffer.m_cache[buffIndex];
		const TPlane* pCylPlane = dCylinderPlanes;

		if (!s_ignoreMotion)
		{
			float dp3 = Dot(pPlaneList[pFace->iPlane].n, motion);
			if (dp3 >= 0.0f)
			{
				pFace++;
				faceIndex++;
				continue;
			}
		}

		int numVertsInList = pFace->nVector;
		for (int vecIndex = 0; vecIndex < numVertsInList; vecIndex++)
		{
			const TVectorP* pSrcVertex = &dVector[pFaceIndex[vecIndex]];
			*pVecDest++ = *pSrcVertex;
		}



















		for (int j = 0; j < 6; j++, pCylPlane++)
		{
			bool anyOnBack = false;

			int nextBuffer = 1 - buffIndex;
			const TVector* pSrcVec = cacheBuffer.m_cache[buffIndex];
			const TVector* pSrcVecEnd = pSrcVec + numVertsInList;
			TVector* pDestVec = cacheBuffer.m_cache[nextBuffer];
			const TVector* previous = pSrcVecEnd - 1;
			float fPlaneProduct1 = *pCylPlane * *previous;
			int planeSign1 = fPlaneProduct1 < -0.02f ? 1 : (fPlaneProduct1 > 0.02f ? 2 : 0);
			int allSigns = planeSign1;


























































			while (pSrcVec != pSrcVecEnd)
			{
				float fPlaneProduct2 = *pCylPlane * *pSrcVec;
				float t = fPlaneProduct1 / (fPlaneProduct1 - fPlaneProduct2);
				int planeSign2 = fPlaneProduct2 < -0.02f ? 1 : (fPlaneProduct2 > 0.02f ? 2 : 0);
				allSigns |= planeSign2;
				if ((planeSign1 | planeSign2) == 3)
					*pDestVec++ = *previous + (*pSrcVec - *previous) * t;
				if (planeSign2 != 2)
					*pDestVec++ = *pSrcVec;
				previous = pSrcVec++;
				planeSign1 = planeSign2;
				fPlaneProduct1 = fPlaneProduct2;
			}











































			numVertsInList = pDestVec - cacheBuffer.m_cache[nextBuffer];
			anyOnBack = (allSigns & 1) != 0;
			if (!anyOnBack || !numVertsInList)
			{
				numVertsInList = 0;
				break;
			}
			buffIndex = nextBuffer;
		}


		if (numVertsInList)
		{
			dInsideFace[nInsideFace++] = faceIndex;
			const TVector* pSrcVec = cacheBuffer.m_cache[buffIndex];

			for (int j = 0; j < numVertsInList; j++)
				averagedPoint = averagedPoint + pSrcVec[j];
			averagedPointCount += numVertsInList;
			averagedNormal = averagedNormal + pPlaneList[pFace->iPlane].n;
		}

		pFace++;
		faceIndex++;
	}








	if (!averagedPointCount)
	{
		if (s_testWithin)
		{
			TVector pt1 = s_startPos;
			TVector pt2 = s_startPos + TVector(0, s_height, 0);
			const unsigned short* dPlaneIdx = hedron->Planes();
			bool entirelyWithin = true;
			for (int i = 0; i < hedron->nPlane; i++)
			{
				const TPlane& plane = pPlaneList[dPlaneIdx[i]];
				if (plane * pt1 > 0.02f || plane * pt2 > 0.02f)
				{
					entirelyWithin = false;
					break;
				}
			}









			if (entirelyWithin)
			{
				pDstCollision->t = 0.0f;
				pDstCollision->point = (pt1 + pt2) * 0.5f;
				pDstCollision->normal = TVector(0, 0, 0) - Normal(s_motion);
				pDstCollision->surfaceId = 0;
				pDstCollision->hedron = hedron;
				pDstCollision->detected = true;
				return true;
			}
		}
		return false;
	}

















	pDstCollision->t = 0.0f;
	pDstCollision->point = averagedPoint * (1.0f / averagedPointCount);
	averagedNormal.Normalize();
	pDstCollision->normal = averagedNormal;
	pDstCollision->surfaceId = dFace[dInsideFace[0]].surfaceLookup;
	pDstCollision->hedron = hedron;
	pDstCollision->detected = true;







	return true;
}

















































































































































































































































// ConstructBoundsShape -- Build eight corners from the cylinder base, radius and height in scratchpad.
void ConstructBoundsShape(const TVector& cylinderCenter, float cylinderRadius, float cylinderHeight)
{
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	TVector* pBVec = cacheData.m_boundVec;
	TVector* pCorner = cacheData.m_data;


	float corner0_x = cylinderCenter.x - cylinderRadius;
	float corner0_y = cylinderCenter.y;
	float corner0_z = cylinderCenter.z - cylinderRadius;

	float corner1_x = cylinderCenter.x + cylinderRadius;
	float corner1_y = cylinderCenter.y + cylinderHeight;
	float corner1_z = cylinderCenter.z + cylinderRadius;

	pCorner[0].Set(corner0_x, corner0_y, corner0_z);
	pCorner[1].Set(corner1_x, corner1_y, corner1_z);


	pBVec[0] = pCorner[0];
	pBVec[7] = pCorner[1];

	pBVec[1].Set(corner0_x, corner0_y, corner1_z);
	pBVec[2].Set(corner1_x, corner0_y, corner0_z);
	pBVec[3].Set(corner1_x, corner0_y, corner1_z);
	pBVec[4].Set(corner0_x, corner1_y, corner0_z);
	pBVec[5].Set(corner0_x, corner1_y, corner1_z);
	pBVec[6].Set(corner1_x, corner1_y, corner0_z);
	cacheData.m_pBoundVec = pBVec;

}




void TPartialHedron::Construct(TPartialHedron* pBound, TPartialHedron* pFaceSet, const TVector& cylinderCenter, float cylinderRadius, float cylinderHeight, const TVector& motion, TPlane* dFullDynamicPlaneList) // NONMATCHING: array reset and vector arithmetic expansion
{
	pBound->Clear();
	pFaceSet->Clear();

	unsigned int sign = 0;
	int axisMoving = 3;

	if (motion.x < 0.0f) sign |= 1;
	else if (motion.x > 0.0f) sign |= 2;
	else axisMoving--;

	if (motion.y < 0.0f) sign |= 4;
	else if (motion.y > 0.0f) sign |= 8;
	else axisMoving--;

	if (motion.z < 0.0f) sign |= 16;
	else if (motion.z > 0.0f) sign |= 32;
	else axisMoving--;


	ConstructBoundsShape(cylinderCenter, cylinderRadius, cylinderHeight);


	switch (axisMoving)
	{
	case 0:
		Construct1(0, pBound, cylinderCenter, cylinderRadius, cylinderHeight, TVector(0, 0, 0));
		break;
	case 1:
		Construct1(sign, pBound, cylinderCenter, cylinderRadius, cylinderHeight, motion);
		break;









	case 2:
		Construct2(sign, pBound, cylinderCenter, cylinderRadius, cylinderHeight, motion);
		break;
	case 3:
		Construct3(sign, pBound, cylinderCenter, cylinderRadius, cylinderHeight, motion);
		break;
	}


	ConstructFaceSet(pFaceSet, cylinderCenter, cylinderRadius, cylinderHeight, sign, dFullDynamicPlaneList);
}
// No debug names survive for the inline CutPlaneDistance and LoadCutPlane helpers.
// The clipping loop keeps the cutting plane in vf11. vf31 supplies the unit components.
inline float CutPlaneDistance(const TVector* vertex)
{
	int bits;
	float distance;
	asm
	{
		lqc2 vf5, 0(vertex)
		vmul.xyz vf6, vf5, vf11
		vsubaw.x ACC, vf0, vf11w
		vmaddax.x ACC, vf31, vf6x
		vmadday.x ACC, vf31, vf6y
		vmaddz.x vf7, vf31, vf6z
		qmfc2 bits, vf7
		mtc1 bits, distance
	}
	return distance;
}
// LoadCutPlane -- Keep the cutting plane in vf11 while the face loop tests its vertices.
inline void LoadCutPlane(const TPlane* plane)
{
	asm
	{
		vmaxw.xyzw vf31, vf0, vf0w
		lqc2 vf11, 0(plane)
	}
}


































































































int CutFaceFast(unsigned char* dOutput, const unsigned char* dInput, int nInput, TVector* dVector, int& nVectors) // NONMATCHING: VU0 retains consecutive vertices during clipping
{
	const TVector* v1Address = &dVector[dInput[nInput - 1]];
	int outCnt = 0;








	float poo1 = CutPlaneDistance(v1Address);





	int sign1 = poo1 < -0.02f ? 1 : (poo1 > 0.02f ? 2 : 0);


	int nVectorOut = nVectors;
	TVector* pWorkVec = dVector + nVectorOut;


	for (int i = 0; i < nInput; i++)
	{


		int idx2 = dInput[i];

		const TVector* v2Address = &dVector[idx2];











		float poo2 = CutPlaneDistance(v2Address);


		float t = poo1 / (poo1 - poo2);

		int sign2 = poo2 < -0.02f ? 1 : (poo2 > 0.02f ? 2 : 0);



		if ((sign1 | sign2) == 3)
		{












			*pWorkVec = *v1Address + (*v2Address - *v1Address) * t;


			dOutput[outCnt++] = nVectorOut++;

			pWorkVec++;
		}


		if (sign2 != 2)
		{
			dOutput[outCnt++] = idx2;
		}


		poo1 = poo2;
		sign1 = sign2;
		v1Address = v2Address;
	}

	nVectors = nVectorOut;


	if (outCnt < 3)
		return 0;

	return outCnt;


}




















bool TPartialHedron::Construct(TPartialHedron* pDst, const TBspPolyhedron* pHedron, const TPlane* dPlane, const TPartialHedron* pBound, const TVector& motion) // NONMATCHING: VU0 retains motion and face planes across clipping calls
{























































































































































































































































	TCollisionCache& cacheBuffer = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	const TBspFace* pFace = pHedron->Faces();
	const TVectorP* dVector = pHedron->Vectors();


	int vecCnt = pHedron->nVector;
	int nVectors = vecCnt;
	TVector* pWorkVec = cacheBuffer.m_data;


	while (vecCnt--)
	{
		*pWorkVec++ = *dVector++;
	}








	const unsigned char* pVecIndex = pHedron->Indices();

	int faceCnt = pHedron->nFace;


	while (faceCnt--)
	{
		const TPlane& plane = dPlane[pFace->iPlane];











		float dotTest = Dot(plane.n, motion);

		if (dotTest < 0.0f)
		{
			unsigned char* pBaseAddress = &cacheBuffer.m_genericData;
			LoadCutPlane(&pBound->dFace[0]->plane);

			int outIndexCnt = CutFaceFast(pBaseAddress, pVecIndex + pFace->offsetToVectorList, pFace->nVector, cacheBuffer.m_data, nVectors);

			if (outIndexCnt)
			{


				int boundFaceCnt = pBound->nFace - 1;
				TPartialHedronFace* const* ppCutFace = pBound->dFace + 1;
				unsigned char* indexBuffers[2] = {pBaseAddress, pBaseAddress + 64};
				int indexBuffer = 0;

				while (boundFaceCnt--)
				{

					int nextBuffer = (indexBuffer + 1) & 1;

					LoadCutPlane(&(*ppCutFace)->plane);


					outIndexCnt = CutFaceFast(indexBuffers[nextBuffer], indexBuffers[indexBuffer], outIndexCnt, cacheBuffer.m_data, nVectors);
					indexBuffer = nextBuffer;


					if (!outIndexCnt)
						break;


					ppCutFace++;
				}


				if (outIndexCnt)
				{
					pDst->AddFace();
					TPartialHedronFace* face = pDst->dFace[pDst->nFace - 1];
					face->surfaceLookup = pFace->surfaceLookup;
					face->plane = plane;

					unsigned char* dIndex = indexBuffers[indexBuffer];
					unsigned char* pIndex = dIndex;
					TPartialHedronEdge* pEdge = face->dEdge;
					face->nEdge = outIndexCnt;
					int nEdge = outIndexCnt - 1;
					unsigned char prevIndex = *pIndex;
					while (nEdge--)
					{
						pEdge->iVector1 = prevIndex;
						prevIndex = *++pIndex;
						pEdge->iVector2 = prevIndex;
						pEdge++;
					}
					pEdge->iVector1 = prevIndex;
					pEdge->iVector2 = *dIndex;
				}
			}
		}
		pFace++;
	}


















	cacheBuffer.m_dataCnt = nVectors;

	return pDst->nFace > 0;


}














void TPartialHedron::NarrowStaticFaceCandidates(const TArray<TVector>& dHedronVectors, const TPartialHedron* pStatic, const TVector& motionToCollision, short* pFaceIndices, int& nFaceIndices) // NONMATCHING: needs VU0 vector addition and Dot
{
	for (int i = 0; i < nFaceIndices; i++)
	{
		const TPlane& plane = pStatic->dFace[pFaceIndices[i]]->plane;

		bool zero[3];
		zero[0] = MAbs(plane.n.x) < 0.001f;
		zero[1] = MAbs(plane.n.y) < 0.001f;
		zero[2] = MAbs(plane.n.z) < 0.001f;

		if (zero[0] || zero[1] || zero[2])
		{

			int k;
			for (k = 0; k < dHedronVectors.Length(); k++)
			{
				float dist = plane * (dHedronVectors[k] + motionToCollision);
				if (dist < -0.02f)
					break;
			}
			if (k == dHedronVectors.Length())
			{

				pFaceIndices[0] = pFaceIndices[i];
				nFaceIndices = 1;
				break;
			}
		}
	}
}

bool TPartialHedron::ComputeFinalCollisionData(TCollision* pDstCollision, TArray<TPartialHedronJointEdge>& dJointEdge, TArray<TVector>&, const TPartialHedron* pFaceSet, const TPartialHedron* pStatic, const TVector& motionVector, const TPlane* dFullDynamicHedronPlanes) // NONMATCHING: needs VU0 dot products, normal selection and division
{









	unsigned char dVectorInUse[600];
	TCollisionCache& cacheBuffer = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);

	TVector* pVecList = cacheBuffer.m_data;
	int vecListLength = cacheBuffer.m_dataCnt;


	MemSet(dVectorInUse, 0, vecListLength);

	for (int i = 0; i < dJointEdge.Length(); i++)
	{
		dVectorInUse[dJointEdge[i].iVector[0]]++;
		dVectorInUse[dJointEdge[i].iVector[1]]++;
	}





	float approximateBestT = 1.0e38f;
	int nGroupBest = 0;
	int dGroupBest[256];


	for (int i = 0; i < vecListLength; i++)
	{
		if (!dVectorInUse[i])
			continue;
		TVector p1 = pVecList[i];
		TVector p2 = p1 - motionVector;

		float bestT = -1.0e38f;

		for (int j = 0; j < pFaceSet->nFace; j++)
		{
			const TPlane& plane = pFaceSet->dFace[j]->plane;

			float distance2 = plane * p2;
			if (distance2 > 0.0f)
			{
				bestT = -1.0e38f;
				break;
			}

			float distance1 = plane * p1;


			if (distance2 <= distance1)
			{


				float t = distance1 / (distance1 - distance2);
				if (t > bestT)
					bestT = t;
			}
		}

		if (bestT == -1.0e38f)
			continue;
		if (bestT < approximateBestT - 0.01f)
		{
			approximateBestT = bestT;
			dGroupBest[0] = i;
			nGroupBest = 1;
		}
		else if (bestT < approximateBestT + 0.01f)
		{
			if (bestT < approximateBestT)
				approximateBestT = bestT;
			dGroupBest[nGroupBest++] = i;
		}
	}









	float collisionDistance = approximateBestT * MSqrt(motionVector.LengthSquared());

	if (approximateBestT > 1.0f || approximateBestT >= pDstCollision->t || collisionDistance <= -2.0f)
		return false;




	pDstCollision->detected = true;
	pDstCollision->t = approximateBestT;
	if (approximateBestT < 0.0f)
		pDstCollision->t = 0.0f;

	pDstCollision->point.Zero();
	for (int i = 0; i < nGroupBest; i++)
		pDstCollision->point = pDstCollision->point + pVecList[dGroupBest[i]];
	pDstCollision->point *= 1.0f / nGroupBest;


	int nStaticFaceInCollision = 0;
	short dStaticFaceInCollision[64];
	unsigned char dStaticFaceHit[256];

	MemSet(dStaticFaceHit, 0, pStatic->nFace);


	for (int i = 0; i < nGroupBest; i++)
		dVectorInUse[dGroupBest[i]] = 255;

	for (int i = 0; i < dJointEdge.Length(); i++)
	{
		TPartialHedronJointEdge& edge = dJointEdge[i];
		if (dVectorInUse[edge.iVector[0]] != 255 && dVectorInUse[edge.iVector[1]] != 255)
			continue;

		unsigned char iNumFaces = edge.iNumFaces;
		for (int j = 0; j < iNumFaces; j++)
		{
			unsigned char faceIndex = edge.iFace[j];
			if (!dStaticFaceHit[faceIndex])
			{
				dStaticFaceHit[faceIndex] = true;
				dStaticFaceInCollision[nStaticFaceInCollision++] = faceIndex;
			}
		}
	}

	if (nStaticFaceInCollision > 1)
		NarrowStaticFaceCandidates(pFaceSet->dVector, pStatic, motionVector * -approximateBestT, dStaticFaceInCollision, nStaticFaceInCollision);








	if (nStaticFaceInCollision == 1)
	{

		pDstCollision->surfaceId = pStatic->dFace[dStaticFaceInCollision[0]]->surfaceLookup;
		pDstCollision->normal = pStatic->dFace[dStaticFaceInCollision[0]]->plane.n;
	}
	else
	{
		float minDot = 1.0e38f;
		int minValue = -1;
		for (int i = 0; i < nStaticFaceInCollision; i++)
		{
			float eval = Dot(motionVector, pStatic->dFace[dStaticFaceInCollision[i]]->plane.n);
			if (eval < minDot)
			{
				minDot = eval;
				minValue = dStaticFaceInCollision[i];
			}
		}
		pDstCollision->surfaceId = pStatic->dFace[minValue]->surfaceLookup;
		pDstCollision->normal = pStatic->dFace[minValue]->plane.n;
	}












	float bestVal = -1.0e38f;
	int bestVectorIdx = -1;
	for (int i = 0; i < nGroupBest; i++)
	{
		float dot = Dot(pVecList[dGroupBest[i]], motionVector);
		if (dot > bestVal)
		{
			bestVal = dot;
			bestVectorIdx = dGroupBest[i];
		}
	}

	int dPlaneList[6];
	int nPlaneCount = 0;

	TVector pointDelta = motionVector * -approximateBestT;
	TVector testPoint = pVecList[bestVectorIdx] + pointDelta;
	float epsilon = 0.02f;

	while (!nPlaneCount)
	{
		for (int i = 0; i < 6; i++)
		{
			const TPlane& plane = dFullDynamicHedronPlanes[i];
			float eval = plane * testPoint;
			if (eval >= -epsilon && eval <= 0.25f + epsilon && Dot(plane.n, motionVector) >= 0.0f)
				dPlaneList[nPlaneCount++] = i; // QUIRK: the plane indices are stored but never read.
		}
		epsilon *= 2.0f;
	}























































	return true;



}


void TPartialHedron::ConstructInitialJointEdgeList(TArray<TPartialHedronJointEdge>& dJointEdge, TArray<TVector>&, const TPartialHedron* pHedron) // NONMATCHING: packed edge comparison and halfword reload
{
	dJointEdge.Clear();




























































	int faceCnt = pHedron->nFace;
	TPartialHedronFace* const* ppFace = pHedron->dFace;
	int faceIndex = 0;

	while (faceCnt--)
	{
		const TPartialHedronFace* pFace = *ppFace;
		int edgeCnt = pFace->nEdge;
		const TPartialHedronEdge* pEdge = pFace->dEdge;


		while (edgeCnt--)
		{
			unsigned char idx1 = pEdge->iVector1;
			unsigned char idx2 = pEdge->iVector2;
			union
			{
				unsigned char iVector[2];
				unsigned short iVectors;
			};

			if (idx1 < idx2)
			{
				iVector[0] = idx1;
				iVector[1] = idx2;
			}
			else
			{
				iVector[1] = idx1;
				iVector[0] = idx2;
			}

			bool found = false;
			for (int k = 0; k < dJointEdge.Length(); k++)
			{


				if (dJointEdge[k].iVectors == iVectors)
				{

					unsigned char& newFace = dJointEdge[k].iFace[dJointEdge[k].iNumFaces++];



					newFace = faceIndex;
					found = true;

					break;
				}
			}
			if (!found)
			{

				TPartialHedronJointEdge edge;
				edge.iVectors = iVectors;
				edge.iNumFaces = 1;
				edge.iFace[0] = faceIndex;
				edge.iFace[1] = 255;
				edge.iFace[2] = 255;
				edge.iFace[3] = 255;

				dJointEdge.Add(edge);
			}

			pEdge++;
		}

		ppFace++;
		faceIndex++;
	}
}








void TPartialHedron::BisectJointEdgeList(TArray<TPartialHedronJointEdge>& dJointEdge, TArray<TVector>&, const TPlane& plane) // NONMATCHING: VU0 keeps the cutting plane resident
{
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	TVector* pVector = cacheData.m_data;
	int vecCnt = cacheData.m_dataCnt;
	TVector* pVectorNew = pVector + vecCnt;






	for (int i = dJointEdge.Length() - 1; i >= 0; i--)
	{








		const TVector& v1 = pVector[dJointEdge[i].iVector[0]];
		const TVector& v2 = pVector[dJointEdge[i].iVector[1]];


















		float planeDist1 = plane * v1;
		float planeDist2 = plane * v2;








		int sign1 = planeDist1 < -0.02f ? 1 : (planeDist1 > 0.02f ? 2 : 0);



		int sign2 = planeDist2 < -0.02f ? 1 : (planeDist2 > 0.02f ? 2 : 0);



		if ((sign1 | sign2) == 3)
		{














			float t = planeDist1 / (planeDist1 - planeDist2);















			*pVectorNew = v1 + (v2 - v1) * t;


			unsigned char idx = vecCnt++;











			dJointEdge[i].iVector[1] = idx;


			break; // QUIRK: the first crossing jumps directly to the final count store at 0040d494.
		}
	}


	cacheData.m_dataCnt = vecCnt;

}




void TPartialHedron::Construct1(unsigned int dAxisSign, TPartialHedron* pBound, const TVector&, float, float, const TVector& motion) // NONMATCHING: needs VU0 min/max on the two bounds
{
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);




	s_nJointBisectPlane = 0;

	if (dAxisSign)
	{































		TVector* pVec = cacheData.m_boundVec + 8;
		TVector* corner = cacheData.m_data;

		cacheData.m_pBoundVec = pVec;


		corner[0] = corner[0] + TVector(motion.x < 0 ? motion.x : 0, motion.y < 0 ? motion.y : 0, motion.z < 0 ? motion.z : 0);
		corner[1] = corner[1] + TVector(motion.x > 0 ? motion.x : 0, motion.y > 0 ? motion.y : 0, motion.z > 0 ? motion.z : 0);


		float corner0_x = corner[0].x;
		float corner0_y = corner[0].y;
		float corner0_z = corner[0].z;

		float corner1_x = corner[1].x;
		float corner1_y = corner[1].y;
		float corner1_z = corner[1].z;

		pVec[0].Set(corner0_x, corner0_y, corner0_z);
		pVec[1].Set(corner0_x, corner0_y, corner1_z);
		pVec[2].Set(corner1_x, corner0_y, corner0_z);
		pVec[3].Set(corner1_x, corner0_y, corner1_z);
		pVec[4].Set(corner0_x, corner1_y, corner0_z);
		pVec[5].Set(corner0_x, corner1_y, corner1_z);
		pVec[6].Set(corner1_x, corner1_y, corner0_z);
		pVec[7].Set(corner1_x, corner1_y, corner1_z);
	}










	ConstructParameterizedSimple(pBound, cacheData.m_faceIndex, 6);
}




void TPartialHedron::Construct2(unsigned int dAxisSign, TPartialHedron* pBound, const TVector& cylinderCenter, float cylinderRadius, float cylinderHeight, const TVector& motion) // NONMATCHING: packed masks and VU0 plane orientation
{
	TVector averagedCenter;










































































	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	unsigned char* pRejectEdge = cacheData.m_dRejectEdge[s_rejectEdgeLookup[dAxisSign]];
	TVector* pBoundVec = cacheData.m_pBoundVec;
	unsigned char edge0 = pRejectEdge[0];
	unsigned char edge1 = pRejectEdge[1];
	unsigned char edge0_15 = 15 - edge0;
	unsigned char edge1_15 = 15 - edge1;


	cacheData.m_edgeTest[0].bytes[0] = edge0;
	cacheData.m_edgeTest[0].bytes[1] = edge1;

	cacheData.m_edgeTest[0].bytes[2] = edge1_15;
	cacheData.m_edgeTest[0].bytes[3] = edge0_15;

	cacheData.m_edgeTest[0].bytes[4] = edge1;
	cacheData.m_edgeTest[0].bytes[5] = edge0;

	cacheData.m_edgeTest[0].bytes[6] = edge0_15;
	cacheData.m_edgeTest[0].bytes[7] = edge1_15;

	cacheData.m_edgeTestMasks[0] = ~0UL;


	cacheData.m_edgeTest[0].pairs[1] = cacheData.m_edgeTest[0].pairs[0];
	cacheData.m_edgeTestMasks[1] = cacheData.m_edgeTestMasks[0];

	ConstructUniversalFaceListAve(pBound, cylinderCenter, cylinderRadius, cylinderHeight, motion, averagedCenter);
































	s_nJointBisectPlane = 1;
	s_dJointBisectPlane[0].n = Normal(Cross(pBoundVec[edge0] - pBoundVec[edge1], motion));
	s_dJointBisectPlane[0].d = Dot(s_dJointBisectPlane[0].n, pBoundVec[edge0]);











	TVector parallelAxis;
	if (!(dAxisSign & 0x30))
		parallelAxis.Set(0, 0, 1);
	else if (!(dAxisSign & 0x0c))
		parallelAxis.Set(0, 1, 0);
	else
		parallelAxis.Set(1, 0, 0);

	TPartialHedronFace* dGroup1[6];
	TPartialHedronFace* dGroup2[6];
	int nGroup1 = 0;
	int nGroup2 = 0;
	for (int i = pBound->nFace - 1; i >= 0; i--)
	{
		float dot = Dot(pBound->dFace[i]->plane.n, parallelAxis);
		if (dot >= 0.99f)
			dGroup1[nGroup1++] = pBound->dFace[i];
		else if (dot <= -0.99f)
			dGroup2[nGroup2++] = pBound->dFace[i];
		else
			continue;
		pBound->RemoveFace(i);
	}

	unsigned char rejectCompare[4] = {edge0, edge1, edge0_15, edge1_15};

	for (int i = 0; i < 2; i++)
	{
		TPartialHedronFace** pPoly = i ? dGroup2 : dGroup1;
		for (int j = 0; j < 6; j++)
		{
			TPartialHedronFace* pCurrent = pPoly[j];
			for (int k = pCurrent->nEdge - 1; k >= 0; k--)
			{
				TPartialHedronEdge& edge = pCurrent->dEdge[k];
				bool reject = false;
				for (int l = 0; l < 4; l++)
				{
					if (edge.iVector1 == rejectCompare[l] || edge.iVector2 == rejectCompare[l])
					{
						reject = true;
						break;
					}
				}
				if (j == 0)
				{
					if (reject)
						pCurrent->RemoveEdge(k);
				}
				else if (!reject)
				{
					TPartialHedronFace* pFace = pPoly[0];
					pFace->dEdge[pFace->nEdge++] = edge;
				}
			}
		}

		TPartialHedronFace* pCurrent = pPoly[0];
		pBound->dFace[pBound->nFace++] = pCurrent;







		int dEdgeCompare[24];
		for (int j = 0; j < pCurrent->nEdge; j++)
		{
			int a = pCurrent->dEdge[j].iVector1;
			int b = pCurrent->dEdge[j].iVector2;
			dEdgeCompare[j] = a > b ? (a << 16) + b : (b << 16) + a;
		}

		for (int j = pCurrent->nEdge - 1; j >= 0; j--)
		{
			for (int k = 0; k < j; k++)
			{
				if (dEdgeCompare[j] == dEdgeCompare[k])
				{
					pCurrent->RemoveEdge(j);
					break;
				}
			}
		}
	}
}






































































































































































































void TPartialHedron::Construct3(unsigned int dAxisSign, TPartialHedron* pBound, const TVector& cylinderCenter, float cylinderRadius, float cylinderHeight, const TVector& motion) // NONMATCHING: packed edge mask and VU0 cross product
{
	TVector averagedCenter;
	static unsigned char s_dAssociate[8][4] =
	{
		{2,1,4,0}, {0,3,5,1}, {5,6,0,4}, {1,7,4,5},
		{3,0,6,2}, {1,2,7,3}, {4,7,2,6}, {5,3,6,7}
	};
	int lookup = 0;
	if ((dAxisSign & 3) == 2) lookup |= 4;
	if ((dAxisSign & 12) == 8) lookup |= 2;
	if ((dAxisSign & 48) == 32) lookup |= 1;





























































































	unsigned char* dAssociate = s_dAssociate[lookup];
	unsigned char vecIndex1 = dAssociate[3];
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	TVector* pBoundVec = cacheData.m_pBoundVec;


	cacheData.m_edgeTest[0].words[0] = 0;
	cacheData.m_edgeTest[0].words[1] = ~0u;
	cacheData.m_edgeTest[0].bytes[0] = vecIndex1;
	cacheData.m_edgeTest[0].bytes[2] = 15 - vecIndex1;

	cacheData.m_edgeTestMasks[0] = 0x00ff00ff;
	cacheData.m_edgeTest[0].pairs[1] = cacheData.m_edgeTest[0].pairs[0];

	cacheData.m_edgeTestMasks[1] = cacheData.m_edgeTestMasks[0];



	ConstructUniversalFaceListAve(pBound, cylinderCenter, cylinderRadius, cylinderHeight, motion, averagedCenter);































	s_nJointBisectPlane = 3;
	for (int i = 0; i < 3; i++)
	{
		unsigned char vecIndex2 = dAssociate[i];

		s_dJointBisectPlane[i].n = Normal(Cross(pBoundVec[vecIndex1] - pBoundVec[vecIndex2], motion));
		s_dJointBisectPlane[i].d = Dot(s_dJointBisectPlane[i].n, pBoundVec[vecIndex1]);
	}


}






































void ConstructParameterizedSimple(TPartialHedron* pBound, unsigned char (*dIndex)[4], int nFace) // NONMATCHING: plane calculation uses an inline VU0 cross product
{


	TVector* pVectors = reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data)->m_pBoundVec;
	unsigned char* pVecIndex = *dIndex;

	for (int i = 0; i < nFace; i++)
	{

		unsigned char edge0 = pVecIndex[0];
		unsigned char edge1 = pVecIndex[1];
		unsigned char edge2 = pVecIndex[2];
		unsigned char edge3 = pVecIndex[3];

		pBound->AddFace();
		TPartialHedronFace* face = pBound->dFace[pBound->nFace - 1];
		face->nEdge = 4;




		face->dEdge[0].iVector1 = edge0;
		face->dEdge[0].iVector2 = edge1;

		face->dEdge[1].iVector1 = edge1;
		face->dEdge[1].iVector2 = edge2;

		face->dEdge[2].iVector1 = edge2;
		face->dEdge[2].iVector2 = edge3;

		face->dEdge[3].iVector1 = edge3;
		face->dEdge[3].iVector2 = edge0;

		face->plane.Compute(pVectors[edge0], pVectors[edge1], pVectors[edge2], 0.0f);

		pVecIndex += 4;
	}
}



void TPartialHedron::ConstructParameterized(TPartialHedron* pBound, unsigned char (*dIndex)[4], int nFace) // NONMATCHING: VU0 center tests and packed edge filtering
{
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	TVector* pVectors = cacheData.m_pBoundVec;
	unsigned char* pVecIndex = *dIndex;


	for (int i = 0; i < nFace; i++, pVecIndex += 4)
	{

		unsigned char edge0 = pVecIndex[0];
		unsigned char edge1 = pVecIndex[1];
		unsigned char edge2 = pVecIndex[2];
		unsigned char edge3 = pVecIndex[3];


		bool bReverseWinding = false;

		if (i >= 12)
		{
			cacheData.m_tmpPlane.Compute(pVectors[edge0], pVectors[edge1], pVectors[edge2], 0.0f);
			float fPlaneDist = cacheData.m_tmpPlane * cacheData.m_tmp;
			if (fPlaneDist >= 0.0f)
			{
				cacheData.m_tmpPlane.n = cacheData.m_tmpPlane.n * -1.0f;
				cacheData.m_tmpPlane.d = -cacheData.m_tmpPlane.d;
				bReverseWinding = true;
			}
		}











		unsigned char edges[4] = {edge0, edge1, edge2, edge3};
		bool reject = false;
		for (int j = 0; j < 4; j++)
		{
			unsigned char first = edges[j];
			unsigned char second = edges[(j + 1) % 4];
			if (bReverseWinding)
			{
				first = edges[(j + 1) % 4];
				second = edges[j];
			}
			for (int k = 0; k < 8; k += 2)
			{
				if (cacheData.m_edgeTest[0].bytes[k] == first &&
					(cacheData.m_edgeTest[0].bytes[k + 1] == second || cacheData.m_edgeTestMasks[0] == 0x00ff00ff))
					reject = true;
			}
		}
		if (reject)
			continue;

















































		pBound->AddFace();
		TPartialHedronFace* face = pBound->dFace[pBound->nFace - 1];
		if (i < 12)
			cacheData.m_tmpPlane.Compute(pVectors[edge0], pVectors[edge1], pVectors[edge2], 0.0f);




		float fDistance = cacheData.m_tmpPlane * cacheData.m_tmp;
		if (fDistance > 0.0f)
		{
			bReverseWinding = !bReverseWinding;
			face->plane.n = cacheData.m_tmpPlane.n * -1.0f;
			face->plane.d = -cacheData.m_tmpPlane.d;
		}
		else
		{
			face->plane = cacheData.m_tmpPlane;
		}



























		face->nEdge = 4;
		for (int j = 0; j < 4; j++)
		{
			face->dEdge[j].iVector1 = edges[bReverseWinding ? (j + 1) % 4 : j];
			face->dEdge[j].iVector2 = edges[bReverseWinding ? j : (j + 1) % 4];
		}























	}
}





































































































































void TPartialHedron::ConstructUniversalFaceListAve(TPartialHedron* pBound, const TVector& cylinderCenter, float, float cylinderHeight, const TVector& motion, TVector& averagedCenter) // NONMATCHING: VU0 passes the average and center to ConstructParameterized in registers
{
	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	TVector* pCorner = cacheData.m_data;

	float halfHeight = 0.5f * cylinderHeight;







	pCorner[2] = pCorner[0] + motion;
	pCorner[3] = pCorner[1] + motion;












	float corner0_x = pCorner[2].x;
	float corner0_y = pCorner[2].y;
	float corner0_z = pCorner[2].z;
	float corner1_x = pCorner[3].x;
	float corner1_y = pCorner[3].y;
	float corner1_z = pCorner[3].z;
	TVector* pBVec = cacheData.m_boundVec;


	pBVec[8] = pCorner[2];
	pBVec[15] = pCorner[3];


	pBVec[9].Set(corner0_x, corner0_y, corner1_z);
	pBVec[10].Set(corner1_x, corner0_y, corner0_z);
	pBVec[11].Set(corner1_x, corner0_y, corner1_z);
	pBVec[12].Set(corner0_x, corner1_y, corner0_z);
	pBVec[13].Set(corner0_x, corner1_y, corner1_z);
	pBVec[14].Set(corner1_x, corner1_y, corner0_z);



	averagedCenter.Zero();


	for (int i = 0; i < 16; i++)
		averagedCenter = averagedCenter + pBVec[i] * (1.0f / 16.0f);
















	cacheData.m_tmp = cylinderCenter;
	cacheData.m_tmp.y += halfHeight;
	cacheData.m_tmp = cacheData.m_tmp + motion;


	ConstructParameterized(pBound, cacheData.m_faceIndex, 24);


}








































































































































// TPartialHedron::TPartialHedron -- Reserve the box corners and allocate face storage.
TPartialHedron::TPartialHedron(int nFaces)
{
	dVector.Reserve(BOX_CORNERS);
	totalAllocateFace = nFaces;
	nAllocateFace = 0;
	dAllocateFace = new TPartialHedronFace[totalAllocateFace];
}







































void TPartialHedron::ConstructFaceSet(TPartialHedron* pDst, const TVector&, float, float, unsigned int dAxisSign, TPlane* dFullDynamicPlaneList) // NONMATCHING: plane assignment and vector resizing
{



















	TCollisionCache& cacheData = *reinterpret_cast<TCollisionCache*>(&g_pSPRMem->m_data);
	TVector* sourceVector = cacheData.m_boundVec;
	unsigned char* pBoxFace1 = cacheData.m_faceIndex[0];


	for (int i = 0; i < 6; i++)
	{



		dFullDynamicPlaneList[i].Compute(sourceVector[pBoxFace1[0]], sourceVector[pBoxFace1[1]], sourceVector[pBoxFace1[2]], 0.0f);

		pBoxFace1 += 4;
	}






	pDst->Clear();


	if (!dAxisSign)
		return;













































































	TPlaneCalc* pPlanes = &s_planeLookup[s_planeIndexLookup[dAxisSign]];



	unsigned int vtxCnt = pPlanes->m_numVerts;
	unsigned char* pVtxIndex = pPlanes->m_boxIndices;




	pDst->dVector.SetLength(vtxCnt);
	TVector* pDestVecBase = pDst->dVector.Data();
	TVector* pDestVec = pDestVecBase;
	while (vtxCnt--)
	{
		*pDestVec++ = sourceVector[*pVtxIndex++];
	}


	TEdgeCalc* pData = pPlanes->m_plane;
	int cnt = pPlanes->m_numPlanes;

	while (cnt--)
	{

		pDst->AddFace();
		TPartialHedronFace* face = pDst->dFace[pDst->nFace - 1];

		for (int i = 0; i < 4; i++)
		{
			face->dEdge[i].iVector1 = pData->m_edges[i][0];
			face->dEdge[i].iVector2 = pData->m_edges[i][1];
		}
		face->nEdge += 4;
		unsigned char* pIndices = pData->m_vtxIndices;

		face->plane.Compute(pDestVecBase[pIndices[0]], pDestVecBase[pIndices[1]], pDestVecBase[pIndices[2]], 0.0f);

		pData++;
	}

}



void StdCollide_HedronCylinder_Init() // NONMATCHING: plane lookup and edge construction loops
{
	if (s_initialized)
		return;

	s_initialized = true;

	s_hedronCylinder = new TPartialHedron(24);
	s_hedronMotionFaces = new TPartialHedron(3);
	s_hedronStatic = new TPartialHedron(256);









































	int lookupTmp[12] =
	{
		0x14, 0x18, 0x11, 0x12,
		0x05, 0x06, 0x0a, 0x09,
		0x24, 0x28, 0x22, 0x21
	};










	for (int i = 0; i < 12; i++)
	{
		s_rejectEdgeLookup[lookupTmp[i]] = i;
	}



	int xValues[3] = {0, 16, 32};
	int yValues[3] = {0, 4, 1};
	int zValues[3] = {0, 2, 8};
	int xVal2[3] = {0, 2, 1};
	int yVal2[3] = {0, 8, 4};
	int zVal2[3] = {0, 32, 16};


	TPlaneCalc* pPlane = s_planeLookup;
	int planeCnt = 0;

	for (int x = 0; x < 3; x++)
	{
		for (int y = 0; y < 3; y++)
		{
			for (int z = 0; z < 3; z++)
			{
				int dVectorLookup[8] = {-1,-1,-1,-1,-1,-1,-1,-1};
				unsigned char* pBoxFace = s_boxFaceIndex[0];
				int totalVerts = 0;
				int creationFlags = xValues[x] | yValues[y] | zValues[z];

				s_planeIndexLookup[xVal2[x] | yVal2[y] | zVal2[z]] = planeCnt;

				for (int i = 0; i < 6; i++, pBoxFace += 4)
				{
					if (creationFlags & (1 << i))
					{
						for (int j = 0; j < 4; j++)
						{
							if (dVectorLookup[pBoxFace[j]] == -1)
							{
								dVectorLookup[pBoxFace[j]] = totalVerts++;
								pPlane->m_boxIndices[pPlane->m_numVerts++] = pBoxFace[j];
							}
						}
						TEdgeCalc& plane = pPlane->m_plane[pPlane->m_numPlanes];
						for (int j = 0; j < 4; j++)
						{
							plane.m_edges[j][0] = dVectorLookup[pBoxFace[j]];
							plane.m_edges[j][1] = dVectorLookup[pBoxFace[(j + 1) % 4]];
						}
						plane.m_vtxIndices[0] = dVectorLookup[pBoxFace[0]];
						plane.m_vtxIndices[1] = dVectorLookup[pBoxFace[1]];
						plane.m_vtxIndices[2] = dVectorLookup[pBoxFace[2]];
						pPlane->m_numPlanes++;
					}
				}
				planeCnt++;
				pPlane++;
			}
		}
	}












}


void StdCollide_HedronCylinder_Term() // NONMATCHING: needs Reset store order in StdDynArray.hpp
{
	if (!s_initialized)
		return;

	s_dTempIndex.SetAllocLength(0);
	s_dTempOutIndex.SetAllocLength(0);

	delete s_hedronCylinder;
	delete s_hedronMotionFaces;
	delete s_hedronStatic;

	s_hedronCylinder = 0;
	s_hedronMotionFaces = 0;
	s_hedronStatic = 0;

	s_dVectorList.SetAllocLength(0);
	s_dJointEdgeList.SetAllocLength(0);

	s_initialized = false;
}


void StdCollide_HedronCylinder_Setup(const TCylinder& cylinder, const TVector& motion) // NONMATCHING: VU0 dot products and plane selection
{
	if (!s_initialized)
		StdCollide_HedronCylinder_Init();


	if (g_pSPRMem->m_id != 2)
	{
		g_pSPRMem->m_id = 2;
		PreCacheExpensiveHedronGubbins();
	}



	s_motion = motion;
	if (MAbs(s_motion.x) < 0.003f)
		s_motion.x = 0.0f;
	if (MAbs(s_motion.y) < 0.003f)
		s_motion.y = 0.0f;
	if (MAbs(s_motion.z) < 0.003f)
		s_motion.z = 0.0f;

	s_startPos = cylinder.base;
	s_height = cylinder.height;






	TPartialHedron::Construct(s_hedronCylinder, s_hedronMotionFaces, cylinder.base,
		cylinder.radius, cylinder.height, s_motion, s_dDynamicPlaneList);







	int nFace = s_hedronCylinder->nFace;
	TPartialHedronFace** dFace = s_hedronCylinder->dFace;
	for (int i = 0; i < nFace; i++)
		dFace[i]->sortKey = Dot(dFace[i]->plane.n, s_motion);

	for (int i = 0; i < nFace - 1; i++)
	{
		for (int j = i + 1; j < nFace; j++)
		{
			if (dFace[i]->sortKey < dFace[j]->sortKey)
			{
				TPartialHedronFace* pTemp = dFace[i];
				dFace[i] = dFace[j];
				dFace[j] = pTemp;
			}
		}
	}
}


// StdCollide_HedronCylinder_Overlap -- Enable the stationary containment test before testing the cylinder planes.
bool StdCollide_HedronCylinder_Overlap(TCollision* pDstCollision, const TBspPolyhedron* hedron, const TPlane* pPlaneList)
{
	s_ignoreMotion = true;
	s_testWithin = true;
	return TPartialHedron::TestOverlap(pDstCollision, hedron, pPlaneList, s_dDynamicPlaneList, TVector(0, 0, 0));
}



bool StdCollide_HedronCylinder_Test(TCollision* pDstCollision, const TBspPolyhedron* hedron, const TPlane* pPlaneList) // NONMATCHING: array access and VU0 dot products
{

	s_ignoreMotion = false;
	s_testWithin = false;
	if (TPartialHedron::TestOverlap(pDstCollision, hedron, pPlaneList, s_dDynamicPlaneList, s_motion))
	{
		if (Dot(pDstCollision->normal, s_motion) > 0.0f)
		{

			pDstCollision->normal = TVector(0, 0, 0) - Normal(s_motion);
		}

		return true;
	}


	if (s_motion.x == 0.0f && s_motion.y == 0.0f && s_motion.z == 0.0f)
		return false;

	s_hedronStatic->Clear();
	if (!TPartialHedron::Construct(s_hedronStatic, hedron, pPlaneList, s_hedronCylinder, s_motion))
		return false;





	s_dVectorList.Clear();

	TPartialHedron::ConstructInitialJointEdgeList(s_dJointEdgeList, s_dVectorList, s_hedronStatic);
	for (int i = 0; i < s_nJointBisectPlane; i++)
		TPartialHedron::BisectJointEdgeList(s_dJointEdgeList, s_dVectorList, s_dJointBisectPlane[i]);


	TCollision original = *pDstCollision; // QUIRK: the original saves the collision on the stack but never restores it.
	if (TPartialHedron::ComputeFinalCollisionData(pDstCollision, s_dJointEdgeList, s_dVectorList,
		s_hedronMotionFaces, s_hedronStatic, s_motion, s_dDynamicPlaneList))
	{



		pDstCollision->hedron = hedron;
		return true;
	}
	return false;
}
