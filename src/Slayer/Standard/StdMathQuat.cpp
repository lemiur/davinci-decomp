// StdMathQuat.cpp -- quaternion arithmetic and rotation conversions
#include "StdMathQuat.h"

static const int quat_nxt[3] = { 1, 2, 0 };








































void TQuat::Normalize() // NONMATCHING: length evaluation and reciprocal scheduling
{
	float l = x * x + y * y + z * z + w * w;
	if (0.0f == l)
	{
		w = 1.0f;
		x = 0.0f;
		y = z = 0.0f;
	}
	else if (1.0f != l)
	{




		float c = 1.0f / MSqrt(l);
		x *= c;
		y *= c;
		z *= c;
		w *= c;
	}

}


void TQuat::Set(const TAxisAngle& aa) // NONMATCHING: vector negation temporaries and quaternion component stores
{
	const float TWO_PI = 6.28318548f;
	float angle = aa.w;
	TVector4 axis = aa;
	if (angle < 0.0f)
	{
		angle = -angle;
		axis = -axis;
	}
	while (angle > TWO_PI) angle -= TWO_PI;
	if (MAbs(angle) > TWO_PI) angle -= TWO_PI;
	if (angle < 0.0f)
	{
		angle = -angle;
		axis = -axis;
	}


	float omega = 0.5f * angle;
	float s = MSin(omega);

	*this = TQuat(s * axis.x, s * axis.y, s * axis.z, MCos(omega));
}











void TQuat::MakeMatrix(TMatrix4& mat) const // NONMATCHING: scale and ys register allocation
{
	float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz, den;


	if (w == 1.0f)
	{
		mat.Identity();
		return;
	}


	den = x * x + y * y + z * z + w * w;

	s = (0.0f == den) ? 1.0f : 2.0f / den;

	xs = x * s; ys = y * s; zs = z * s;
	wx = w * xs; wy = w * ys; wz = w * zs;
	xx = x * xs; xy = x * ys; xz = x * zs;
	yy = y * ys; yz = y * zs; zz = z * zs;


	mat.rx.x = 1.0f - (yy + zz);
	mat.rx.y = xy - wz;
	mat.rx.z = xz + wy;

	mat.ry.x = xy + wz;
	mat.ry.y = 1.0f - (xx + zz);
	mat.ry.z = yz - wx;

	mat.rz.x = xz - wy;
	mat.rz.y = yz + wx;
	mat.rz.z = 1.0f - (xx + yy);
	mat.rl.Zero();
}














TQuat TQuat::operator*(const TQuat& q) const // NONMATCHING: component register allocation
{


	return TQuat(w * q.x + x * q.w + y * q.z - z * q.y,
	             w * q.y + y * q.w + z * q.x - x * q.z,
	             w * q.z + z * q.w + x * q.y - y * q.x,
	             w * q.w - x * q.x - y * q.y - z * q.z);
}






TQuat TQuat::operator/(const TQuat& q) const // NONMATCHING: multiply inlines instead of calling operator*
{
	float l, norminv;
	TQuat qq;

	l = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
	if (0.0f == l) l = 1.0f;
	norminv = 1.0f / l;
	qq.x = -q.x * norminv;
	qq.y = -q.y * norminv;
	qq.z = -q.z * norminv;
	qq.w = q.w * norminv;

	return qq * *this;
}



// TQuat::Set -- Use the orientation rows and ignore translation.
void TQuat::Set(const TMatrix4& mat)
{
	Set(reinterpret_cast<const TMatrix3&>(mat));
}




void TQuat::Set(const TMatrix3& mat) // NONMATCHING: MSqrt and indexed diagonal evaluation
{
	float tr, s;
	int i, j, k;
	float e[3][3];

	// Keep the rows indexable for the largest-diagonal case.
	e[0][0] = mat.rx.x; e[0][1] = mat.rx.y; e[0][2] = mat.rx.z;
	e[1][0] = mat.ry.x; e[1][1] = mat.ry.y; e[1][2] = mat.ry.z;
	e[2][0] = mat.rz.x; e[2][1] = mat.rz.y; e[2][2] = mat.rz.z;

	tr = mat.rx.x + mat.ry.y + mat.rz.z;

	if (tr > 0.0f)
	{
		s = MSqrt(tr + 1.0f);
		w = 0.5f * s;
		s = 0.5f / s;
		x = s * (mat.rz.y - mat.ry.z);
		y = s * (mat.rx.z - mat.rz.x);
		z = s * (mat.ry.x - mat.rx.y);
	}
	else
	{
		i = 0;
		if (mat.ry.y > mat.rx.x) i = 1;
		if (mat.rz.z > e[i][i]) i = 2;
		j = quat_nxt[i];
		k = quat_nxt[j];
		s = MSqrt(e[i][i] - (e[j][j] + e[k][k]) + 1.0f);
		(*this)[i] = 0.5f * s;
		if (0.0f != s) s = 0.5f / s;
		w = s * (e[k][j] - e[j][k]);
		(*this)[j] = s * (e[j][i] + e[i][j]);
		(*this)[k] = s * (e[k][i] + e[i][k]);
	}
}































// MQuatConjugate -- Reverse the vector part and preserve the scalar component.
TQuat MQuatConjugate(const TQuat& q)
{
	float x = -q.x;
	float y = -q.y;
	float z = -q.z;
	float w = q.w;

	return TQuat(x, y, z, w);
}










































































































































































// Vu0QuatSlerp is a descriptive name for the inline VU0 sequence. No symbol names it.
inline void Vu0QuatSlerp(TQuat* result, const TQuat* p, const TQuat* q, float t)
{
	asm
	{
		.set noreorder
		lqc2 vf17, 0(p)
		vsubw.x vf2, vf0, vf0w
		lqc2 vf18, 0(q)
		vmul.xyzw vf20, vf17, vf18
		vmaxw.xyzw vf1, vf0, vf0w
		vmove.xyzw vf19, vf18
		vmulx.xyzw vf21, vf18, vf2x
		vadday.x ACC, vf20, vf20y
		vmaddaz.x ACC, vf1, vf20z
		vmaddw.x vf24, vf1, vf20w
		lui t1, 0x8000
		vmul.xyzw vf22, vf21, vf17
		pextlw t1, zero, t1
		qmfc2 t0, vf24
		and t0, t0, t1
		bne t0, t1, closest
		vadday.x ACC, vf22, vf22y
		nop
		vmaddaz.x ACC, vf1, vf22z
		vmaddw.x vf24, vf1, vf22w
		vmove.xyzw vf19, vf21
	closest:
		addi t2, zero, 0x3586
		addi t3, zero, 0x37bd
		pinteh t2, t2, t3
		vsuba.x ACC, vf1, vf24
		qmtc2 t2, vf3
		vmsub.x vf1, vf1, vf3
		mfc1 t4, t
		nop
		qmtc2 t4, vf25
		vsubx.w vf25, vf0, vf25x
		qmfc2 t0, vf1
		and t0, t0, t1
		bne t0, t1, spherical
		vmulax.xyzw ACC, vf19, vf25x
		nop
		beq zero, zero, done
		vmaddw.xyzw vf2, vf17, vf25w
		nop
	spherical:
		addi t0, zero, 16
		ctc2 t0, vi1
		qmfc2 t0, vf24
		nor t3, t1, t1
		and t3, t3, t0
		qmtc2 t3, vf1
		vminiw.x vf1, vf1, vf0w
		vaddw.z vf25, vf0, vf0w
		vmulx.xyzw vf29, vf0, vf0x
		vsubx.w vf4, vf0, vf1x
		vlqi.xyzw vf30, (vi1++)
		vlqi.xyzw vf31, (vi1++)
		and t2, t0, t1
		vsqrt Q, vf4w
		vmul.x vf2, vf1, vf1
		vmul.x vf3, vf1, vf30
		vaddaw.x ACC, vf0, vf30w
		vmaddaz.x ACC, vf1, vf30z
		vmadday.x ACC, vf2, vf30y
		vmadd.x vf5, vf2, vf3
		vsubw.x vf10, vf0, vf0w
		bne t2, t1, angle
		vmulq.x vf5, vf5, Q
		nop
		vadda.x ACC, vf0, vf31
		vmadd.x vf5, vf5, vf10
	angle:
		vmulx.xzw vf1, vf25, vf5x
		vaddax.xzw ACC, vf29, vf31x
		vmsubx.xzw vf2, vf25, vf5x
		addi t0, zero, 28
		ctc2 t0, vi1
		vmini.xyzw vf1, vf2, vf1
		vlqd.xyzw vf21, (--vi1)
		vmul.xzw vf2, vf1, vf1
		vlqd.xyzw vf20, (--vi1)
		vadda.xzw ACC, vf29, vf1
		vmul.xzw vf4, vf2, vf2
		vmul.xzw vf3, vf2, vf1
		vmuly.xzw vf25, vf1, vf21y
		vmulw.xzw vf29, vf1, vf21w
		vmul.xzw vf8, vf4, vf4
		vmul.xzw vf7, vf4, vf3
		vmulw.xzw vf11, vf3, vf20w
		vmaddax.xzw ACC, vf3, vf21x
		vmadda.xzw ACC, vf4, vf25
		vmaddaz.xzw ACC, vf7, vf21z
		vmadda.xzw ACC, vf8, vf29
		vmadd.xzw vf2, vf11, vf8
		vdiv Q, vf0w, vf2z
		vmulaw.xyzw ACC, vf17, vf2w
		vmaddx.xyzw vf2, vf19, vf2x
		vwaitq
		vmulq.xyzw vf2, vf2, Q
	done:
		sqc2 vf2, 0(result)
		.set reorder
	}
}








// MQuatSlerp -- Interpolate two quaternions on VU0. The fourth argument is unused.
TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool)
{
	TQuat qt;














































































































































































































































































































































































































































	Vu0QuatSlerp(&qt, &quat_p, &quat_q, t);











	return qt;
}



































































































// MQuatFromAxisAng -- Both overloads use the half-angle sine for the vector part.
TQuat MQuatFromAxisAng(float ang, const TVector& axis)
{
	float omega;
	omega = 0.5f * ang;
	float s = MSin(omega);
	return TQuat(s * axis.x, s * axis.y, s * axis.z, MCos(omega));
}
TQuat MQuatFromAxisAng(const TAxisAngle& aa)
{
	float omega;
	omega = 0.5f * aa.w;
	float s = MSin(omega);
	return TQuat(s * aa.x, s * aa.y, s * aa.z, MCos(omega));
}





TAxisAngle MAxisAngFromQuat(const TQuat& q) // NONMATCHING: inlined normalization and angle clamping
{
	TQuat qn(q);
	TAxisAngle axisAngle;

	qn.Normalize();

	if (qn.w <= -1.0f) qn.w = -1.0f;
	if (qn.w >= 1.0f) qn.w = 1.0f;

	float omega = MACos(qn.w);
	float s = MSin(omega);

	if (MAbs(s) > 1.0e-6f)
	{
		float invs = 1.0f / s;
		axisAngle.Set(qn.x * invs, qn.y * invs, qn.z * invs,
		              2.0f * omega);
	}
	else
	{
		axisAngle.Set(0.0f, 0.0f, 0.0f, 2.0f * omega);
	}

	return axisAngle;
}










// MQuatFromMatrix
TQuat MQuatFromMatrix(const TMatrix4& mat)
{
	TQuat q;
	q.Set(mat);

	return q;
}
// MMatrixFromQuat
TMatrix4 MMatrixFromQuat(const TQuat& q)
{
	TMatrix4 dst;
	q.MakeMatrix(dst);
	return dst;
}
// MQuatFromMatrix3 -- Only the basis rows participate in the conversion.
TQuat MQuatFromMatrix3(const TMatrix3& mat)
{
	TMatrix4 mat4;
	mat4.rx = mat.rx;
	mat4.ry = mat.ry;
	mat4.rz = mat.rz;

	return MQuatFromMatrix(mat4);
}
// MMatrixFromQuatConjugate -- Build the rotation matrix of the conjugate.
TMatrix4 MMatrixFromQuatConjugate(const TQuat& q)
{
	return MMatrixFromQuat(~q);
}
// MMatrix3FromQuat -- Extract the three basis rows.
TMatrix3 MMatrix3FromQuat(const TQuat& q)
{
	TMatrix4 tmp;
	q.MakeMatrix(tmp);

	TMatrix3 res;
	res.rx = tmp.rx;
	res.ry = tmp.ry;
	res.rz = tmp.rz;

	return res;
}
// MMatrixFromAxisAng
TMatrix4 MMatrixFromAxisAng(float ang, const TVector& axis)
{
	TQuat tempQuat = MQuatFromAxisAng(ang, axis);
	return MMatrixFromQuat(tempQuat);
}
// MMatrixFromRotTrans -- Write an affine transform with rotation q and translation r.
void MMatrixFromRotTrans(TMatrix4& mat, const TQuat& q, const TVector& r)
{
	float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz, den;

	if (q.w == 1.0f && q.x == 0.0f && q.y == 0.0f && q.z == 0.0f)
	{
		mat.Identity();
	}
	else
	{


		den = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;

		s = (0.0f == den) ? 1.0f : 2.0f / den;

		xs = q.x * s; ys = q.y * s; zs = q.z * s;
		wx = q.w * xs; wy = q.w * ys; wz = q.w * zs;
		xx = q.x * xs; xy = q.x * ys; xz = q.x * zs;
		yy = q.y * ys; yz = q.y * zs; zz = q.z * zs;

		mat.rx.x = 1.0f - (yy + zz);
		mat.rx.y = xy - wz;
		mat.rx.z = xz + wy;

		mat.ry.x = xy + wz;
		mat.ry.y = 1.0f - (xx + zz);
		mat.ry.z = yz - wx;

		mat.rz.x = xz - wy;
		mat.rz.y = yz + wx;
		mat.rz.z = 1.0f - (xx + yy);
	}

	mat.rl = r;
}










void MQuatScale(TQuat& out, const TQuat& q, float scale) // NONMATCHING: length register allocation and instruction scheduling
{


	if (1.0f == scale)
	{
		out = q;
		return;
	}

	float lenCurSq = q.x * q.x + q.y * q.y + q.z * q.z;


	if (lenCurSq == 0.0f)
	{
		out.x = out.y = out.z = 0.0f;
		out.w = 1.0f;
		return;
	}
	float qAng_2 = MACos(q.w);
	qAng_2 *= scale;

	float w = MCos(qAng_2);
	float len = 1.0f - w;
	float lenSq = len * len;
	float ratioSq = lenSq / lenCurSq;
	float ratio = MSqrt(ratioSq);

	out.x = q.x * ratio;
	out.y = q.y * ratio;
	out.z = q.z * ratio;
	out.w = w;
}
