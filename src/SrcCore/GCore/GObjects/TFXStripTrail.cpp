#include "TFXStripTrail.h"
#include "InstanceManager.h"













TFXStripTrailTemplate::TFXStripTrailTemplate()
	: m_stripWidth(30.0f, 0.0f), m_maxSegLength(12.0f)

{
}



TFXStripInstance* TFXStripTrailTemplate::CreateInstance() const
{
	return new TFXStripTrail((TFXStripTrailTemplate*)this);
}



void TFXStripTrailTemplate::Prop_Serialize(TScriptDef* pDef)
{
	TFXStripTemplate::Prop_Serialize(pDef);


	if (pDef->_fl_Prop_Group_Begin("Trail", this, 0, __FILE__, __LINE__))
	{
		pDef->_fl_Prop_AddModGrp("Width", m_stripWidth, 0, __FILE__, __LINE__);
		pDef->Prop_AddFlt("Maximum Segment Length", m_maxSegLength, 0, 0.0f, 1.0e38f);
		pDef->__Prop_Group_End();
	}
	if (pDef->_fl_Prop_Group_Begin("Trail Binds", this, 0, __FILE__, __LINE__))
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
}



void TFXStripTrailTemplate::Serialize(TArchive& aArchive)
{
	aArchive << m_maxSegLength;
	m_stripWidth.Serialize(aArchive);

	TFXStripTemplate::Serialize(aArchive);
}





const char* TFXStripTrailTemplate::GetBindingName(int index) const
{
	return index == 0 ? "Leading Tip" : 0;

}



bool TFXStripTrailTemplate::SetDefaultBinding(int nIndex, const TVector& vPosition)
{
	bool bReturn = false;
	if (nIndex >= 0 && nIndex < 1)
	{
		m_vDefaultBindOffsets[nIndex] = vPosition;
		bReturn = true;
	}
	return bReturn;
}



bool TFXStripTrailTemplate::GetDefaultBinding(int nIndex, TVector& vPosition) const
{
	bool bReturn = false;
	if (nIndex >= 0 && nIndex < 1)
	{
		vPosition = m_vDefaultBindOffsets[nIndex];
		bReturn = true;
	}
	return bReturn;
}
















bool TFXStripTrail::Init(TFXTemplate* pTemplate)
{
	if (!TFXStripInstance::Init(pTemplate))
		return false;


	if (m_props)
	{
		TVector vBindPos;
		m_props->GetDefaultBinding(0, vBindPos);
		m_binding = TGObjectBind(vBindPos);
	}


	m_bindingValid = true;

	return true;
}



// UNWRITTEN: int TFXStripTrail::Tick(float elapsed, IGroupEntity* pParent)
// {
//   TVector pos;













// }



// UNWRITTEN: void TFXStripTrail::CreateSegments(const TVector& endPos)
// {
//   float stripWidth;
//   TVector startPos;
//   TVector createPath;
//   float dist;
//   int numSegs;
//   float segLen;
//   int i;





























// }



// UNWRITTEN: unsigned char TFXStripTrail::CheckDeletion()
// {



// }



bool TFXStripTrail::GetBinding(int index, TGObjectBind& binding) const
{
	if (index == 0)
	{
		binding = m_binding;
		return true;
	}
	return false;
}




bool TFXStripTrail::GetBinding(int index, TGObjectBind** pBinding)
{
	if (index == 0)
	{
		*pBinding = &m_binding;
		return true;
	}
	return false;
}



bool TFXStripTrail::SetBinding(int index, const TGObjectBind& binding)
{
	if (index == 0)
	{
		m_binding = binding;
		return true;
	}
	return false;
}



TFXStripInstance* TFXStripTrailPersistentTemplate::CreateInstance() const
{
	return new TFXStripTrail_Persistent((TFXStripTrailPersistentTemplate*)this);
}



void TFXStripTrailPersistentTemplate::Prop_Serialize(TScriptDef* pDef)
{
	TFXStripTrailTemplate::Prop_Serialize(pDef);
}



void TFXStripTrailPersistentTemplate::Serialize(TArchive& archive)
{
	TFXStripTrailTemplate::Serialize(archive);
}



































bool TFXStripTrail_Persistent::Init(TFXTemplate* pTemplate)
{
	m_persistent = true;
	Reset();

	m_firstTrace = true;



	return TFXStripTrail::Init(pTemplate);
}



// UNWRITTEN: int TFXStripTrail_Persistent::Tick(float elapsed, IGroupEntity* pParent)
// {

















// }



// UNWRITTEN: void TFXStripTrail_Persistent::Trigger()
// {






// }



// UNWRITTEN: void TFXStripTrail_Persistent::Reset()
// {








// }
