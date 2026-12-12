// flags: -inline auto,level=8,bottomup
// StdMathTransform.cpp -- compose and cache the full transformation
#include "StdMathTransform.h"

// GetFullMatrix calls GetFullPrim and the matrix multiply stays out of line.


























TTransform::TTransform(const TMatrix4x4& in) // NONMATCHING: VU0 identity and multiply scheduling
{
	m_eAppliedFlags = 0;
	m_eDirtyFlags = 0;

	ResetMatrix();

	ResetRotation();
	ResetScale();

	ApplyMatrix(in);
}
// TTransform::~TTransform
TTransform::~TTransform()
{
}































































































































void TTransform::ApplyRotation(const TVector& vAxis, float fAlpha) // NONMATCHING: VU0 identity and multiply scheduling
{
	TMatrix4x4 tmp(true);

	ApplyRotationToMatrix(tmp, vAxis, fAlpha);
	m_tm *= tmp;

	m_eDirtyFlags = ~0u;
	m_eAppliedFlags |= MATRIX_ROTATION;
}



























































































































































TMatrix4x4& TTransform::GetFullPrim() // NONMATCHING: scale row address reloaded after identity
{
	if (m_eDirtyFlags & DIRTY_FULL)
	{
		TMatrix4x4 tmTemp(true);

		tmTemp.ApplyScale(m_vScale);
		ApplyRotationToMatrix(tmTemp, m_vRotation);

		m_tmFull = tmTemp * m_tm;
		m_eDirtyFlags &= ~DIRTY_FULL;
	}

	return m_tmFull;
}





// TTransform::GetFullMatrix -- Refresh the cached transform before copying it to the caller.
void TTransform::GetFullMatrix(TMatrix4x4& out)
{
	out = GetFullPrim();
}
