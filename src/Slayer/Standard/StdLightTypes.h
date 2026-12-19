#ifndef STDLIGHTTYPES_H
#define STDLIGHTTYPES_H

#include "TProperty.h"
#include "StdColor.h"
#include "StdMathVector.h"
#include "stdMemory.h"

extern int g_lightDebugIdCounter;
class TLightHandle;

class TLightData
{
public:
	union
	{
		struct { float cosInner, cosOuter; } spot;
		struct { float secondaryRadius; } parallel;
	};
};





































































































class TLightHandleDescriptor : public TRTTI
{
public:
	PROPERTY_RTTI(TLightHandleDescriptor, TRTTI)
};
























class TLightDescriptor : public TLightHandleDescriptor
{
public:
	PROPERTY_RTTI(TLightDescriptor, TLightHandleDescriptor)

	TLightDescriptor()
	{
		data.parallel.secondaryRadius = 65535; // QUIRK: Light_Allocate stores both union values at offset 20 before use.
		data.spot.cosInner = 0.707f;
		data.spot.cosOuter = 0.5f;
		clf = 0;
		isDynamic = false;
		dirty = false;
		added = false;
		colormodHandle = -1;
		isVolatile = false;
		debugId = g_lightDebugIdCounter++;
		handle = 0;
		pAssociatedData = 0;
		MemSet(pSpatialData, 0, sizeof(pSpatialData));
	}

	unsigned int type;
	unsigned int stdFlags;
	unsigned int dynFlags;
	unsigned int mix;
	TLightData data;
	TRGBA color;
	float intensity;
	TVector location;
	TVector direction;
	float range;
	unsigned int attenuation;
	bool isDynamic;
	bool bMoveable;
	unsigned int mask;
	TLightHandle* pHandle;
	int colormodHandle;
	unsigned int clf;
	void* pSpatialData[2];
	bool dirty;
	bool added;
	bool isVolatile;
	unsigned int handle;
	int debugId;
	void* pAssociatedData;
};

// Recorded in no header: the debug info places it in the units that use it.
class TLightFader
{
public:
	unsigned int handle;
	TColor color;
	float percentage;
	unsigned char occluded;
	TLightDescriptor* pTemp;
};

class TLightingDesc
{
public:
	TLightingDesc() : m_nLights(0) { MemSet(m_pLights, 0, sizeof(m_pLights)); }
	int m_nLights;
	TLightDescriptor* m_pLights[16];
};

#endif
