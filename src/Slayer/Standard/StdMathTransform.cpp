// StdMathTransform.cpp -- compose and cache the full transformation
#include "StdMathTransform.h"

static const float DEG_TO_RAD = 0.0174532924f;



























TTransform::TTransform(const TMatrix4x4& in) // NONMATCHING: VU0 identity and multiply scheduling
{
	m_eAppliedFlags = 0;
	m_eDirtyFlags = 0;

	ResetMatrix();

	ResetRotation();
	ResetScale();

	ApplyMatrix(in);
}

TTransform::~TTransform()
{
}































































































































void TTransform::ApplyRotation(const TVector& vAxis, float fAlpha) // NONMATCHING: VU0 identity and multiply scheduling
{
	TMatrix4x4 tmp;
	tmp.Identity();
	ApplyRotationToMatrix(tmp, vAxis, fAlpha);
	m_tm *= tmp;

	m_eDirtyFlags = ~0u;
	m_eAppliedFlags |= MATRIX_ROTATION;
}



























































































































































TMatrix4x4& TTransform::GetFullPrim() // NONMATCHING: needs VU0 matrix operations
{
	if (m_eDirtyFlags & DIRTY_FULL)
	{
		TMatrix4x4 tmTemp;
		tmTemp.Identity();
		tmTemp.ApplyScale(m_vScale);
		ApplyRotationToMatrix(tmTemp, TVector(1, 0, 0), DEG_TO_RAD * m_vRotation.x);
		ApplyRotationToMatrix(tmTemp, TVector(0, 1, 0), DEG_TO_RAD * m_vRotation.y);
		ApplyRotationToMatrix(tmTemp, TVector(0, 0, 1), DEG_TO_RAD * m_vRotation.z);
		m_tmFull = tmTemp * m_tm;
		m_eDirtyFlags &= ~DIRTY_FULL;
	}
	return m_tmFull;
}






void TTransform::GetFullMatrix(TMatrix4x4& out) // NONMATCHING: GetFullPrim expands at the call site
{
	out = GetFullPrim();
}
