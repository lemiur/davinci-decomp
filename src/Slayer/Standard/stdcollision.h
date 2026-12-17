#ifndef STDCOLLISION_H
#define STDCOLLISION_H
#include "StdMathBound.h"
class TBspPolyhedron;















































































































































































class TCollision
{
public:
	TVector point;
	TVector normal;
	float t;
	const TBspPolyhedron* hedron;
	int surfaceId;
	short physicsEngineHandle;
	bool detected;
	unsigned char flags;
	TCollision();
};



inline TCollision::TCollision() {
	detected = false;
	physicsEngineHandle = -1;
	t = 1.0f;
	point.Set(0.0f, 0.0f, 0.0f);
	normal.Set(0.0f, 0.0f, 0.0f);
	hedron = 0;
	surfaceId = -1;
	flags = 0;
}

#endif
