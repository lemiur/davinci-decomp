#ifndef STDCOLLIDE_H
#define STDCOLLIDE_H

#include "StdMathBound.h"
#include "StdMathMatrix.h"
#include "stdcollision.h"
template <class T> class TArray;
class TCapsuleDef
{
public:
	TCapsuleDef();
	TVector m_p1; // +0x0
	TVector m_p2; // +0x10
	TVector worldP1; // +0x20
	TVector worldP2; // +0x30
	TVector targetP1; // +0x40
	TVector targetP2; // +0x50
	TMatrix4 m_lastWorldTransform; // +0x60
	TMatrix4* m_worldTransform; // +0xa0
	float length; // +0xa4
	float m_radius; // +0xa8
	unsigned char m_priority; // +0xac
	unsigned char m_enabled; // +0xad
	unsigned char m_allowSubdivision; // +0xae
	int debugHighlightCount; // +0xb0
	unsigned char pad; // DWARF: TCapsuleDef::pad +0xb4
};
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

	// Claims the scratchpad for owner id; true when it held another owner's layout. The name is not recorded
	// (StdCollide_HedronCylinder_Setup stores the ID before testing the old one, all on one line).
	bool Claim(unsigned short id)
	{
		unsigned short oldID = m_id;
		m_id = id;
		return oldID != id;
	}
};
extern TSPRMem* g_pSPRMem;

#endif
