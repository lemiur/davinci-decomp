#ifndef GOTYPES_H
#define GOTYPES_H

#include "StdRtti.h"
#include "StdIDString.h"
#include "StdMathVector.h"





































































































































enum ECollisionParamsType
{
};

// Members are named and placed as the debug info records them; the inline members at 165-172 are not
// reconstructed yet.
class TCollisionParams : public TRTTI
{
public:

























	void* m_handle;
	int m_indexHandle;
	unsigned int m_myClass;
	unsigned int m_testAgainstClass;
	bool m_alwaysAllowResize;
	ECollisionParamsType m_type;
	TIDString m_name;
};















class TCollisionParams_Cylinder : public TCollisionParams
{
public:

	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim((unsigned int)GetRTTI); }










	float m_radius;
	float m_height;
	TVector m_offset;
};

#endif
