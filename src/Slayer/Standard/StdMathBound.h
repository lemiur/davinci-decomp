#ifndef STDMATHBOUND_H
#define STDMATHBOUND_H

#include "StdMathVector.h"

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

	void Reset();
	TVectorP m_vMin;
	TVectorP m_vMax;
};























































































// TBoundBox::Reset -- Start with inverted bounds so the first point establishes both limits.
inline void TBoundBox::Reset()
{
	m_vMin = TVectorP(1.0e38f, 1.0e38f, 1.0e38f);
	m_vMax = TVectorP(-1.0e38f, -1.0e38f, -1.0e38f);
}

#endif
