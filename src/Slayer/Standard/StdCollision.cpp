#include "StdCollide.h"

















int GetSurfaceOfEdge(const TBspEdge& edge, const TBspPolyhedron* pHedron, const TPlane* pPlaneList)
{	int n = pHedron->nFace;
	const TBspFace* pFace = pHedron->Faces();

	float bestEval = -2.0f;
	int bestValue = -1;

	while (n)
	{
		const unsigned char* dList = pHedron->Indices() + pFace->offsetToVectorList;
		unsigned char p1 = dList[pFace->nVector - 1];
		for (int i = 0; i < pFace->nVector; i++)
		{
			unsigned char p2 = dList[i];
			TBspEdge test; // not in the debug info: its two bytes live only in registers

			if (p1 < p2)
			{
				test.e1 = p1;
				test.e2 = p2;
			}
			else
			{
				test.e1 = p2;
				test.e2 = p1;
			}

			if (test.e1 == edge.e1 && test.e2 == edge.e2)
			{
				if (MAbs(pPlaneList[pFace->iPlane].n.y) > bestEval)
				{

					bestValue = pFace->surfaceLookup;
					bestEval = MAbs(pPlaneList[pFace->iPlane].n.y);
				}

				break;
			}

			p1 = p2;
		}

		pFace++;
		n--;
	}

	return bestValue;
}



int GetSurfaceOfPoint(int index, const TBspPolyhedron* pHedron, const TPlane* pPlaneList)
{	int n = pHedron->nFace;
	const TBspFace* pFace = pHedron->Faces();

	float bestEval = -1.0f;
	int bestValue = -1;

	while (n)
	{
		const unsigned char* dList = pHedron->Indices() + pFace->offsetToVectorList;
		for (int i = 0; i < pFace->nVector; i++)
		{
			if (dList[i] == (unsigned char)index)
			{
				if (MAbs(pPlaneList[pFace->iPlane].n.y) > bestEval)
				{

					bestValue = pFace->surfaceLookup;
					bestEval = MAbs(pPlaneList[pFace->iPlane].n.y);
				}
			}

		}

		pFace++;
		n--;
	}

	return bestValue;
}
// UNWRITTEN: void Status_PointLine(const TVector& point, const TVector& line0, const TVector& line1, TVector& nearestOnLine, float& t)
