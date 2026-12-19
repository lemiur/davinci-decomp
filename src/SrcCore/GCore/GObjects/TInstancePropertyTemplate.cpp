// Line table: TInstancePropertyTemplate.h, StdDynArray.hpp, StdDynArray.h
#include "TInstancePropertyTemplate.h"
#include "InstanceManager.h"
#include "StdSimple.h"
#include "GameExec.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "StdFileName.h"
#include "GO.h"























void TInstanceProperty_Group::UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
		{
			((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->UpdateIDLinks(aIDLinkHash, GetPropertyDataPtrForItem(aPropertyDataPtr, ii));
		}
	}
}

bool TInstanceProperty_Group::IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr)
{
	bool bReturn = false;

	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
		{
			if (((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->IsInstanceRef(pInstance, GetPropertyDataPtrForItem(aPropertyDataPtr, ii)))
			{
				bReturn = true;
				break;
			}
		}
	}

	return bReturn;
}

void TInstanceProperty_Group::UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
		{
			((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->UpdateInstanceRef(GetPropertyDataPtrForItem(aPropertyDataPtr, ii), pInstanceOld, pInstanceNew);
		}
	}
}

void TInstanceProperty_Group::AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
		{
			((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->AccumulateInstanceRef(GetPropertyDataPtrForItem(aPropertyDataPtr, ii), aInstanceArray);
		}
	}
}





















































































































































































































































































































































































































































































































































































































































































































































































































void TInstanceProperty_Controller::UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, ii);
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];

		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			((TInstancePropertyData*)pPropertyGroup->GetItemDataPtr())->UpdateIDLinks(aIDLinkHash, pController->GetController());
		}
	}
}

bool TInstanceProperty_Controller::IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr)
{
	bool bReturn = false;

	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, ii);
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];

		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			if (((TInstancePropertyData*)pPropertyGroup->GetItemDataPtr())->IsInstanceRef(pInstance, pController->GetController()))
			{
				bReturn = true;
				break;
			}
		}
	}

	return bReturn;
}

void TInstanceProperty_Controller::UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, ii);
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];

		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			((TInstancePropertyData*)pPropertyGroup->GetItemDataPtr())->UpdateInstanceRef(pController->GetController(), pInstanceOld, pInstanceNew);
		}
	}
}

void TInstanceProperty_Controller::AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, ii);
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];

		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			((TInstancePropertyData*)pPropertyGroup->GetItemDataPtr())->AccumulateInstanceRef(pController->GetController(), aInstanceArray);
		}
	}
}





void TInstanceProperty_ResourceString::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex)
{
	TProperty_ResourceString::Serialize(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, nIndex);

	if (aArchive.IsReading())
	{
		if (maxItem)
		{
			if (nIndex == -1)
			{
				TArray<TString>& aStringArray = *GetList(aPropertyDataPtr);

				for (int ii = 0, iTotal = aStringArray.Length(); ii < iTotal; ii++)
				{
					RemapResource(aStringArray[ii]);
				}
			}
			else if (nIndex < GetListLength(aPropertyDataPtr))
			{
				RemapResource((*GetList(aPropertyDataPtr))[nIndex]);
			}
		}
		else
		{
			RemapResource(*(TString*)GetPropertyDataPtr(aPropertyDataPtr));
		}
	}
}

void TInstanceProperty_ResourceString::RemapResource(TString& strPath)
{
	int type = GetResourceManagerType();

	if (type != -1)
	{
		TString message;
		TFileName changeTo;
		TFileName checkName;

		if (StrLen(pszPath))
		{
			TString path(pszPath);
			if (path[path.Length() - 1] != '\\')
				path.Append("\\");
			path.Append(*strPath);
			checkName.Set(path);
		}
		else
		{
			checkName.Set(strPath);
		}

		if (g_pGInterface->pRes->RemapResource(checkName, type, changeTo, message))
		{
			if (checkName.ComparePath(changeTo))
			{

				strPath = TString(changeTo.GetFile());
			}
		}
	}
}





void TInstanceProperty_Instance::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID)
{
	aRuntimeIDList.Add(_aRuntimeIDList);
	bKeepID = _bKeepID;
}

void TInstanceProperty_Instance::InitProperty(const TProperty* pProperty)
{
	TInstancePropertyTemplate<TProperty>::InitProperty(pProperty);
	TInstanceProperty_Instance* pPropertyInstance = (TInstanceProperty_Instance*)pProperty;
	SetConstraints(pPropertyInstance->aRuntimeIDList, pPropertyInstance->bKeepID);
}

bool TInstanceProperty_Instance::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		TInstanceProperty_Instance* pPropertyInstance = (TInstanceProperty_Instance*)pProperty;

		if (bKeepID == pPropertyInstance->bKeepID && aRuntimeIDList.Length() == pPropertyInstance->aRuntimeIDList.Length())
		{
			bReturn = true;

			for (int ii = 0, iTotal = aRuntimeIDList.Length(); ii < iTotal; ii++)
			{
				if (aRuntimeIDList[ii] != pPropertyInstance->aRuntimeIDList[ii])
				{
					bReturn = false;
					break;
				}
			}
		}
	}

	return bReturn;
}



IInstance* TInstanceProperty_Instance::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


IInstance* TInstanceProperty_Instance::GetValue(void* aPropertyDataPtr, short listIndex) const
{
	IInstance* pReturn = 0;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<IInstance*>& aList = *GetList(aPropertyDataPtr);

			if (listIndex >= 0 && listIndex < aList.Length())
			{
				pReturn = aList[listIndex];
			}
		}
		else
		{
			pReturn = *(IInstance**)GetPropertyDataPtr(aPropertyDataPtr);
		}
	}

	return pReturn;
}

void TInstanceProperty_Instance::SetValue(void* aPropertyDataPtr, IInstance* newValue, short listIndex)
{
	if (maxItem)
	{
		if (listIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[listIndex] = newValue;
		}
	}
	else
	{
		*(IInstance**)GetPropertyDataPtr(aPropertyDataPtr) = newValue;
	}
}

TString TInstanceProperty_Instance::GetString(void*, short) const
{

	IStandard->base.pAbort(*TString("This function not supported in final builds!"));
	return TString();





}

TString TInstanceProperty_Instance::GetConstraintsString() const
{
	TString strReturn("{");
	bool bFirst = true;

	for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ii++)
	{
		if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aRuntimeIDList[ii]))
		{
			if (bFirst)
			{
				bFirst = false;
			}
			else
			{
				strReturn += " + ";
			}

			strReturn += static_cast<const char*>(pScriptDef->m_szScript);
		}
	}

	strReturn += "} ";
	strReturn += TProperty::GetConstraintsString();

	return strReturn;
}

void TInstanceProperty_Instance::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
{
	if (maxItem)
	{
		if (nIndex == -1)
		{
			TArray<IInstance*>& aInstanceList = *GetList(aPropertyDataPtr);
			TArray<int> aIDList;

			if (!aArchive.IsReading())
			{
				for (int ii = 0, nTotal = aInstanceList.Length(); ii < nTotal; ii++)
				{
					if (aInstanceList[ii])
					{
						aIDList.Add(aInstanceList[ii]->GetID());
					}
				}
			}

			aArchive << aIDList;

			if (aArchive.IsReading())
			{
				aInstanceList.Clear();

				for (int ii = 0, nTotal = aIDList.Length(); ii < nTotal; ii++)
				{
					aInstanceList.Add((IInstance*)aIDList[ii]);
				}
			}
		}
		else if (nIndex < GetListLength(aPropertyDataPtr))
		{
			SerializeItem(aArchive, aPropertyDataPtr, nIndex);
		}
	}
	else
	{
		SerializeItem(aArchive, aPropertyDataPtr, 0);
	}
}

void TInstanceProperty_Instance::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, short nIndex)
{
	int nID;

	if (!aArchive.IsReading())
	{
		IInstance* pInstance = GetValue(aPropertyDataPtr, nIndex);

		nID = pInstance ? pInstance->GetID() : -1;
	}

	aArchive << nID;

	if (aArchive.IsReading())
	{
		SetValue(aPropertyDataPtr, (IInstance*)nID, nIndex);
	}
}

void TInstanceProperty_Instance::UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		IInstance* pInstance = aIDLinkHash.Find((unsigned int)GetValue(aPropertyDataPtr, ii));

		SetValue(aPropertyDataPtr, pInstance ? (bKeepID ? (IInstance*)pInstance->GetID() : pInstance) : 0, ii);
	}

	UpdateInstanceRef(aPropertyDataPtr, 0, 0);
}

bool TInstanceProperty_Instance::IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr)
{
	bool bReturn = false;

	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		if (bKeepID ? (int)GetValue(aPropertyDataPtr, ii) == pInstance->GetID() : GetValue(aPropertyDataPtr, ii) == pInstance)
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TInstanceProperty_Instance::UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew) // NONMATCHING: retail loads the type list's length once, at line 1233, for both the test and the loop bound
{
	int nOldID = pInstanceOld ? pInstanceOld->GetID() : -1;

	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		if (bKeepID ? (int)GetValue(aPropertyDataPtr, ii) == nOldID : GetValue(aPropertyDataPtr, ii) == pInstanceOld)
		{
			if (maxItem)
			{
				bool bDelete = true;

				if (pInstanceNew)
				{
					if (aRuntimeIDList.Length())
					{
						for (int jj = 0; jj < aRuntimeIDList.Length(); jj++)
						{
							if (aRuntimeIDList[jj] == pInstanceNew->GetTypeInfo())
							{
								bDelete = false;
								break;
							}
						}
					}
					else
					{
						bDelete = false;
					}
				}

				if (bDelete)
				{
					RemoveItem(aPropertyDataPtr, ii);
					nTotal--;
					ii--;
				}
				else
				{
					SetValue(aPropertyDataPtr, bKeepID ? (pInstanceNew ? (IInstance*)pInstanceNew->GetID() : (IInstance*)-1) : pInstanceNew, ii);
				}
			}
			else
			{
				SetValue(aPropertyDataPtr, bKeepID ? (pInstanceNew ? (IInstance*)pInstanceNew->GetID() : (IInstance*)-1) : pInstanceNew, 0);
			}
		}
	}
}

void TInstanceProperty_Instance::AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray)
{
	for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
	{
		aInstanceArray.Add(GetValue(aPropertyDataPtr, ii));
	}
}







































































































































































































































void TInstanceProperty_Class::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList)
{
	aRuntimeIDList.Add(_aRuntimeIDList);
}

void TInstanceProperty_Class::InitProperty(const TProperty* pProperty)
{
	TInstancePropertyTemplate<TProperty>::InitProperty(pProperty);
	TInstanceProperty_Class* pPropertyClass = (TInstanceProperty_Class*)pProperty;
	SetConstraints(pPropertyClass->aRuntimeIDList);
}

bool TInstanceProperty_Class::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		TInstanceProperty_Class* pPropertyClass = (TInstanceProperty_Class*)pProperty;

		if (aRuntimeIDList.Length() != pPropertyClass->aRuntimeIDList.Length()) // sic: retail compares the types only when the counts differ
		{
			bReturn = true;

			for (int ii = 0, iTotal = aRuntimeIDList.Length(); ii < iTotal; ii++)
			{
				if (aRuntimeIDList[ii] != pPropertyClass->aRuntimeIDList[ii])
				{
					bReturn = false;
					break;
				}
			}
		}
	}

	return bReturn;
}



TTypeInfoPrim TInstanceProperty_Class::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TTypeInfoPrim TInstanceProperty_Class::GetValue(void* aPropertyDataPtr, short listIndex) const
{
	TTypeInfoPrim aReturn;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TTypeInfoPrim>& aList = *GetList(aPropertyDataPtr);

			if (listIndex >= 0 && listIndex < aList.Length())
			{
				aReturn = aList[listIndex];
			}
		}
		else
		{
			aReturn = *(TTypeInfoPrim*)GetPropertyDataPtr(aPropertyDataPtr);
		}
	}

	return aReturn;
}

void TInstanceProperty_Class::SetValue(void* aPropertyDataPtr, TTypeInfoPrim newValue, short listIndex)
{
	if (maxItem)
	{
		if (listIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[listIndex] = newValue;
		}
	}
	else
	{
		*(TTypeInfoPrim*)GetPropertyDataPtr(aPropertyDataPtr) = newValue;
	}
}

TString TInstanceProperty_Class::GetString(void* pCurrent, short listIndex) const
{
	TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(GetValue(pCurrent, listIndex));

	return TString(pScriptDef ? pScriptDef->m_szScript : "{ Undefined }");
}

TString TInstanceProperty_Class::GetConstraintsString() const
{
	TString strReturn("{");
	bool bFirst = true;

	for (int ii = 0, nTotal = aRuntimeIDList.Length(); ii < nTotal; ii++)
	{
		if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aRuntimeIDList[ii]))
		{
			if (bFirst)
			{
				bFirst = false;
			}
			else
			{
				strReturn += " + ";
			}

			strReturn += static_cast<const char*>(pScriptDef->m_szScript);
		}
	}

	strReturn += "} ";
	strReturn += TProperty::GetConstraintsString();

	return strReturn;
}

void TInstanceProperty_Class::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
{
	if (maxItem)
	{
		if (nIndex == -1)
		{
			TArray<TTypeInfoPrim>& aIDList = *GetList(aPropertyDataPtr);

			if (aArchive.version < 0xa0041)
			{
				TArray<TString> aClassList;

				if (aArchive.IsReading())
				{
					aArchive << aClassList;

					int nTotal = aClassList.Length();

					aIDList.Clear();
					aIDList.Reserve(nTotal);

					for (int ii = 0; ii < nTotal; ii++)
					{
						if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(*aClassList[ii]))
						{
							aIDList.Add(pScriptDef->GetTypeInfo());
						}
					}
				}
				else
				{
					int nTotal = aIDList.Length();

					aClassList.Reserve(nTotal);

					for (int ii = 0; ii < nTotal; ii++)
					{
						if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aIDList[ii]))
						{
							aClassList.Add(TString(static_cast<const char*>(pScriptDef->m_szScript)));
						}
					}

					aArchive << aClassList;
				}
			}
			else
			{
				aArchive << aIDList;
			}
		}
		else
		{
			TTypeInfoPrim aTypeInfo = GetValue(aPropertyDataPtr, nIndex);

			aArchive << aTypeInfo;
			SetValue(aPropertyDataPtr, aTypeInfo, nIndex);
		}
	}
	else
	{
		TTypeInfoPrim aTypeInfo = GetValue(aPropertyDataPtr, nIndex);

		aArchive << aTypeInfo;
		SetValue(aPropertyDataPtr, aTypeInfo, nIndex);
	}
}





TString TInstanceProperty_Mesh::GetValue(void* aPropertyDataPtr, short listIndex) const
{
	TString strReturn;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TGMMeshSpec>& aList = *GetList(aPropertyDataPtr);

			if (listIndex >= 0 && listIndex < aList.Length())
			{
				strReturn = aList[listIndex].m_file.GetFilePath();
			}

		}
		else
		{

			strReturn = ((TGMMeshSpec*)GetPropertyDataPtr(aPropertyDataPtr))->m_file.GetFilePath();
		}
	}

	return strReturn;
}

void TInstanceProperty_Mesh::SetValue(void* aPropertyDataPtr, TString newValue, short listIndex)
{
	if (maxItem)
	{

		(*GetList(aPropertyDataPtr))[listIndex].m_file.Set(newValue);
	}
	else
	{

		((TGMMeshSpec*)GetPropertyDataPtr(aPropertyDataPtr))->m_file.Set(newValue);
	}
}

void TInstanceProperty_Mesh::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
{
	if (maxItem)
	{
		if (nIndex == -1)
		{
			aArchive << *GetList(aPropertyDataPtr);
		}
		else if (nIndex < GetListLength(aPropertyDataPtr))
		{
			aArchive << (*GetList(aPropertyDataPtr))[nIndex];
		}
	}
	else
	{
		aArchive << *(TGMMeshSpec*)GetPropertyDataPtr(aPropertyDataPtr);

		if (aArchive.IsReading())
		{
			TGMMeshSpec* spec = (TGMMeshSpec*)GetPropertyDataPtr(aPropertyDataPtr);

			if (!rtti_cast<TInstanceProperty_MapMesh>(this))
			{
				TFileName fileName;
				fileName.Set(spec->m_file);

				if (g_pGInterface->pRes)
				{
					TString message;
					TFileName originalName;
					TFileName newName;

					spec->GetResourceLockName(originalName);

					if (g_pGInterface->pRes->RemapResource(originalName, 4, newName, message))
					{
						spec->m_file.Set(newName);



						TGO::RunningEditor(); // QUIRK: retail calls this and ignores the result


					}
				}
			}
		}
	}
}



















int TInstanceProperty_Sound::GetResourceManagerType() { return 7; }








int TInstanceProperty_Music::GetResourceManagerType() { return 8; }













































































TModAttribute* TInstanceProperty_ModulatorGroup::GetModAttribute(void* aPropertyDataPtr, short) const
{
	TModAttribute* pReturn = 0;

	if (aPropertyDataPtr)
	{
		pReturn = (TModAttribute*)GetPropertyDataPtr(aPropertyDataPtr);
	}

	return pReturn;
}
