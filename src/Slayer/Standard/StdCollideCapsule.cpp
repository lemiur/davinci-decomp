#include "StdCollide.h"




































bool StdOverlap_HedronCapsule(TCollision* pDstCollision, const TVector& p1, const TVector& p2, float radius, const TBspPolyhedron* hedron, const TPlane* pPlaneList) // NONMATCHING: needs VU0 vector operations in ps2/ps2StdMathVector.h
{
	float rSquared = radius * radius;

	const TVectorP* dVector = hedron->Vectors();


	const unsigned short* dPlaneIdx = hedron->Planes();
	bool contains1 = true;
	bool contains2 = true;
	float nearestDist_p1 = -1.0e38f;
	float nearestDist_p2 = -1.0e38f;
	for (int i = 0; i < hedron->nPlane; i++)
	{
		const TPlane& plane = pPlaneList[dPlaneIdx[i]];
		float d1 = plane * p1;
		float d2 = plane * p2;
		if (d1 > 0.0f) contains1 = false;
		if (d2 > 0.0f) contains2 = false;
		if (d1 >= radius && d2 >= radius)
			return false;

		if (d1 > nearestDist_p1) nearestDist_p1 = d1;
		if (d2 > nearestDist_p2) nearestDist_p2 = d2;
	}

	if (contains1 || contains2)
	{
		if (contains1 && contains2)
		{
			pDstCollision->t = 0.0f;
			pDstCollision->normal = TVector(0, 0, 0);
			pDstCollision->surfaceId = -1;
			pDstCollision->point = nearestDist_p1 > nearestDist_p2 ? p1 : p2;
			pDstCollision->detected = true;
			return true;
		}
		TVector start, end;
		if (contains1)
		{
			start = p2;
			end = p1 - p2;
		}
		else
		{
			start = p1;
			end = p2 - p1;
		}

		TCollision temp;
		if (StdCollide_HedronPoint(&temp, start, end, hedron, pPlaneList))
			*pDstCollision = temp;
		return true;
	}

	const TBspFace* dFace = hedron->Faces();
	for (int i = 0; i < hedron->nFace; i++)
	{
		const TBspFace* pFace = &dFace[i];
		const TPlane& plane = pPlaneList[pFace->iPlane];

		float d1 = plane * p1;
		float d2 = plane * p2;
		if (d1 < -radius && d2 < -radius)
			continue;
		if (d1 > radius && d2 > radius)
			continue;





		float tMin, tMax;


		int sign1 = d1 > radius ? 1 : (d1 < -radius ? -1 : 0);
		int sign2 = d2 > radius ? 1 : (d2 < -radius ? -1 : 0);


		bool skip = false;
		int mode = (sign1 + 1) * 3 + sign2 + 1;
		switch (mode)
		{
		case 0:
		case 8:
			skip = true;
			break;
		case 4:
			tMin = 0.0f;
			tMax = 1.0f;
			break;
		case 1:
			tMin = (d1 + radius) / (d1 - d2);
			tMax = 1.0f;
			break;
		case 2:
			tMin = (d1 + radius) / (d1 - d2);
			tMax = (d1 - radius) / (d1 - d2);
			break;
		case 6:
			tMin = (d1 - radius) / (d1 - d2);
			tMax = (d1 + radius) / (d1 - d2);
			break;
		case 3:
			tMin = 0.0f;
			tMax = (d1 + radius) / (d1 - d2);
			break;
		case 5:
			tMin = 0.0f;
			tMax = (d1 - radius) / (d1 - d2);
			break;
		case 7:
			tMin = (d1 - radius) / (d1 - d2);
			tMax = 1.0f;
			break;
		}
		if (skip)
			continue;



















		TVector v1 = p1 + (p2 - p1) * tMin;
		TVector v2 = p1 + (p2 - p1) * tMax;

		const unsigned char* dEdgeIndex = hedron->Indices() + pFace->offsetToVectorList;
		bool reject = false;
		for (int i = 0; i < pFace->nVector; i++)
		{
			TPlane edgePlane;
			TVector vCorner1 = dVector[dEdgeIndex[i]];
			TVector vCorner2 = dVector[dEdgeIndex[i + 1 == pFace->nVector ? 0 : i + 1]];
			edgePlane.n = Cross(plane.n, vCorner2 - vCorner1);
			edgePlane.n.Normalize();
			edgePlane.d = Dot(edgePlane.n, vCorner1);


			float d1 = edgePlane * v1;
			float d2 = edgePlane * v2;
			if (d1 > 0.0f && d2 > 0.0f)
			{
				reject = true;
				break;
			}
			if (d1 > 0.0f || d2 > 0.0f)
			{
				float t = d1 / (d1 - d2);
				if (d1 > 0.0f)
					v1 = v1 + (v2 - v1) * t;
				else
					v2 = v1 + (v2 - v1) * t;
			}
		}
		if (!reject)
		{
			TVector point = p1 + (p2 - p1) * tMin;
			float distance = plane * point;
			point = point - plane.n * distance;
			pDstCollision->t = 0.0f;
			pDstCollision->normal = plane.n;
			pDstCollision->surfaceId = pFace->surfaceLookup;
			pDstCollision->point = point;
			pDstCollision->detected = true;
			return true;
		}
	}

















































































	for (int i = 0; i < hedron->nVector; i++)
	{
		const TVector& point = TVector(dVector[i]);
		TVector nearest;
		float t;

		Status_PointLine(point, p1, p2, nearest, t);

		TVector testPoint;
		if (t < 0.0f) testPoint = p1;
		else if (t > 1.0f) testPoint = p2;
		else testPoint = nearest;

		TVector delta = testPoint - point;
		if (delta.LengthSquared() <= rSquared)
		{
			pDstCollision->surfaceId = GetSurfaceOfPoint(i, hedron, pPlaneList);
			pDstCollision->normal = Normal(delta);
			pDstCollision->t = 0.0f;
			pDstCollision->point = point;
			pDstCollision->detected = true;
			return true;
		}
	}
	return false;
}
