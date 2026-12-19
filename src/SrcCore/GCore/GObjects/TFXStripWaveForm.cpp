#include "TFXStripWaveForm.h"
#include "InstanceManager.h"
#include <limits.h>














TFXStripWaveFormTemplate::TFXStripWaveFormTemplate()
	: m_segments(10), m_joinTime(0.0f), m_stripWidth(30.0f, 0.0f), m_collide(false)

{
}



void TFXStripWaveFormTemplate::Prop_Serialize(TScriptDef* pDef)
{
	TFXStripTemplate::Prop_Serialize(pDef);

	if (pDef->_fl_Prop_Group_Begin("Wave Form", this, 0, __FILE__, __LINE__))
	{
		TProperty* pProperty = pDef->_fl_Prop_AddModGrp("Width", m_stripWidth, 0, __FILE__, __LINE__); pProperty->nSlayEdPropType = 2; // pProperty: not in the debug info
		pDef->Prop_AddInt("Segments", m_segments, 0, 0, INT_MAX)->nSlayEdPropType = 2;
		pDef->Prop_AddFlt("Join Time", m_joinTime, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
		pDef->__Prop_Group_End();
	}
	if (pDef->_fl_Prop_Group_Begin("Wave Form Binds", this, 0, __FILE__, __LINE__))
	{
		for (int ii = 0, iTotal = GetBindingCount(); ii < iTotal; ii++)
		{
			pDef->_fl_Prop_Group_Begin(GetBindingName(ii), this, 0, __FILE__, __LINE__);
			pDef->Prop_AddFlt("X", m_vDefaultBindOffsets[ii].x, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
			pDef->Prop_AddFlt("Y", m_vDefaultBindOffsets[ii].y, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
			pDef->Prop_AddFlt("Z", m_vDefaultBindOffsets[ii].z, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
			pDef->__Prop_Group_End();
		}
		pDef->__Prop_Group_End();
	}
	pDef->Prop_AddBool("Collide?", m_collide, 0);
}



void TFXStripWaveFormTemplate::Serialize(TArchive& aArchive)
{
	m_stripWidth.Serialize(aArchive);
	aArchive << m_segments;
	aArchive << m_joinTime;


	TFXStripTemplate::Serialize(aArchive);
}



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
