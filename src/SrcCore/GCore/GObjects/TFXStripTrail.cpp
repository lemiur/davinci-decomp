#include "TFXStripTrail.h"














TFXStripTrailTemplate::TFXStripTrailTemplate() // NONMATCHING: needs TModAttribute in TModAttribute.h
	: m_maxSegLength(12.0f)

{
}



TFXStripInstance* TFXStripTrailTemplate::CreateInstance() const
{
	return new TFXStripTrail((TFXStripTrailTemplate*)this);
}



// UNWRITTEN: void TFXStripTrailTemplate::Prop_Serialize(TScriptDef* pDef)
// {
//   int ii;
//   int iTotal;



















// }



// UNWRITTEN: void TFXStripTrailTemplate::Serialize(TArchive& aArchive)
// {




// }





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



void TFXStripTrailPersistentTemplate::Serialize(TArchive& archive) // NONMATCHING: needs TModAttribute in TModAttribute.h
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
