// flags: -inline auto,level=8,bottomup
// StdMathHomogeneousMatrix.cpp -- four-dimensional matrix operations
#include "StdMathHomogeneousMatrix.h"
#include <math.h>
static const float DET_EPSILON = 1.0e-7f;
// BuildInverse calls both local determinant helpers out of line.













































void TMatrix4x4::SetToRotation(const TVector& _axis, float rad) // NONMATCHING: needs TVector::Normalize in ps2/ps2StdMathVector.h
{
	TVector axis(_axis);
	float s, c, t;
	float xy, xz, yz;
	float txy, txz, tyz;
	float sx, sy, sz;
	float x, y, z;

	// Rodrigues' rotation formula.
	s = sinf(rad);
	c = cosf(rad);
	t = 1.0f - c;

	axis.Normalize();

	x = axis.x;
	y = axis.y;
	z = axis.z;

	xy = x * y;
	xz = x * z;
	yz = y * z;

	txy = t * xy;
	txz = t * xz;
	tyz = t * yz;

	sx = s * x;
	sy = s * y;
	sz = s * z;

	rx.Set(c + t * x * x, txy - sz, txz + sy, 0.0f);
	ry.Set(txy + sz, c + t * y * y, tyz - sx, 0.0f);
	rz.Set(txz - sy, tyz + sx, c + t * z * z, 0.0f);

	rl.Set(0.0f, 0.0f, 0.0f, 1.0f);
}












// The determinant helpers evaluate the minors in double precision.
// TMatrix4x4Methods::BuildInverse -- Leave the output untouched when the determinant is too small.
bool TMatrix4x4Methods::BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse)
{
	struct TInline
	{




		// Determinant33 -- Suppress roundoff in small minors.
		static double Determinant33(double fA1, double fA2, double fA3,
		                            double fB1, double fB2, double fB3,
		                            double fC1, double fC2, double fC3)
		{
			double fReturn;

			fReturn = fA1 * (fB2 * fC3 - fB3 * fC2);
			fReturn -= fB1 * (fA2 * fC3 - fA3 * fC2);
			fReturn += fC1 * (fA2 * fB3 - fA3 * fB2);

			if (MAbs(fReturn) < DET_EPSILON)
			{
				fReturn = 0.0;
			}

			return fReturn;
		}
		// Determinant44 -- Expand along the first row.
		static double Determinant44(const TMatrix4x4& in)
		{
			double fReturn;

			fReturn = in.rx.x * Determinant33(in.ry.y, in.rz.y, in.rl.y, in.ry.z, in.rz.z, in.rl.z, in.ry.w, in.rz.w, in.rl.w);
			fReturn -= in.rx.y * Determinant33(in.ry.x, in.rz.x, in.rl.x, in.ry.z, in.rz.z, in.rl.z, in.ry.w, in.rz.w, in.rl.w);
			fReturn += in.rx.z * Determinant33(in.ry.x, in.rz.x, in.rl.x, in.ry.y, in.rz.y, in.rl.y, in.ry.w, in.rz.w, in.rl.w);
			fReturn -= in.rx.w * Determinant33(in.ry.x, in.rz.x, in.rl.x, in.ry.y, in.rz.y, in.rl.y, in.ry.z, in.rz.z, in.rl.z);

			if (MAbs(fReturn) < DET_EPSILON)
			{
				fReturn = 0.0;
			}

			return fReturn;
		}
		// Invert -- Only divide after the singularity test.
		static bool Invert(const TMatrix4x4& in, TMatrix4x4& tmInverse)
		{
			bool success = false;
			double det = Determinant44(in);
			if (MAbs(det) > DET_EPSILON)
			{
				double inv = 1.0 / det;

				tmInverse.rx.x = inv * Determinant33(in.ry.y, in.rz.y, in.rl.y, in.ry.z, in.rz.z, in.rl.z, in.ry.w, in.rz.w, in.rl.w);
				tmInverse.ry.x = inv * -Determinant33(in.ry.x, in.rz.x, in.rl.x, in.ry.z, in.rz.z, in.rl.z, in.ry.w, in.rz.w, in.rl.w);
				tmInverse.rz.x = inv * Determinant33(in.ry.x, in.rz.x, in.rl.x, in.ry.y, in.rz.y, in.rl.y, in.ry.w, in.rz.w, in.rl.w);
				tmInverse.rl.x = inv * -Determinant33(in.ry.x, in.rz.x, in.rl.x, in.ry.y, in.rz.y, in.rl.y, in.ry.z, in.rz.z, in.rl.z);

				tmInverse.rx.y = inv * -Determinant33(in.rx.y, in.rz.y, in.rl.y, in.rx.z, in.rz.z, in.rl.z, in.rx.w, in.rz.w, in.rl.w);
				tmInverse.ry.y = inv * Determinant33(in.rx.x, in.rz.x, in.rl.x, in.rx.z, in.rz.z, in.rl.z, in.rx.w, in.rz.w, in.rl.w);
				tmInverse.rz.y = inv * -Determinant33(in.rx.x, in.rz.x, in.rl.x, in.rx.y, in.rz.y, in.rl.y, in.rx.w, in.rz.w, in.rl.w);
				tmInverse.rl.y = inv * Determinant33(in.rx.x, in.rz.x, in.rl.x, in.rx.y, in.rz.y, in.rl.y, in.rx.z, in.rz.z, in.rl.z);

				tmInverse.rx.z = inv * Determinant33(in.rx.y, in.ry.y, in.rl.y, in.rx.z, in.ry.z, in.rl.z, in.rx.w, in.ry.w, in.rl.w);
				tmInverse.ry.z = inv * -Determinant33(in.rx.x, in.ry.x, in.rl.x, in.rx.z, in.ry.z, in.rl.z, in.rx.w, in.ry.w, in.rl.w);
				tmInverse.rz.z = inv * Determinant33(in.rx.x, in.ry.x, in.rl.x, in.rx.y, in.ry.y, in.rl.y, in.rx.w, in.ry.w, in.rl.w);
				tmInverse.rl.z = inv * -Determinant33(in.rx.x, in.ry.x, in.rl.x, in.rx.y, in.ry.y, in.rl.y, in.rx.z, in.ry.z, in.rl.z);

				tmInverse.rx.w = inv * -Determinant33(in.rx.y, in.ry.y, in.rz.y, in.rx.z, in.ry.z, in.rz.z, in.rx.w, in.ry.w, in.rz.w);
				tmInverse.ry.w = inv * Determinant33(in.rx.x, in.ry.x, in.rz.x, in.rx.z, in.ry.z, in.rz.z, in.rx.w, in.ry.w, in.rz.w);
				tmInverse.rz.w = inv * -Determinant33(in.rx.x, in.ry.x, in.rz.x, in.rx.y, in.ry.y, in.rz.y, in.rx.w, in.ry.w, in.rz.w);
				tmInverse.rl.w = inv * Determinant33(in.rx.x, in.ry.x, in.rz.x, in.rx.y, in.ry.y, in.rz.y, in.rx.z, in.ry.z, in.rz.z);

				success = true;
			}
			return success;
		}
	};



	return TInline::Invert(in, tmInverse);
}
