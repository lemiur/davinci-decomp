#ifndef SCENEMESHPARTIALSCENE_H
#define SCENEMESHPARTIALSCENE_H
#include "StdLightTypes.h"
#include "StdMathVector.h"
#include "StdColor.h"















// TPerPixelLightDescriptor -- A dynamic light lit per pixel: its handle, where it is and how it shines.
class TPerPixelLightDescriptor : public TLightHandleDescriptor
{
public:
	PROPERTY_RTTI(TPerPixelLightDescriptor, TLightHandleDescriptor)

	TVector position;
	TColor color;
	float range;
	float intensity;
	bool bInSector;
	bool bCaustic;
	bool bFire;
	bool bTorch;
	bool bSpot;
	TVector direction;
	float cosInner;
	float cosOuter;







	virtual ~TPerPixelLightDescriptor()
	{}
};

#endif
