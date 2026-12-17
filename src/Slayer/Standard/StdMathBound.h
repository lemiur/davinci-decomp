#ifndef STDMATHBOUND_H
#define STDMATHBOUND_H

#include "StdMathVector.h"
#include "StdMathTrig.h"
#include "StdMathPlane.h"




// A packed center followed by the sphere radius.
class TQuadSphere
{
public:
	TQuadSphere() : m_Center(0, 0, 0), m_Radius(0) {}
	TVectorP m_Center;
	float m_Radius;
};






























































































































































// Axis-aligned bounds stored as two three-component points.
class TBoundBox
{
public:
	TBoundBox()
	{ Reset();
	}
	// TBoundBox::TBoundBox
	TBoundBox(const TBoundBox& bb)
	{
		m_vMin = bb.m_vMin;
		m_vMax = bb.m_vMax;
	}
	void Add(const TVector* pVector, int nVector);
	void Reset();
	void AddPoint(const TVector& point);
	TVectorP m_vMin;
	TVectorP m_vMax;
};


inline void TBoundBox::AddPoint(const TVector& point)
{
	m_vMin.x = MMin(m_vMin.x, point.x);
	m_vMin.y = MMin(m_vMin.y, point.y);
	m_vMin.z = MMin(m_vMin.z, point.z);
	m_vMax.x = MMax(m_vMax.x, point.x);
	m_vMax.y = MMax(m_vMax.y, point.y);
	m_vMax.z = MMax(m_vMax.z, point.z);
}



























































inline void TBoundBox::Add(const TVector* pVector, int nVector)
{
	while (nVector)
	{
		m_vMin.x = MMin(m_vMin.x, pVector->x);
		m_vMin.y = MMin(m_vMin.y, pVector->y);
		m_vMin.z = MMin(m_vMin.z, pVector->z);

		m_vMax.x = MMax(m_vMax.x, pVector->x);
		m_vMax.y = MMax(m_vMax.y, pVector->y);
		m_vMax.z = MMax(m_vMax.z, pVector->z);

		nVector--;
		pVector++;
	}
}
// TBoundBox::Reset -- Start with inverted bounds so the first point establishes both limits.
inline void TBoundBox::Reset()
{
	m_vMin = TVectorP(1.0e38f, 1.0e38f, 1.0e38f);
	m_vMax = TVectorP(-1.0e38f, -1.0e38f, -1.0e38f);
}

#endif
