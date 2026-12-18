// Line table: TInstancePropertyTemplate.h, StdDynArray.hpp, StdDynArray.h
#include "TInstancePropertyTemplate.h"






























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





// UNWRITTEN: void TInstanceProperty_ResourceString::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex)
// {
//   TArray& aStringArray;
//   int ii;
//   int iTotal;






















// }

// UNWRITTEN: void TInstanceProperty_ResourceString::RemapResource(TString& strPath)
// {
//   int type;
//   TString message;
//   TFileName changeTo;
//   TFileName checkName;
//   TString path;

























// }





// UNWRITTEN: void TInstanceProperty_Instance::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID)
// {


// }

// UNWRITTEN: void TInstanceProperty_Instance::InitProperty(const TProperty* pProperty)
// {
//   TInstanceProperty_Instance* pPropertyInstance;


// }

// UNWRITTEN: unsigned char TInstanceProperty_Instance::Equals(const TProperty* pProperty, bool bCompareDesc) const
// {
//   unsigned char bReturn;
//   TInstanceProperty_Instance* pPropertyInstance;
//   int ii;
//   int iTotal;


















// }



// UNWRITTEN: IInstance* TInstanceProperty_Instance::GetDefaultValue(void* aPropertyDataPtrDefault) const { }


// UNWRITTEN: IInstance* TInstanceProperty_Instance::GetValue(void* aPropertyDataPtr, short listIndex) const
// {
//   IInstance* pReturn;
//   TArray& aList;


















// }

// UNWRITTEN: void TInstanceProperty_Instance::SetValue(void* aPropertyDataPtr, IInstance* newValue, short listIndex)
// {











// }

// UNWRITTEN: TString TInstanceProperty_Instance::GetString(void*, short) const
// {








// }

// UNWRITTEN: TString TInstanceProperty_Instance::GetConstraintsString() const
// {
//   TString strReturn;
//   unsigned char bFirst;
//   int ii;
//   int nTotal;
//   TScriptDef* pScriptDef;



















// }

// UNWRITTEN: void TInstanceProperty_Instance::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
// {
//   TArray& aInstanceList;
//   TArray aIDList;
//   int ii;
//   int nTotal;
//   int ii;
//   int nTotal;

































// }

// UNWRITTEN: void TInstanceProperty_Instance::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, short nIndex)
// {
//   int nID;
//   IInstance* pInstance;













// }

// UNWRITTEN: void TInstanceProperty_Instance::UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr)
// {
//   int ii;
//   int nTotal;






// }

// UNWRITTEN: unsigned char TInstanceProperty_Instance::IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr)
// {
//   unsigned char bReturn;
//   int ii;
//   int nTotal;









// }

// UNWRITTEN: void TInstanceProperty_Instance::UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew)
// {
//   int ii;
//   int nTotal;
//   unsigned char bDelete;
//   int jj;










































// }

// UNWRITTEN: void TInstanceProperty_Instance::AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray)
// {
//   int ii;
//   int nTotal;


// }







































































































































































































































// UNWRITTEN: void TInstanceProperty_Class::SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList)
// {

// }

// UNWRITTEN: void TInstanceProperty_Class::InitProperty(const TProperty* pProperty)
// {



// }

// UNWRITTEN: unsigned char TInstanceProperty_Class::Equals(const TProperty* pProperty, bool bCompareDesc) const
// {
//   unsigned char bReturn;
//   TInstanceProperty_Class* pPropertyClass;
//   int ii;
//   int iTotal;


















// }



// UNWRITTEN: TTypeInfoPrim TInstanceProperty_Class::GetDefaultValue(void* aPropertyDataPtrDefault) const { }


// UNWRITTEN: TTypeInfoPrim TInstanceProperty_Class::GetValue(void* aPropertyDataPtr, short listIndex) const
// {
//   TTypeInfoPrim aReturn;
//   TArray& aList;


















// }

// UNWRITTEN: void TInstanceProperty_Class::SetValue(void* aPropertyDataPtr, TTypeInfoPrim newValue, short listIndex)
// {











// }

// UNWRITTEN: TString TInstanceProperty_Class::GetString(void* pCurrent, short listIndex) const
// {
//   TScriptDef* pScriptDef;


// }

// UNWRITTEN: TString TInstanceProperty_Class::GetConstraintsString() const
// {
//   TString strReturn;
//   unsigned char bFirst;
//   int ii;
//   int nTotal;
//   TScriptDef* pScriptDef;



















// }

// UNWRITTEN: void TInstanceProperty_Class::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
// {
//   TArray& aIDList;
//   TArray aClassList;
//   int nTotal;
//   int ii;
//   TScriptDef* pScriptDef;
//   int nTotal;
//   int ii;
//   TScriptDef* pScriptDef;
//   TTypeInfoPrim aTypeInfo;
//   TTypeInfoPrim aTypeInfo;






















































// }





// UNWRITTEN: TString TInstanceProperty_Mesh::GetValue(void* aPropertyDataPtr, short listIndex) const
// {
//   TString strReturn;
//   TArray& aList;




















// }

// UNWRITTEN: void TInstanceProperty_Mesh::SetValue(void* aPropertyDataPtr, TString newValue, short listIndex)
// {










// }

// UNWRITTEN: void TInstanceProperty_Mesh::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
// {
//   TGMMeshSpec* spec;
//   TFileName fileName;
//   TString message;
//   TFileName originalName;
//   TFileName newName;









































// }



















// UNWRITTEN: int TInstanceProperty_Sound::GetResourceManagerType() { }








// UNWRITTEN: int TInstanceProperty_Music::GetResourceManagerType() { }













































































// UNWRITTEN: TModAttribute* TInstanceProperty_ModulatorGroup::GetModAttribute(void* aPropertyDataPtr, short) const
// {
//   TModAttribute* pReturn;







// }
