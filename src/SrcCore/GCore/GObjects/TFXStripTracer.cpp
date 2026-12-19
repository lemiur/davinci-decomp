#include "TFXStripTracer.h"
// MVectorLerp -- out = from + (to - from) * t on VU0.
static inline void MVectorLerp(TVector& out, const TVector& from, const TVector& to, float t) // ORIGINAL-ASM: VU0 interpolation; SHH's name
{
	TVector* ptr_out = &out; const TVector* ptr_from = &from; const TVector* ptr_to = &to;
	asm volatile {
		.set noreorder
		lqc2 vf4, 0(ptr_from)
		lqc2 vf5, 0(ptr_to)
		mfc1 t0, t
		qmtc2 t0, vf6
		vsub.xyzw vf7, vf5, vf4
		vmulaw.xyzw ACC, vf4, vf0w
		vmaddx.xyzw vf8, vf7, vf6x
		sqc2 vf8, 0(ptr_out)
	}
}
TFXStripInstance* TFXStripTracerTemplate::CreateInstance() const
{
	return new TFXStripTracer((TFXStripTracerTemplate*)this);
}









bool TFXStripTracer::Init(TFXTemplate* pTemplate)
{
	if (!TFXStripInstance::Init(pTemplate))
		return false;

	ResetTracer();
	return true;
}



void TFXStripTracer::UpdateStrip(float elapsed) // NONMATCHING: retail materializes the clamp's 0.0f before its 1.0f, as in TFXStripInstance::UpdateStrip
{
	bool anyAlive = false;
	for (TCircularArray<TStripSegment>::iterator it = m_segList.Begin(); it != m_segList.End(); ++it)
	{
		TStripSegment& seg = *it;
		seg.m_lifetime -= elapsed;
		seg.m_color.a = MClamp(seg.m_lifetime / m_props->m_segLifetime, 0.0f, 1.0f);
		if (seg.m_lifetime > 0.0f)
			anyAlive = true;
	}

	if (!anyAlive)
	{
		UnTrigger();
	}
}

void TFXStripTracer::Reset()
{
	TFXStripInstance::Reset();
	ResetTracer();
}



bool TFXStripTracer::ResetTracer()
{
	while (!m_segList.IsEmpty())
		m_segList.Pop();

	int numSegments = m_tracerProps->m_numSegments;

	for (int i = 0; i < numSegments; i++)
	{
		float t = (float)i / (float)(numSegments - 1);
		TVector pos;
		MVectorLerp(pos, m_tracerProps->m_startPos, m_tracerProps->m_endPos, t);

		TStripSegment newPoint;
		newPoint.m_tip = pos;
		newPoint.m_color = TRGBA(1.0f, 1.0f, 1.0f, 1.0f);
		newPoint.m_width = m_tracerProps->m_stripWidth;
		newPoint.m_lifetime = MSqrt(t) * m_props->m_segLifetime;

		PushNewSegment(newPoint);
	}

	return true;
}
