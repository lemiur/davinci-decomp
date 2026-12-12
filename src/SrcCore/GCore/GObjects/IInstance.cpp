#include "IInstance.h"
#include "InstanceManager.h"
#include "StdArchive.h"

int IInstance::sm_nLastID;
TMatrix4* IInstance::sm_pCameraTransform;
TMatrix4* IInstance::sm_pPlayerTransform;




































IMPLEMENT_INSTANCE(IInstance, "")

IInstance::IInstance()
{
	id = -1;
	managerFlags = 0;




}

IInstance::~IInstance()
{
}






void IInstance::Prop_Serialize()
{
	__s_IInstanceScriptDef.Prop_AddInt("ID", id, 24, -1, 2000000000);
	__s_IInstanceScriptDef.Prop_AddIDStr("Name", m_instanceName, 8);
}




void* IInstance::Prop_GetPropertyDataPtr() { return this; }

void* IInstance::Prop_GetPropertyDataPtrDefault()
{
	return GetScriptDef()->GetDefaultInstance();
}

TArray<TProperty*>& IInstance::Prop_GetPropertyArray()
{
	return GetScriptDef()->GetPropertyArray();
}

TProperty* IInstance::Prop_FindProperty(const char* pszDesc)
{
	return GetScriptDef()->FindProperty(pszDesc, false);
}

int IInstance::NewID()
{
	SetID(sm_nLastID + 1);
	m_instanceName = GetScriptDef()->BuildDefaultName(id);

	return id;
}

void IInstance::SetID(int nID)
{
	id = nID;

	if (id > sm_nLastID)
	{
		sm_nLastID = id;
	}
}













void IInstance::OnNew() {}

void IInstance::Serialize(TArchive& aArchive)
{
	TPropertyHandler::Serialize(aArchive);
	SerializeClass(aArchive);
}

void IInstance::SerializeProperties(TArchive& aArchive)
{
	TPropertyHandler::SerializeProperties(aArchive);

	if (aArchive.IsReading())
	{
		SetID(GetID());
	}
}



void IInstance::SerializeClass(TArchive&) {}



void IInstance::SerializeHierarchy(TArchive&) {}
























// void IInstance::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes) // NONMATCHING: needs TInstancePropertyData::UpdateIDLinks in GObjects/Properties.h
// {
// 	if (nUpdateTypes & 0x10000)
// 	{
// 		if (GetScriptDef()->m_bMayContainPropertyInstances)
// 		{
// 			TArray<TProperty*>& aPropertyArrayScript = GetScriptDef()->GetPropertyArray();

// 			for (int ii = 0, nTotal = aPropertyArrayScript.Length(); ii < nTotal; ++ii)
// 			{
// 				static_cast<TInstancePropertyData*>(aPropertyArrayScript[ii]->GetItemDataPtr())->UpdateIDLinks(aIDLinkHash, this);
// 			}
// 		}
// 	}
// }

// bool IInstance::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes) // NONMATCHING: needs TInstancePropertyData::IsInstanceRef in GObjects/Properties.h
// {
// 	bool bReturn = false;

// 	if (nUpdateTypes & 0x10000)
// 	{
// 		if (GetScriptDef()->m_bMayContainPropertyInstances)
// 		{
// 			TArray<TProperty*>& aPropertyArrayScript = GetScriptDef()->GetPropertyArray();

// 			for (int ii = 0, nTotal = aPropertyArrayScript.Length(); ii < nTotal; ++ii)
// 			{
// 				if (static_cast<TInstancePropertyData*>(aPropertyArrayScript[ii]->GetItemDataPtr())->IsInstanceRef(pInstance, this))
// 				{
// 					bReturn = true;
// 					break;
// 				}
// 			}
// 		}
// 	}

// 	return bReturn;
// }

// void IInstance::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes) // NONMATCHING: needs TInstancePropertyData::UpdateInstanceRef in GObjects/Properties.h
// {
// 	if (nUpdateTypes & 0x10000)
// 	{
// 		if (GetScriptDef()->m_bMayContainPropertyInstances)
// 		{
// 			TArray<TProperty*>& aPropertyArrayScript = GetScriptDef()->GetPropertyArray();

// 			for (int ii = 0, nTotal = aPropertyArrayScript.Length(); ii < nTotal; ++ii)
// 			{
// 				static_cast<TInstancePropertyData*>(aPropertyArrayScript[ii]->GetItemDataPtr())->UpdateInstanceRef(this, pInstanceOld, pInstanceNew);
// 			}
// 		}
// 	}
// }

// void IInstance::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray, unsigned int nUpdateTypes) // NONMATCHING: needs TInstancePropertyData::AccumulateInstanceRef in GObjects/Properties.h
// {
// 	if (nUpdateTypes & 0x10000)
// 	{
// 		if (GetScriptDef()->m_bMayContainPropertyInstances)
// 		{
// 			TArray<TProperty*>& aPropertyArrayScript = GetScriptDef()->GetPropertyArray();

// 			for (int ii = 0, nTotal = aPropertyArrayScript.Length(); ii < nTotal; ++ii)
// 			{
// 				static_cast<TInstancePropertyData*>(aPropertyArrayScript[ii]->GetItemDataPtr())->AccumulateInstanceRef(this, aInstanceArray);
// 			}
// 		}
// 	}
// }














































// UNWRITTEN: TArchive& operator<<(TArchive& aArchive, IInstance*& pInstance)
// {
//   TString strName;
//   TString strOrig;
//   int ii;
//   TRenameInstanceItem& aRenameInstanceItem;
//   unsigned char abortExclude;
//   int i;
//   TString temp;




















































































































// }
