#ifndef PS2STDMATHVECTOR_H
#define PS2STDMATHVECTOR_H

























































inline TVector& TVector::operator*=(float f) // ORIGINAL-ASM
{
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		mfc1 t0, f
		qmtc2 t0, vf6
		vmulx.xyzw vf4, vf4, vf6x
		sqc2 vf4, 0(this)
	}
	return *this;
}























































inline TVector TVector::operator*(float f) const // ORIGINAL-ASM
{
	u_long128 result;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		mfc1 t0, f
		qmtc2 t0, vf6
		vmulx.xyzw vf4, vf4, vf6x
		qmfc2 result, vf4
	}
	return result;
}







inline TVector TVector::operator-() const // ORIGINAL-ASM
{
	u_long128 v;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		vsub.xyz vf4, vf0, vf4
		qmfc2 v, vf4
	}
	return v;
}



inline TVector TVector::operator+(const TVector& v1) const // ORIGINAL-ASM
{
	u_long128 v;
	const TVector* ptr_v1 = &v1;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		lqc2 vf5, 0(ptr_v1)
		vadd.xyzw vf4, vf4, vf5
		qmfc2 v, vf4
	}
	return v;
}


inline TVector TVector::operator-(const TVector& v1) const // ORIGINAL-ASM
{
	u_long128 v;
	const TVector* ptr_v1 = &v1;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		lqc2 vf5, 0(ptr_v1)
		vsub.xyzw vf4, vf4, vf5
		qmfc2 v, vf4
	}
	return v;
}




inline TVector TVector::operator*(const TVector& v1) const // ORIGINAL-ASM
{
	u_long128 v;
	const TVector* ptr_v1 = &v1;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		lqc2 vf5, 0(ptr_v1)
		vmul.xyzw vf4, vf4, vf5
		qmfc2 v, vf4
	}
	return v;
}






















































inline TVector& TVector::operator+=(const TVector& v1) // ORIGINAL-ASM
{
	const TVector* ptr_v1 = &v1;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		lqc2 vf5, 0(ptr_v1)
		vadd.xyzw vf4, vf4, vf5
		sqc2 vf4, 0(this)
	}
	return *this;
}


inline TVector& TVector::operator-=(const TVector& v1) // ORIGINAL-ASM
{
	const TVector* ptr_v1 = &v1;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		lqc2 vf5, 0(ptr_v1)
		vsub.xyzw vf4, vf4, vf5
		sqc2 vf4, 0(this)
	}
	return *this;
}





































































































inline float TVector::LengthSquared() const // ORIGINAL-ASM
{
	float result;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		vmul.xyzw vf5, vf4, vf4
		vaddy.x vf5, vf5, vf5y
		vaddz.x vf5, vf5, vf5z
		qmfc2 a2, vf5
		mtc1 a2, result
	}
	return result;
}














































































inline float Dot(const TVector& v1, const TVector& v2) // ORIGINAL-ASM
{
	float result;
	const TVector* ptr_v1 = &v1;
	const TVector* ptr_v2 = &v2;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(ptr_v1)
		lqc2 vf5, 0(ptr_v2)
		vmul.xyzw vf5, vf4, vf5
		vaddy.x vf5, vf5, vf5y
		vaddz.x vf5, vf5, vf5z
		qmfc2 a2, vf5
		mtc1 a2, result
	}
	return result;
}

inline TVector Cross(const TVector& p1, const TVector& p2) // ORIGINAL-ASM
{
	u_long128 result;
	const TVector* ptr_p1 = &p1;
	const TVector* ptr_p2 = &p2;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(ptr_p1)
		lqc2 vf5, 0(ptr_p2)
		vopmula.xyz ACC, vf4, vf5
		vopmsub.xyz vf4, vf5, vf4
		vsubw.w vf4, vf4, vf4w
		qmfc2 result, vf4
	}
	return result;
}































inline float TVector::Normalize() // ORIGINAL-ASM
{
	float result;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		vmul.xyzw vf5, vf4, vf4
		vaddy.x vf5, vf5, vf5y
		vaddz.x vf5, vf5, vf5z
		qmfc2 a2, vf5
		vrsqrt Q, vf0w, vf5x
		mtc1 a2, result
		sqrt.s result, result
		vwaitq
		vmulq.xyz vf4, vf4, Q
		sqc2 vf4, 0(this)
	}
	return result;
}





inline TVector TVector::Normal() const // ORIGINAL-ASM
{
	u_long128 v;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		vmul.xyzw vf5, vf4, vf4
		vaddy.x vf5, vf5, vf5y
		vaddz.x vf5, vf5, vf5z
		vrsqrt Q, vf0w, vf5x
		vwaitq
		vmulq.xyzw vf4, vf4, Q
		qmfc2 v, vf4
	}
	return v;
}

































































inline float TVector::Length() const // ORIGINAL-ASM
{
	float result;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		vmul.xyzw vf5, vf4, vf4
		vaddy.x vf5, vf5, vf5y
		vaddz.x vf5, vf5, vf5z
		qmfc2 a2, vf5
		mtc1 a2, result
		sqrt.s result, result
	}

	return result;
}

inline TVector TVector::operator/(float f) const // ORIGINAL-ASM
{
	u_long128 result;
	float divisor = f;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		mfc1 t0, divisor
		qmtc2 t0, vf6
		vdiv Q, vf0w, vf6x
		vwaitq
		vmulq.xyzw vf4, vf4, Q
		qmfc2 result, vf4
	}
	return result;
}

inline TVector& TVector::operator/=(float f) // ORIGINAL-ASM
{
	float divisor = f;
	asm volatile
	{
		.set noreorder
		lqc2 vf4, 0(this)
		mfc1 t0, divisor
		qmtc2 t0, vf6
		vdiv Q, vf0w, vf6x
		vwaitq
		vmulq.xyzw vf4, vf4, Q
		sqc2 vf4, 0(this)
	}
	return *this;
}

#endif
