#include "TFXStripMotionTrail.h"














TFXStripMotionTrailTemplate::TFXStripMotionTrailTemplate() // NONMATCHING: needs TModVectorAttribute in TModAttribute.h
	: m_subsPerFrame(4)

{
}



// UNWRITTEN: void TFXStripMotionTrailTemplate::Prop_Serialize(TScriptDef* pDef)
// {
//   int ii;
//   int iTotal;


















// }



// UNWRITTEN: void TFXStripMotionTrailTemplate::Serialize(TArchive& aArchive)
// {




// }



TFXStripInstance* TFXStripMotionTrailTemplate::CreateInstance() const
{
	return new TFXStripMotionTrail((TFXStripMotionTrailTemplate*)this);
}

























const char* TFXStripMotionTrailTemplate::GetBindingName(int index) const
{
	switch (index)
	{
	case 1: return "Tip";
	case 0: return "Base";
	}
	return 0;
}



bool TFXStripMotionTrailTemplate::SetDefaultBinding(int nIndex, const TVector& vPosition)
{
	bool bReturn = false;
	if (nIndex >= 0 && nIndex < 2)
	{
		m_vDefaultBindOffsets[nIndex] = vPosition;
		bReturn = true;
	}
	return bReturn;
}



bool TFXStripMotionTrailTemplate::GetDefaultBinding(int nIndex, TVector& vPosition) const
{
	bool bReturn = false;
	if (nIndex >= 0 && nIndex < 2)
	{
		vPosition = m_vDefaultBindOffsets[nIndex];
		bReturn = true;
	}
	return bReturn;
}






















bool TFXStripMotionTrail::Init(TFXTemplate* pTemplate)
{
	return TFXStripInstance::Init(pTemplate);
}





int TFXStripMotionTrail::Tick(float elapsed, IGroupEntity* pParent)
{
	TFXStripInstance::Tick(elapsed, pParent);

	if (IsActive())
	{















		for (int i = 0; i < m_numPrevSegs; ++i)
		{
			m_prevSegs[i].m_lifetime -= elapsed;
		}
	}

	UpdateTrail();
	return 1;
}



int TFXStripMotionTrail::Render(const TMatrix4& cameraPos, const TMatrix4& objectPos, float fade, const TGRenderParams& params)
{
	UpdateTrail();
	UpdateStrip(0.0f);
	return TFXStripInstance::Render(cameraPos, objectPos, fade, params);
}



void TFXStripMotionTrail::Trigger()
{
	if (m_aCurrentState == 5)
		return;

	TFXInstance::ChangeState(2, 0.0f);
	Reset();
}



void TFXStripMotionTrail::UnTrigger()
{
	TFXInstance::ChangeState(3, 0.0f);
}



void TFXStripMotionTrail::Reset()
{
	TFXStripInstance::Reset();
	m_timeElapsed = 0.0f;
	m_insertDegenerate = true;
	m_numPrevSegs = 0;
}



bool TFXStripMotionTrail::GetBinding(int index, TGObjectBind& binding) const
{
	switch (index)
	{
	case 0: binding = m_srcBind; return true;
	case 1: binding = m_dstBind; return true;
	}
	return false;
}



bool TFXStripMotionTrail::GetBinding(int index, TGObjectBind** pBinding)
{
	switch (index)
	{
	case 0: *pBinding = &m_srcBind; return true;
	case 1: *pBinding = &m_dstBind; return true;
	}
	return false;
}




bool TFXStripMotionTrail::SetBinding(int index, const TGObjectBind& binding)
{
	switch (index)
	{
	case 0: m_srcBind = binding; return true;
	case 1: m_dstBind = binding; return true;
	}
	return false;
}



// UNWRITTEN: unsigned char TFXStripMotionTrail::GetEndFrameSegment(TStripSegment& seg) const
// {
//   TVector src;
//   TVector dst;
//   TRGBA rgbSegment;














// }



// UNWRITTEN: void TFXStripMotionTrail::UpdateTrail()
// {
//   TRGBA rgbSegment;
//   TVector src;
//   TVector dst;
//   TVector midPoint;
//   TStripSegment newPoint;
//   TStripSegment& a;
//   TStripSegment& b;
//   TStripSegment& c;
//   TStripSegment& d;
//   int subs;
//   TRGBA rgbSegment;
//   int i;
//   float t;
//   TStripSegment subPoint;



















































































































// }
