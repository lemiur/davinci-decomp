// StdMathMatrix.cpp -- affine matrix operations
#include "StdMathMatrix.h"
#include "StdMathQuat.h"
#include "StdMathBound.h"















// The reflection calculation indexes the coordinates of a matrix row or plane normal.
struct TVecArray
{
	float v[1];
};



// TMatrix4::GenerateReflectionMatrix -- Build the affine reflection for a plane with a unit normal.
void TMatrix4::GenerateReflectionMatrix(const TPlane& plane)
{
	// Reflect across the plane using I - 2nn^T.



	TVecArray* pWrite[4] = { reinterpret_cast<TVecArray*>(&rx), reinterpret_cast<TVecArray*>(&ry), reinterpret_cast<TVecArray*>(&rz), reinterpret_cast<TVecArray*>(&rl) };
	const TVecArray* pNormal = reinterpret_cast<const TVecArray*>(&plane.n);


	for (int i = 0; i < 3; i++)
	{
		int j = i + 1;
		int k = i + 2;
		if (j >= 3) j -= 3;
		if (k >= 3) k -= 3;

		pWrite[i]->v[i] = 1.0f - 2.0f * pNormal->v[i] * pNormal->v[i];
		pWrite[j]->v[i] = -2.0f * pNormal->v[i] * pNormal->v[j];
		pWrite[k]->v[i] = -2.0f * pNormal->v[i] * pNormal->v[k];
		pWrite[3]->v[i] = 2.0f * pNormal->v[i] * plane.d;
	}
}



















































// Matrix4Mul -- Multiply two affine transforms using VU0.
void Matrix4Mul(TMatrix4* pDst, const TMatrix4* pM1, const TMatrix4* pM2) // ORIGINAL-ASM
{
	asm { lqc2 vf1, 0(pM1)
		lqc2 vf5, 0(pM2)
		lqc2 vf6, 16(pM2)
		lqc2 vf7, 32(pM2)
		lqc2 vf2, 16(pM1)
		lqc2 vf3, 32(pM1)
		lqc2 vf4, 48(pM1)
		lqc2 vf8, 48(pM2)

		vmr32.w vf9, vf0
		vmr32.w vf10, vf0
		vmr32.w vf11, vf0
		vmax.w vf12, vf0, vf0

		vmulax.xyz ACC, vf5, vf1x
		vmadday.xyz ACC, vf6, vf1y
		vmaddz.xyz vf9, vf7, vf1z

		vmulax.xyz ACC, vf5, vf2x
		vmadday.xyz ACC, vf6, vf2y
		vmaddz.xyz vf10, vf7, vf2z

		vmulax.xyz ACC, vf5, vf3x
		vmadday.xyz ACC, vf6, vf3y
		vmaddz.xyz vf11, vf7, vf3z

		vmulax.xyz ACC, vf5, vf4x
		vmadday.xyz ACC, vf6, vf4y
		vmaddaz.xyz ACC, vf7, vf4z
		vmaddw.xyz vf12, vf8, vf0w

		sqc2 vf9, 0(pDst)
		sqc2 vf10, 16(pDst)
		sqc2 vf11, 32(pDst)
		sqc2 vf12, 48(pDst)
	}




}




































// Matrix3Mul -- Multiply the three basis rows using VU0.
void Matrix3Mul(TMatrix3* pDst, const TMatrix3* pM1, const TMatrix3* pM2) // ORIGINAL-ASM
{
	asm { lqc2 vf1, 0(pM1)
		lqc2 vf4, 0(pM2)
		lqc2 vf5, 16(pM2)
		lqc2 vf6, 32(pM2)
		lqc2 vf2, 16(pM1)
		lqc2 vf3, 32(pM1)

		vmulax.xyz ACC, vf4, vf1x
		vmadday.xyz ACC, vf5, vf1y
		vmaddz.xyz vf1, vf6, vf1z

		vmulax.xyz ACC, vf4, vf2x
		vmadday.xyz ACC, vf5, vf2y
		vmaddz.xyz vf2, vf6, vf2z

		vmulax.xyz ACC, vf4, vf3x
		vmadday.xyz ACC, vf5, vf3y
		vmaddz.xyz vf3, vf6, vf3z

		sqc2 vf1, 0(pDst)
		sqc2 vf2, 16(pDst)
		sqc2 vf3, 32(pDst)
	}




}




































// Matrix4Transform -- Transform a point including translation.
void Matrix4Transform(TVector* pDst, const TMatrix4* pM1, const TVector* pVector) // ORIGINAL-ASM
{
	asm { lqc2 vf1, 0(pVector)
		lqc2 vf2, 0(pM1)
		lqc2 vf3, 16(pM1)
		lqc2 vf4, 32(pM1)
		lqc2 vf5, 48(pM1)

		vmulax.xyz ACC, vf2, vf1x
		vmadday.xyz ACC, vf3, vf1y
		vmaddaz.xyz ACC, vf4, vf1z
		vmaddw.xyz vf1, vf5, vf0w
		sqc2 vf1, 0(pDst)
	}






}
































// Matrix3Transform -- Transform a direction using only the three basis rows.
void Matrix3Transform(TVector* pDst, const TMatrix3* pM1, const TVector* pVector) // ORIGINAL-ASM
{
	asm { lqc2 vf1, 0(pVector)
		lqc2 vf2, 0(pM1)
		lqc2 vf3, 16(pM1)
		lqc2 vf4, 32(pM1)

		vmulax.xyz ACC, vf2, vf1x
		vmadday.xyz ACC, vf3, vf1y
		vmaddz.xyz vf1, vf4, vf1z
		sqc2 vf1, 0(pDst)
	}





}






































































































































































































































































































































































































































































































































































































































































































bool Matrix4Interpolate(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t) // NONMATCHING: needs ps2/ps2StdMathVector.h operators
{

	TVector pos = from.rl * (1.0f - t) + to.rl * t;

	TQuat q1 = MQuatFromMatrix(from);
	TQuat q2 = MQuatFromMatrix(to);
	q2.MakeClosest(q1);
	TQuat q3 = MQuatSlerp(q1, q2, t, false);
	dst = MMatrixFromQuat(q3);
	dst.rl = pos;
	bool CloseEnough = dst.rl.LengthSquared() < 0.01f &&
		MAbs(q1.x - q2.x) < 0.01f &&
		MAbs(q1.y - q2.y) < 0.01f &&
		MAbs(q1.z - q2.z) < 0.01f &&
		MAbs(q1.w - q2.w) < 0.01f;

	return CloseEnough;
}
bool Matrix4InterpolateScaled(TMatrix4& dst, const TMatrix4& _from, const TMatrix4& _to, float t) // NONMATCHING: needs ps2/ps2StdMathVector.h operators
{
	TMatrix4 to(_to);
	TMatrix4 from(_from);

	TVector scale1(from.rx.Normalize(), from.ry.Normalize(), from.rz.Normalize());
	TVector scale2(to.rx.Normalize(), to.ry.Normalize(), to.rz.Normalize());
	TVector scale = scale1 * (1.0f - t) + scale2 * t;


	TVector pos = from.rl * (1.0f - t) + to.rl * t;

	TQuat q1 = MQuatFromMatrix(from);
	TQuat q2 = MQuatFromMatrix(to);
	q2.MakeClosest(q1);
	TQuat q3 = MQuatSlerp(q1, q2, t, false);
	dst = MMatrixFromQuat(q3);
	dst.rl = pos;
	dst.rx *= scale.x;
	dst.ry *= scale.y;
	dst.rz *= scale.z;
	bool CloseEnough = dst.rl.LengthSquared() < 0.01f &&
		MAbs(q1.x - q2.x) < 0.01f &&
		MAbs(q1.y - q2.y) < 0.01f &&
		MAbs(q1.z - q2.z) < 0.01f &&
		MAbs(q1.w - q2.w) < 0.01f;

	return CloseEnough;
}
