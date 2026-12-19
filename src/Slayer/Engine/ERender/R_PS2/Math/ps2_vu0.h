#ifndef PS2_VU0_H
#define PS2_VU0_H
#include <eetypes.h>
void Vu0CalSinCos(float* r, float a);
// Vu0Sine -- Return the sine lane from the aligned result buffer.
inline float Vu0Sine(float a)
{
	static float r[4] __attribute__((aligned(16)));
	Vu0CalSinCos(r, a);
	return r[0];
}
// Vu0Cosine -- Return the cosine lane from the aligned result buffer.
inline float Vu0Cosine(float a)
{
	static float r[4] __attribute__((aligned(16)));
	Vu0CalSinCos(r, a);
	return r[1];
}
// Vu0SinCos -- Copy both trigonometric results from the shared calculation.
inline void Vu0SinCos(float a, float* s, float* c)
{
	static float r[4] __attribute__((aligned(16)));
	Vu0CalSinCos(r, a);
	*s = r[0];
	*c = r[1];
}
// The projection setup uses the tangent of each field of view.
inline float Vu0Tangent(float a)
{
	static float r[4] __attribute__((aligned(16)));
	Vu0CalSinCos(r, a);
	return r[0] / r[1];
}




































// Vu0CalSinCos -- Evaluate sine and cosine together in the first two lanes.
void Vu0CalSinCos(float* r, float a) // ORIGINAL-ASM
{
	static float ks[8] __attribute__((aligned(16))) = { 1.57079637f, -0.15915494f, 12582912.0f, -76.574959f, -41.341675f, 81.602226f, 39.710659f, 6.283185f };
	static float kf[4] __attribute__((aligned(16))) = { 0.5f, 0.25f, 0.0f, 0.0f };
	float* pS = ks, *pF = kf;
	asm
	{
		.set noreorder
		mfc1 t0, a
		qmtc2 t0, vf10
		vaddx.xy vf1, vf0, vf10x

		lqc2 vf7, 0(pS)
		lqc2 vf8, 16(pS)
		lqc2 vf9, 0(pF)

		vsubx.xz vf1, vf1, vf7x
		vabs.xyzw vf1, vf1
		vmaxw.xyzw vf2, vf0, vf0w
		vmulay.xyzw ACC, vf1, vf7y
		vmsubaz.xyzw ACC, vf2, vf7z
		vmaddaz.xyzw ACC, vf2, vf7z
		vmsubay.xyzw ACC, vf1, vf7y
		vmsubx.xyzw vf1, vf2, vf9x
		vabs.xyzw vf1, vf1
		vsuby.xyzw vf1, vf1, vf9y

		vmul.xyzw vf2, vf1, vf1
		vmulw.xyzw vf6, vf1, vf7w
		vmulx.xyzw vf4, vf1, vf8x
		vmuly.xyzw vf5, vf1, vf8y
		vmul.xyzw vf3, vf2, vf2
		vmul.xyzw vf6, vf6, vf2
		vmula.xyzw ACC, vf4, vf2
		vmulz.xyzw vf4, vf1, vf8z
		vmul.xyzw vf2, vf3, vf3
		vmadda.xyzw ACC, vf6, vf3
		vmadda.xyzw ACC, vf5, vf3
		vmaddaw.xyzw ACC, vf1, vf8w
		vmadd.xyzw vf1, vf4, vf2

		sqc2 vf1, 0(r)
		.set reorder
	}




}
// No symbol names the inline VU0 helpers below. Their names describe the operations.
// Both operands are four aligned rows. All rows are loaded before the first store.
inline void Vu0MatrixMul(void* dst, const void* a, const void* b)
{
	asm
	{
		lqc2 vf1, 0(a)
		lqc2 vf5, 0(b)
		lqc2 vf6, 16(b)
		lqc2 vf7, 32(b)
		lqc2 vf8, 48(b)
		lqc2 vf2, 16(a)
		lqc2 vf3, 32(a)
		lqc2 vf4, 48(a)
		vmulax.xyzw ACC, vf5, vf1x
		vmadday.xyzw ACC, vf6, vf1y
		vmaddaz.xyzw ACC, vf7, vf1z
		vmaddw.xyzw vf1, vf8, vf1w
		vmulax.xyzw ACC, vf5, vf2x
		vmadday.xyzw ACC, vf6, vf2y
		vmaddaz.xyzw ACC, vf7, vf2z
		vmaddw.xyzw vf2, vf8, vf2w
		vmulax.xyzw ACC, vf5, vf3x
		vmadday.xyzw ACC, vf6, vf3y
		vmaddaz.xyzw ACC, vf7, vf3z
		vmaddw.xyzw vf3, vf8, vf3w
		vmulax.xyzw ACC, vf5, vf4x
		vmadday.xyzw ACC, vf6, vf4y
		vmaddaz.xyzw ACC, vf7, vf4z
		vmaddw.xyzw vf4, vf8, vf4w
		sqc2 vf1, 0(dst)
		sqc2 vf2, 16(dst)
		sqc2 vf3, 32(dst)
		sqc2 vf4, 48(dst)
	}
}
// Vu0Identity -- Rotate the constant unit vector to obtain the four identity rows.
inline void Vu0Identity(void* dst)
{
	asm
	{
		.set noreorder
		vmr32.xyzw vf5, vf0
		vmr32.xyzw vf6, vf5
		vmr32.xyzw vf7, vf6
		sqc2 vf0, 48(dst)
		sqc2 vf5, 32(dst)
		sqc2 vf6, 16(dst)
		sqc2 vf7, 0(dst)
	}
}

// Evaluate the VU0 acos polynomial on |a|, then reflect negative inputs about pi/2.
inline void Vu0ACos(float* result, float a)
{
	asm
	{
		.set noreorder
		addi t0, zero, 16
		ctc2 t0, vi1
		lui t1, 0x8000
		mfc1 t0, a
		nor t3, t1, t1
		and t3, t3, t0
		qmtc2 t3, vf1
		vminiw.x vf1, vf1, vf0w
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
		beq t2, zero, positive
		vmulq.x vf5, vf5, Q
		nop
		vadda.x ACC, vf0, vf31
		vmadd.x vf5, vf5, vf10
positive:
		qmfc2 t0, vf5
		sw t0, 0(result)
	}
}

// Negate all four lanes, including the angle component.
inline u_long128 Vu0Negate4(const void* source)
{
	u_long128 result;
	asm
	{
		lqc2 vf4, 0(source)
		vmulx.xyzw vf5, vf0, vf0x
		vsub.xyzw vf4, vf5, vf4
		qmfc2 result, vf4
	}
	return result;
}

// Scale a complete homogeneous row by one component of the scale vector.
inline void Vu0Scale4(void* row, float scale)
{
	asm
	{
		lqc2 vf4, 0(row)
		mfc1 t0, scale
		qmtc2 t0, vf6
		vmulx.xyzw vf4, vf4, vf6x
		sqc2 vf4, 0(row)
	}
}

// Transform a point by four aligned rows: the last row is weighted by vf0's w (one).
inline void Vu0TransformPoint4(void* dst, const void* matrix, const void* point)
{
	asm
	{
		lqc2 vf1, 0(point)
		lqc2 vf2, 0(matrix)
		lqc2 vf3, 16(matrix)
		lqc2 vf4, 32(matrix)
		lqc2 vf5, 48(matrix)
		vmulax.xyzw ACC, vf2, vf1x
		vmadday.xyzw ACC, vf3, vf1y
		vmaddaz.xyzw ACC, vf4, vf1z
		vmaddw.xyzw vf1, vf5, vf0w
		sqc2 vf1, 0(dst)
	}
}

// The DMA command and VU0 input share these views of a single quadword.
class qwd128
{
public:
	union
	{
		u_long128 ul128;
		unsigned long ul64[2];
		unsigned int ui32[4];
		float fl32[4];
		unsigned short ui16[8];
	};
};

#endif
