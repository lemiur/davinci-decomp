#ifndef STDCOLLIDE_H
#define STDCOLLIDE_H

#include "StdMathBound.h"
// A face refers to a plane and a run of vertex indices in its polyhedron.
class TBspFace
{
public:
	unsigned short iPlane;
	unsigned short nVector;
	short surfaceLookup;
	unsigned short offsetToVectorList;
};

class TBspEdge
{
public:
	unsigned char e1;
	unsigned char e2;
};
// Packed BSP record. The variable-length lists follow this header in accessor order.
class TBspPolyhedron
{
public:
	unsigned int size;
	unsigned char nFace;
	unsigned char nVector;
	unsigned char nEdge;
	unsigned char nPlane;
	// Inferred accessor names follow the packed order of the five lists.
	const TVectorP* Vectors() const { return reinterpret_cast<const TVectorP*>(this + 1); }
	const TBspEdge* Edges() const { return reinterpret_cast<const TBspEdge*>(Vectors() + nVector); }
	const TBspFace* Faces() const { return reinterpret_cast<const TBspFace*>(Edges() + nEdge); }
	const unsigned short* Planes() const { return reinterpret_cast<const unsigned short*>(Faces() + nFace); }
	const unsigned char* Indices() const { return reinterpret_cast<const unsigned char*>(Planes() + nPlane); }
};
// Contact point, normal, time and the surface that produced the hit.
class TCollision
{
public:
	TCollision();
	TVector point;
	TVector normal;
	float t;
	const TBspPolyhedron* hedron;
	int surfaceId;
	short physicsEngineHandle;
	bool detected;
	unsigned char flags;
};

class TSphere
{
public:
	float radius;
	TVectorP center;
};

class TCylinder
{
public:
	float radius;
	float height;
	TVectorP base;
};

bool StdCollide_HedronPoint(TCollision* collision, const TVector& startingPoint, const TVector& motion,
	const TBspPolyhedron* hedron, const TPlane* pPlaneList);

void Status_PointLine(const TVector& point, const TVector& line0, const TVector& line1, TVector& nearestOnLine, float& t);
int GetSurfaceOfPoint(int index, const TBspPolyhedron* pHedron, const TPlane* pPlaneList);
int GetSurfaceOfEdge(const TBspEdge& edge, const TBspPolyhedron* pHedron, const TPlane* pPlaneList);


// Shared scratchpad header. The current owner selects the layout starting at m_data.
class TSPRMem
{
public:
	unsigned short m_id;
	unsigned short m_pad[3]; // DWARF: TSPRMem::m_pad at +0x2 before m_errorCheck.
	unsigned long m_errorCheck;
	u_long128 m_data;
};
extern TSPRMem* g_pSPRMem;

#endif

