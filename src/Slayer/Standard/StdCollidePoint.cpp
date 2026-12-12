#include "StdCollide.h"

static const float COLLISION_EPSILON = 0.01f;

























bool StdCollide_HedronPoint(TCollision* collision, const TVector& startingPoint, const TVector& motion, const TBspPolyhedron* hedron, const TPlane* pPlaneList) // NONMATCHING: needs VU0 vector operations in ps2/ps2StdMathVector.h
{
	unsigned int i, j;
	float d1, d2;



	TVector v1 = startingPoint;
	TVector v2 = startingPoint + motion;

	const TBspFace* dFace = hedron->Faces();
	const TVectorP* dVector = hedron->Vectors();

	TVector contact;

	const unsigned char* faceIndex = hedron->Indices();

	TVector edgeNormal, ve1, ve2;


	for (i = 0; i < hedron->nFace; i++)
	{
		const TBspFace* pFace = &dFace[i];

		const TPlane& plane = pPlaneList[pFace->iPlane];
		d1 = plane * v1;
		d2 = plane * v2;
		if (d1 >= -COLLISION_EPSILON && d2 < 0.0f && d2 < d1)
		{
			float t = d1 / (d1 - d2);

			if (t > collision->t)
				continue;

			if (t < 0.0f)
				t = 0.0f;


			contact = v1 + motion * t;

			const unsigned char* face_vector = faceIndex + pFace->offsetToVectorList;

			unsigned int n = pFace->nVector;


			ve1 = dVector[face_vector[0]];
			for (j = 0; j < n - 1; j++)
			{
				ve2 = dVector[face_vector[j + 1]];
				edgeNormal = Cross(plane.n, ve2 - ve1);
				float distance = Dot(edgeNormal, contact - ve1);
				if (distance > COLLISION_EPSILON)
					break;
				ve1 = ve2;
			}
			if (j == n - 1)
			{

				ve2 = dVector[face_vector[0]];
				edgeNormal = Cross(plane.n, ve2 - ve1);
				float distance = Dot(edgeNormal, contact - ve1);
				if (distance <= COLLISION_EPSILON)
					j++;
			}

			if (j == n)
			{
				collision->detected = true;
				collision->t = t;
				collision->point = contact;
				collision->normal = plane.n;
				collision->hedron = hedron;
				collision->surfaceId = pFace->surfaceLookup;
				return true;
			}
		}
		else if (d1 > COLLISION_EPSILON && d2 > COLLISION_EPSILON)
			break;
	}

	return collision->detected;
}
