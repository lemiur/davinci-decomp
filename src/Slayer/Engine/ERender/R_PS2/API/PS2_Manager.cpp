#include "RenderInterface.h"










// UNWRITTEN: unsigned int TIF_Render_Implement::Query_UniqueDeviceID() { }

// UNWRITTEN: TIF_Render_Implement::TIF_Render_Implement()
// {
//   int ii;








































// }

// UNWRITTEN: TIF_Render_Implement::~TIF_Render_Implement()
// {










// }




// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_SetupDevice(const TDeviceSettings&)
// {



















// }












// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_GetPolyProfile(TProfilePoly*, bool) { }


// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_SelectDevice(int, void*, void*)
// {




// }





// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_PersistDisplay() { }

// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_SetWindow(const TRectangle*, bool)
// {





















// }

// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_SetFullScreen(int idx, bool clearEntireVram)
// {



























// }




// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_SetRenderTarget(TRRenderTarget&) { }




// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_GetRenderTarget(TRRenderTarget&) { }



// UNWRITTEN: void TIF_Render_Implement::Mgr_ReleaseRenderTarget(TRRenderTarget&) { }



// UNWRITTEN: void TIF_Render_Implement::Mgr_CreateBlurTexture() { }





// UNWRITTEN: unsigned char TIF_Render_Implement::Mgr_Active(bool) { }



// UNWRITTEN: void TIF_Render_Implement::SetRenderMesh_Scale(float) { }





// UNWRITTEN: void TIF_Render_Implement::Mgr_DriverStats(bool mode) { }






void PS2Powf(float* pRetVal, float x, float pwr) // MATCH-PENDING: R18, VU0 power approximation needs review in config/rules.tsv
{
	if (x == 0.0f)
	{
		*pRetVal = 0.0f; // QUIRK: zero base takes precedence over a zero exponent.
		return;

	}
	if (pwr == 0.0f)
	{
		*pRetVal = 1.0f;
		return;
	}
	if (pwr == 1.0f)
	{
		*pRetVal = x;
		return;
	}
	// VU0 constants at vector 21 hold the log and exponential coefficients.
	asm
	{
		.set noreorder
		// CW reverses the vector sources of vadda.x and vmsuba.x.


		addi t6, zero, 21
		mfc1 t0, x

		ctc2 t6, vi1
		mfc1 t1, pwr

		lui t2, 0x8000
		pcpyld t3, t1, t0
		vlqi.xyzw vf29, (vi1++)
		qmtc2 t1, vf1
		qmtc2 t3, vf2
		vftoi0.xyzw vf3, vf1
		vabs.xz vf2, vf2
		vaddw.y vf2, vf0, vf0w
		lui t4, 0x80
		qmfc2 t3, vf3
		vitof0.xy vf3, vf3
		vsubw.x vf5, vf2, vf0w
		vaddx.w vf5, vf0, vf2x
		vitof0.xy vf4, vf2
		qmfc2 t5, vf3
		andi t3, t3, 0x1
		addi t4, t4, -1
		sll t3, t3, 31
		vdiv Q, vf5x, vf5w
		and t4, t0, t4
		srl t6, t0, 23
		and t0, t0, t3
		beq t5, t1, integerPower
		and t1, t1, t3
		beq zero, zero, logarithm
		vmulw.x vf1, vf1, vf29w
	integerPower:
		beq t4, zero, powerOfTwo
		vmulw.x vf1, vf1, vf29w
	logarithm:
		andi t6, t6, 0xff
		addi t7, t6, -127
		pcpyld t6, t7, t6
		vmaxw.xyzw vf31, vf0, vf0w
		qmtc2 t6, vf6
		vitof0.xz vf6, vf6
		vmulax.xyzw ACC, vf4, vf29x
		vaddq.x vf8, vf0, Q
		addi t2, t7, -1
		addi t3, t7, 1
		beq t2, zero, nearOne
		vmsub.x vf7, vf31, vf6
		beq t7, zero, nearOne
		vmuly.z vf6, vf6, vf29y
		beq t3, zero, nearOne
		vmul.x vf12, vf7, vf7

		vlqi.xyzw vf10, (vi1++)
		vlqi.xyzw vf11, (vi1++)
		vadda.x ACC, vf0, vf7
		vmul.x vf14, vf12, vf12
		vmul.x vf13, vf12, vf7
		vmsuba.x ACC, vf12, vf10
		vmuly.x vf27, vf7, vf11y
		vmul.x vf18, vf14, vf14
		vmul.x vf15, vf13, vf12
		vmul.x vf16, vf13, vf13
		vmadday.x ACC, vf13, vf10y
		vmsubaz.x ACC, vf14, vf10z
		vmaddaw.x ACC, vf15, vf10w
		vmsubax.x ACC, vf16, vf11x
		vmadda.x ACC, vf16, vf27
		vmsubaz.x ACC, vf18, vf11z
		vmaddz.x vf2, vf31, vf6z
		nop
		beq zero, zero, exponential
		nop
	nearOne:
		vmul.x vf12, vf8, vf8
		vadda.x ACC, vf0, vf8
		vadd.x vf1, vf1, vf1
		vlqi.xyzw vf10, (vi1++)
		vmul.x vf13, vf8, vf12
		vmul.x vf14, vf12, vf12
		vlqi.xyzw vf11, (vi1++)
		vmulw.x vf25, vf8, vf10w
		vmadday.x ACC, vf13, vf10y
		vmul.x vf17, vf14, vf13
		vmul.x vf18, vf14, vf14
		vmulw.x vf26, vf8, vf11w
		vmadda.x ACC, vf14, vf25
		vmul.x vf21, vf17, vf14
		vmadday.x ACC, vf17, vf11y
		vmadda.x ACC, vf18, vf26
		vmaddz.x vf2, vf21, vf29z
	exponential:
		vmul.xyzw vf2, vf2, vf1
		vftoi0.xyzw vf3, vf2
		vitof0.xyzw vf4, vf3
		qmfc2 t2, vf3
		vsub.x vf1, vf2, vf4
		vlqi.xyzw vf10, (vi1++)
		vlqi.xyzw vf11, (vi1++)
		vaddaw.x ACC, vf0, vf0w
		vmul.x vf2, vf1, vf1
		vmulz.x vf13, vf1, vf10z
		vmulx.x vf15, vf1, vf11x
		vmadda.x ACC, vf1, vf10
		vmul.x vf4, vf2, vf2
		vmadday.x ACC, vf2, vf10y
		vmadda.x ACC, vf2, vf13
		vmulz.x vf17, vf1, vf11z
		vmul.x vf6, vf4, vf2
		vmul.x vf8, vf4, vf4
		vmaddaw.x ACC, vf4, vf10w
		vmadda.x ACC, vf4, vf15
		vmadday.x ACC, vf6, vf11y
		vmadda.x ACC, vf6, vf17
		vmaddw.x vf2, vf8, vf11w
		sll t2, t2, 23
		qmfc2 t3, vf2
		beq zero, zero, applySign
		add t2, t2, t3
	powerOfTwo:
		vsubw.z vf3, vf2, vf0w
		vmulax.z ACC, vf2, vf4x
		vmsuby.z vf5, vf3, vf4y
		beq t1, zero, positivePower
		vftoi0.z vf2, vf5
		vdiv Q, vf0w, vf2z
		vwaitq
		vaddq.x vf2, vf0, Q
		beq zero, zero, applySign
		qmfc2 t2, vf2
	positivePower:
		vaddz.x vf2, vf0, vf2z
		qmfc2 t2, vf2
	applySign:
		or t2, t2, t0
		sw t2, 0(pRetVal)
		.set reorder
	}


}
