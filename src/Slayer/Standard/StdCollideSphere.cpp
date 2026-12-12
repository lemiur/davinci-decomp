#include "StdCollide.h"




























bool L_SolveQuadraticEquation(float A, float B, float C, float& t) // NONMATCHING: stack unwinding and discriminant register allocation
{
	if (A)
	{
		float discriminant = B * B - 4.0f * A * C;
		if (discriminant < 0.0f)
			return false;

		discriminant = MSqrt(discriminant);
		t = (-B - discriminant) / (2.0f * A);
		return true;
	}
	else
	{
		if (B)
		{
			t = -C / B;
			return true;
		}
		else if (C)
		{
			return false;
		}
		else
		{
			t = 0.0f;
			return true;
		}
	}
}



bool StdCollide_HedronSphere(TCollision* collision, const TSphere& sphere, const TVector& motion, const TBspPolyhedron* pHedron, const TPlane* pPlaneList) // NONMATCHING: needs VU0 vector operations and edge contact ordering
{




	TVector base = sphere.center;
	TVector dest = base + motion;
	float radius = sphere.radius;

	float biasT = 0.0f;

	const TVectorP* pVector = pHedron->Vectors();
	const TBspFace* pFace = pHedron->Faces();

	float radiusPlusEpsilon = radius + 0.01f;
	float radiusPlusEpsilonNeg = -radiusPlusEpsilon;


	for (int indexFace = 0; indexFace < pHedron->nFace; indexFace++)
	{
		const TBspFace* face = &pFace[indexFace];
		const unsigned char* face_vector = pHedron->Indices() + face->offsetToVectorList;

		const TPlane& plane = pPlaneList[face->iPlane];

		float distance1 = plane * base;
		float distance2 = plane * dest;

		if (distance1 >= radiusPlusEpsilon && distance2 > radiusPlusEpsilon)
			return false;

		if (distance2 >= distance1)
			continue;

		if (distance1 <= radiusPlusEpsilonNeg && distance2 < radiusPlusEpsilonNeg)
			continue;

		distance1 -= radius;
		distance2 -= radius;

		float t;
		if (distance1 < 0.0f)
			t = 0.0f;
		else
			t = distance1 / (distance1 - distance2);

		TVector pointOnPlane = base + motion * t - plane.n * radius;
		const unsigned char* pScanVector = face_vector;


		TVector vec1 = pVector[*pScanVector++];
		TVector vec2;
		int i;
		for (i = 0; i < face->nVector; i++)
		{
			vec2 = pVector[i + 1 == face->nVector ? face_vector[0] : *pScanVector++];
			TVector edgeN = Cross(plane.n, vec2 - vec1);
			edgeN.Normalize();
			float edgeD = Dot(edgeN, vec1);
			float distance = Dot(edgeN, pointOnPlane) - edgeD;
			if (distance > 0.01f)
				break;
			vec1 = vec2;
		}

		if (i == face->nVector && t < collision->t)
		{
			collision->t = t;
			collision->normal = plane.n;
			collision->hedron = pHedron;
			collision->detected = true;
			collision->point = base + (dest - base) * t;
			collision->surfaceId = face->surfaceLookup;
		}
	}






	const TBspEdge* dEdge = pHedron->Edges();
	float myBias = 0.001f;
	for (int indexEdge = 0; indexEdge < pHedron->nEdge; indexEdge++)
	{
		TBspEdge edge = dEdge[indexEdge];

		TVector e1 = pVector[edge.e1];
		TVector e2 = pVector[edge.e2];
		float t1, t2;
		TVector p1, p2;


		TVector s1 = base;
		TVector s2 = dest;

		Status_PointLine(s1, e1, e2, p1, t1);


		TVector beginDelta = s1 - p1;
		if (beginDelta.LengthSquared() < radius * radius)
		{
			if (t1 < 0.0f || t1 > 1.0f)
				continue;
			TVector normal = s1 - p1;
			if (Dot(normal, motion) >= 0.0f || normal.LengthSquared() != 0.0f) // QUIRK: the original requires zero length after a negative dot product.
				continue;

			float compareT = collision->t + biasT;
			if (0.0f < compareT)
			{
				collision->t = 0.0f;
				collision->point = base;
				collision->normal = normal;
				collision->hedron = pHedron;
				collision->detected = true;
				collision->surfaceId = GetSurfaceOfEdge(edge, pHedron, pPlaneList);
				biasT = myBias;
			}
			continue;
		}










		TPlane plane;
		plane.n = beginDelta;
		plane.n.Normalize();
		plane.d = Dot(plane.n, p1);
		float d1 = plane * s1;
		float d2 = plane * s2;

		if (d2 > d1 || d2 > radius)
			continue;


		Status_PointLine(s2, e1, e2, p2, t2);

		if (t1 < -0.01f && t2 < -0.01f)
			continue;

		if (t1 > 1.01f && t2 > 1.01f)
			continue;


		TVector deltaStart = s1 - p1;
		TVector deltaPoint = (s2 - s1) - (p2 - p1);







		float A = Dot(deltaPoint, deltaPoint);
		float B = 2.0f * Dot(deltaStart, deltaPoint);
		float C = Dot(deltaStart, deltaStart) - radius * radius;

		float t;
		if (!L_SolveQuadraticEquation(A, B, C, t))
			continue;

		if (t < -0.01f || t > 1.0f)
			continue;

		if (t < 0.0f)
			t = 0.0f;

		float lineSegementTAtContact = t1 + (t2 - t1) * t;
		if (lineSegementTAtContact < -0.01f || lineSegementTAtContact > 1.01f)
			continue;

		float compareT = collision->t + biasT;
		if (t >= compareT)
			continue;


		collision->t = t;
		collision->point = base + (dest - base) * t;
		TVector nearestOnLine;
		float dummyT;

		Status_PointLine(collision->point, e1, e2, nearestOnLine, dummyT);
		collision->normal = collision->point - nearestOnLine;
		float len = collision->normal.Normalize();
		if (len == 0.0f)
			collision->normal.Set(0, 1, 0);

		collision->detected = true;
		collision->hedron = pHedron;
		collision->surfaceId = GetSurfaceOfEdge(edge, pHedron, pPlaneList);
		biasT = myBias;
	}










	for (int indexVector = 0; indexVector < pHedron->nVector; indexVector++)
	{
		const TVector& point = TVector(pVector[indexVector]);


		TVector delta0 = base - point;
		if (delta0.LengthSquared() < radius * radius)
		{


			float dist1 = delta0.Normalize();
			if (!dist1)
				continue;
			TPlane plane;
			plane.n = delta0;
			plane.d = Dot(plane.n, point);
			float dist2 = plane * dest;
			if (dist2 > dist1)
				continue;

			float compareT = collision->t + biasT;
			if (0.0f < compareT)
			{
				collision->t = 0.0f;
				collision->point = base;
				collision->normal = plane.n;
				collision->hedron = pHedron;
				collision->detected = true;
				biasT = myBias;
			}
		}

		TVector s1 = base;
		TVector s2 = motion;



		TVector deltaStart = s1 - point;





		float A = Dot(s2, s2);
		float B = 2.0f * Dot(s2, deltaStart);
		float C = Dot(deltaStart, deltaStart) - radius * radius;

		float t;
		if (!L_SolveQuadraticEquation(A, B, C, t))
			continue;

		if (t < 0.0f || t > 1.0f)
			continue;

		float compareT = collision->t + biasT;
		if (t >= compareT)
			continue;


		collision->t = t;
		collision->point = base + motion * t;
		collision->normal = collision->point - point;
		collision->normal.Normalize();
		collision->detected = true;
		collision->hedron = pHedron;
		collision->surfaceId = GetSurfaceOfPoint(indexVector, pHedron, pPlaneList);
		biasT = myBias;
	}



	return collision->detected;
}

bool StdOverlap_HedronSphere(TVector& normal, TVector& point, const TBspPolyhedron* pHedron, const TPlane* dPlane, const TVector& center, float radius) // NONMATCHING: needs VU0 vector operations in ps2/ps2StdMathVector.h
{


	const unsigned short* dHedronPlane = pHedron->Planes();
	int nearestPlaneIdx = -1;
	float nearestPlaneDistance = -1.0e38f;
	bool entirelyWithin = true;
	for (int i = 0; i < pHedron->nPlane; i++)
	{
		const TPlane& plane = dPlane[dHedronPlane[i]];

		float d = plane * center;

		if (d > radius)
			return false;

		if (d < -radius)
			continue;

		if (d > 0.0f)
		{

			entirelyWithin = false;
			break;
		}
		if (d <= 0.0f && d > nearestPlaneDistance)
		{
			nearestPlaneIdx = dHedronPlane[i];

			nearestPlaneDistance = d;
		}
	}

	if (entirelyWithin)
	{
		if (nearestPlaneIdx == -1)
		{
			normal.Set(0, 1, 0);

			point = center;
		}
		else
		{
			normal = dPlane[nearestPlaneIdx].n;
			point = center - normal * nearestPlaneDistance;
		}
		return true;
	}

	const TVectorP* dVector = pHedron->Vectors();


	const TBspFace* dFace = pHedron->Faces();
	for (int i = 0; i < pHedron->nFace; i++)
	{
		const TBspFace* pFace = &dFace[i];
		const TPlane& plane = dPlane[pFace->iPlane];

		float distance = plane * center;

		if (distance < -radius || distance > radius)
			continue;


		const unsigned char* dIndex = pHedron->Indices() + pFace->offsetToVectorList;

		TVector pointOnPlane = center - plane.n * distance;

		bool reject = false;

		for (int j = 0; j < pFace->nVector; j++)
		{
			TPlane edgePlane;
			TVector v1 = dVector[dIndex[j]];
			TVector v2 = dVector[dIndex[j + 1 == pFace->nVector ? 0 : j + 1]];
			edgePlane.n = Cross(plane.n, v2 - v1);
			edgePlane.n.Normalize();
			edgePlane.d = Dot(edgePlane.n, v1);

			if (edgePlane * pointOnPlane > 0.02f)
			{
				reject = true;
				break;
			}
		}

		if (!reject)
		{
			normal = plane.n;
			point = pointOnPlane;
			return true;
		}
	}

	const TBspEdge* dEdge = pHedron->Edges();
	for (int i = 0; i < pHedron->nEdge; i++)
	{
		const TBspEdge& edge = dEdge[i];
		TVector v1 = dVector[edge.e1];
		TVector v2 = dVector[edge.e2];
		TVector p;
		float t;

		Status_PointLine(center, v1, v2, p, t);

		if (t < 0.0f || t > 1.0f)
			continue;

		TVector delta = center - p;
		if (delta.Normalize() < radius)
		{
			normal = delta;
			point = p;
			return true;
		}
	}




	float rSquared = radius * radius;
	for (int i = 0; i < pHedron->nVector; i++)
	{
		TVector p = dVector[i];

		float dSquared = (center - p).LengthSquared();
		if (dSquared < rSquared)
		{
			point = p;
			normal = Normal(center - p);
			return true;
		}
	}
	return false;
}
