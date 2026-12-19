#ifndef STDMATHTRANSFORM_H
#define STDMATHTRANSFORM_H

#include "StdMathHomogeneousMatrix.h"
// Cache the component matrices and mark derived transforms dirty when a component changes.
class TTransform
{
public:
	TTransform(const TMatrix4x4& in);
	~TTransform();
	void ApplyRotation(const TVector& vAxis, float fAlpha);
	TMatrix4x4& GetFullPrim();
	void GetFullMatrix(TMatrix4x4& out);

private:
	enum
	{
		SCALE = 1,
		ROTATION = 2,
		MATRIX_ROTATION = 0x10,
		MATRIX_COMPONENTS = 0x1c,
		DIRTY_FULL = 2,
		DIRTY_FULL_INVERSE = 4
	};

	TMatrix4x4 m_tm;
	TMatrix4x4 m_tmInverse;
	TMatrix4x4 m_tmFull;
	TMatrix4x4 m_tmFullInverse;
	TVector m_vRotation;
	TVector m_vScale;
	unsigned int m_eAppliedFlags;
	unsigned int m_eDirtyFlags;
	// ResetMatrix
	void ResetMatrix()
	{
		m_tm.Identity();
		m_tmInverse.Identity();
		m_eAppliedFlags &= ~MATRIX_COMPONENTS;
		m_eDirtyFlags = DIRTY_FULL | DIRTY_FULL_INVERSE;
	}
	// ResetRotation
	void ResetRotation()
	{
		m_vRotation.x = m_vRotation.y = m_vRotation.z = 0.0f;
		m_eDirtyFlags = DIRTY_FULL | DIRTY_FULL_INVERSE;
		m_eAppliedFlags &= ~ROTATION;
	}
	// ResetScale
	void ResetScale()
	{
		m_vScale.x = m_vScale.y = m_vScale.z = 1.0f;
		m_eDirtyFlags = DIRTY_FULL | DIRTY_FULL_INVERSE;
		m_eAppliedFlags &= ~SCALE;
	}
	// ApplyMatrix
	void ApplyMatrix(const TMatrix4x4& in)
	{
		m_tm *= in;
		m_eDirtyFlags = ~0u;
		m_eAppliedFlags |= MATRIX_COMPONENTS;
	}
};

































































inline void ApplyRotationToMatrix(TMatrix4x4& applyTo, const TVector& vAxis, float fAlpha) // NONMATCHING: matrix multiply inlining and rotation evaluation
{
	TMatrix4x4 tmRotation;
	float S, C;

	MSinCos(fAlpha, &S, &C);

	tmRotation.rx.x = C + (1.0f - C) * (vAxis.x * vAxis.x);
	tmRotation.rx.y = (1.0f - C) * (vAxis.x * vAxis.y) - vAxis.z * S;
	tmRotation.rx.z = (1.0f - C) * (vAxis.x * vAxis.z) + vAxis.y * S;
	tmRotation.rx.w = 0.0f;

	tmRotation.ry.x = (1.0f - C) * (vAxis.x * vAxis.y) + vAxis.z * S;
	tmRotation.ry.y = C + (1.0f - C) * (vAxis.y * vAxis.y);
	tmRotation.ry.z = (1.0f - C) * (vAxis.y * vAxis.z) - vAxis.x * S;
	tmRotation.ry.w = 0.0f;

	tmRotation.rz.x = (1.0f - C) * (vAxis.x * vAxis.z) - vAxis.y * S;
	tmRotation.rz.y = (1.0f - C) * (vAxis.y * vAxis.z) + vAxis.x * S;
	tmRotation.rz.z = C + (1.0f - C) * (vAxis.z * vAxis.z);
	tmRotation.rz.w = 0.0f;

	tmRotation.rl.Set(0.0f, 0.0f, 0.0f, 1.0f);

	applyTo *= tmRotation;
}
// ApplyRotationToMatrix -- Rotate an affine matrix about a unit axis.
inline void ApplyRotationToMatrix(TMatrix4& applyTo, const TVector& vAxis, float fAlpha) // NONMATCHING: retail keeps S and C on the stack (stored, then reloaded); ours holds them in registers
{
	TMatrix4 tmRotation;
	float S, C;

	MSinCos(fAlpha, &S, &C);

	tmRotation.rx.x = C + (1.0f - C) * (vAxis.x * vAxis.x);
	tmRotation.rx.y = (1.0f - C) * (vAxis.x * vAxis.y) - vAxis.z * S;
	tmRotation.rx.z = (1.0f - C) * (vAxis.x * vAxis.z) + vAxis.y * S;

	tmRotation.ry.x = (1.0f - C) * (vAxis.x * vAxis.y) + vAxis.z * S;
	tmRotation.ry.y = C + (1.0f - C) * (vAxis.y * vAxis.y);
	tmRotation.ry.z = (1.0f - C) * (vAxis.y * vAxis.z) - vAxis.x * S;

	tmRotation.rz.x = (1.0f - C) * (vAxis.x * vAxis.z) - vAxis.y * S;
	tmRotation.rz.y = (1.0f - C) * (vAxis.y * vAxis.z) + vAxis.x * S;
	tmRotation.rz.z = C + (1.0f - C) * (vAxis.z * vAxis.z);

	tmRotation.rl.Zero();

	applyTo *= tmRotation;
}

// ApplyRotationAnglesToMatrix -- Rotate about X, Y and Z in turn by angles in degrees.
inline void ApplyRotationAnglesToMatrix(TMatrix4& applyTo, const TVector& vAngle)
{
	ApplyRotationToMatrix(applyTo, TVector(1.0f, 0.0f, 0.0f), vAngle.x * 0.017453292f);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 1.0f, 0.0f), vAngle.y * 0.017453292f);
	ApplyRotationToMatrix(applyTo, TVector(0.0f, 0.0f, 1.0f), vAngle.z * 0.017453292f);
}

// ApplyRotationToMatrix -- Inferred overload for successive rotations about X, Y and Z.
inline void ApplyRotationToMatrix(TMatrix4x4& applyTo, const TVector& rotation)
{
	const float DEG_TO_RAD = 0.0174532924f;
	ApplyRotationToMatrix(applyTo, TVector(1, 0, 0), DEG_TO_RAD * rotation.x);
	ApplyRotationToMatrix(applyTo, TVector(0, 1, 0), DEG_TO_RAD * rotation.y);
	ApplyRotationToMatrix(applyTo, TVector(0, 0, 1), DEG_TO_RAD * rotation.z);
}

#endif
