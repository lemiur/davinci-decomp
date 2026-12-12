#include "IInstance.h"
#include "InstanceManager.h"
#include "StdArchive.h"
#include "IObject.h"
int IInstance::sm_nLastID;
TMatrix4* IInstance::sm_pCameraTransform;
TMatrix4* IInstance::sm_pPlayerTransform;
unsigned int IInstance::sm_nSceneArchiveVersion;
#include "StdAssert.h"


inline void IInstance::ResetNameToDefault() { m_instanceName = GetScriptDef()->BuildDefaultName(id); }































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
	ResetNameToDefault();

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


struct TRenameInstanceItem
{
	char szOldName[24];
	char szNewName[24];
	unsigned int nVersion;
};

static TRenameInstanceItem s_aRenameInstanceTable[] =
{
	{ "ILight", "ILightStatic", 0x3000a },
	{ "IDumbMover", "IMover", 0x30017 },
	{ "IZombie", "IOldBonesFemale", 0x30019 },
	{ "IVampire", "ITony", 0x30019 },
	{ "IOldBonesMale", "IOldBones", 0x40002 },
	{ "IOldBonesFemale", "IOldBones", 0x40002 },
	{ "IGroundObject", "ISceneryObject", 0x52020 },
	{ "IStaticWrath", "IGroundObjectFree", 0x52020 },
	{ "IWeldedObject", "IGroundObjectWelded", 0x52020 },
	{ "IStaticUnderWind", "IStatic", 0x52024 },
	{ "IBrushTesselated", "IBrushPersistent", 0x90009 }
};

struct TAbortExcludeItem
{
	char instanceName[24];
};

static TAbortExcludeItem ABORT_EXCLUDE_TABLE[] =
{
	{ "__dummy" },
	{ "ISurfaceDamager" },
	{ "ISurfacePusher" },
	{ "IValorSurge" }
};










TArchive& operator<<(TArchive& aArchive, IInstance*& pInstance)
{


	TString strName;
	TString strOrig;

	IInstance::SetSceneArchiveVersion(aArchive.version);

	if (aArchive.IsReading())
	{
		aArchive << strName;

		for (int ii = 0; ii < (int)(sizeof(s_aRenameInstanceTable) / sizeof(s_aRenameInstanceTable[0])); ++ii)
		{
			TRenameInstanceItem& aRenameInstanceItem = s_aRenameInstanceTable[ii];

			if (aArchive.version < aRenameInstanceItem.nVersion && strName == aRenameInstanceItem.szOldName)
			{

				strOrig = strName;
				strName = aRenameInstanceItem.szNewName;
				break;
			}
		}

		pInstance = TInstanceManager::CreateInstance(*strName);

		if (!pInstance)
		{
			bool abortExclude = false;

			for (int i = 0; i < (int)(sizeof(ABORT_EXCLUDE_TABLE) / sizeof(ABORT_EXCLUDE_TABLE[0])); ++i)
			{
				if (!StrICmp(*strName, ABORT_EXCLUDE_TABLE[i].instanceName))
				{
					abortExclude = true;
					break;
				}
			}

			if (!abortExclude) // The release build retains the exclusion scan. Diagnostic wording inferred from the sibling.
				Warning(WARNING_LevelDesign, TString("Instance type '%s' could not be created.", *strName));

		}
	}
	else
	{

		TString temp(pInstance->GetScriptName());
		aArchive << temp;
	}

	if (aArchive.version > 0x20010)
	{
		aArchive.SizePush();
	}

	if (pInstance)
	{


		if (aArchive.IsReading())
		{





			rtti_cast<IObject>(pInstance); // QUIRK: the load path still calls IsTypeOf at 00578190 and discards the result.
















			pInstance->Serialize(aArchive);
		}
		else
		{
			pInstance->Serialize(aArchive);
		}

		if (aArchive.IsReading())
		{












			if (pInstance && !strOrig.IsEmpty())
			{
				if (TInstanceManager::BuildName(*strOrig, pInstance->GetID()) == pInstance->m_instanceName)
				{
					pInstance->ResetNameToDefault();
				}
			}
		}
	}



	if (aArchive.version > 0x20010)
	{
		aArchive.SizePop();
	}

	return aArchive;
}
