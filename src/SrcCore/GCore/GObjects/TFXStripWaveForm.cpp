#include "TFXStripWaveForm.h"
















TFXStripWaveFormTemplate::TFXStripWaveFormTemplate() // NONMATCHING: needs TModAttribute in TModAttribute.h
	: m_segments(10), m_joinTime(0.0f), m_collide(false)

{
}



// UNWRITTEN: void TFXStripWaveFormTemplate::Prop_Serialize(TScriptDef* pDef)
// {
//   int ii;
//   int iTotal;




















// }



// UNWRITTEN: void TFXStripWaveFormTemplate::Serialize(TArchive& aArchive)
// {






// }



const char* TFXStripWaveFormTemplate::GetBindingName(int index) const
{
	switch (index)
	{
	case 0: return "Source";
	case 1: return "Destination";
	}
	return 0;
}



bool TFXStripWaveFormTemplate::SetDefaultBinding(int nIndex, const TVector& vPosition)
{
	bool bReturn = false;
	if (nIndex >= 0 && nIndex < 2)
	{
		m_vDefaultBindOffsets[nIndex] = vPosition;
		bReturn = true;
	}
	return bReturn;
}



bool TFXStripWaveFormTemplate::GetDefaultBinding(int nIndex, TVector& vPosition) const
{
	bool bReturn = false;
	if (nIndex >= 0 && nIndex < 2)
	{
		vPosition = m_vDefaultBindOffsets[nIndex];
		bReturn = true;
	}
	return bReturn;
}











TFXStripInstance* TFXStripWaveFormTemplate::CreateInstance() const
{
	return new TFXStripWaveForm((TFXStripWaveFormTemplate*)this);
}


































bool TFXStripWaveForm::Init(TFXTemplate* pTemplate)
{
	if (!TFXStripInstance::Init(pTemplate))
		return false;

	Reset();

	return true;
}



// UNWRITTEN: void TFXStripWaveForm::Reset()
// {
//   float fSegmentWidth;
//   TRGBA rgbSegment;
//   int i;







// }



// UNWRITTEN: void TFXStripWaveForm::UpdateStrip(float elapsed)
// {
//   float lenRatio;
//   TVector src;
//   TVector dst;
//   TVector dir;
//   float stripLen;
//   TCollision coll;
//   unsigned char result;
//   int i;
//   int nSegs;
//   iterator walk;
//   float segRatio;



































// }



void TFXStripWaveForm::Trigger()
{
	TFXStripInstance::Trigger();




	m_joinTimeLeft = m_waveProps->m_joinTime;
}



bool TFXStripWaveForm::CheckDeletion() // NONMATCHING: persistence guard branches differ
{
	if (TFXStripInstance::CheckDeletion())
		return true;



	return !m_persistent && m_totalSegsCreated > 0 && !IsActive();



}



bool TFXStripWaveForm::GetBinding(int index, TGObjectBind& binding) const
{
	switch (index)
	{
	case 0: binding = m_srcBind; return true;
	case 1: binding = m_dstBind; return true;
	}
	return false;
}



bool TFXStripWaveForm::GetBinding(int index, TGObjectBind** pBinding)
{
	switch (index)
	{
	case 0: *pBinding = &m_srcBind; return true;
	case 1: *pBinding = &m_dstBind; return true;
	}
	return false;
}



bool TFXStripWaveForm::SetBinding(int index, const TGObjectBind& binding)
{
	switch (index)
	{
	case 0: m_srcBind = binding; return true;
	case 1: m_dstBind = binding; return true;
	}
	return false;
}
