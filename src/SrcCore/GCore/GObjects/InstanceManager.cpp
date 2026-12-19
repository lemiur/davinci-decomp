#include "InstanceManager.h"
#include "IObject.h"
#include "TPropertyTemplates.h"
#include "StdAssert.h"
#include "StdHash.h"
#include "StdFile.h"
#include "TGCoreInterface.h"
#include "LinkScript.h"
#include "TCine_EventsDef.h"
#include "TInstancePropertyTemplate.h"
// flags: -inline auto,deferred,level=8,bottomup
// Runtime-ID lookup calls BuildScriptDefLookup at 00595928, but expands THash::Find.
#include "TModAttribute.h"




static inline void InsertScriptDef(TScriptDef*& pRoot, TScriptDef* pScriptDef)
{
	pScriptDef->m_pScriptDefNextSibling = 0;
	TScriptDef* pPrev = 0;
	for (TScriptDef* pScan = pRoot; pScan; pScan = pScan->m_pScriptDefNextSibling)
	{
		if (StrICmp(pScriptDef->m_szScript, pScan->m_szScript) < 0)
		{
			pScriptDef->m_pScriptDefNextSibling = pScan;
			break;
		}
		pPrev = pScan;
	}

	if (pPrev)
		pPrev->m_pScriptDefNextSibling = pScriptDef;
	else
		pRoot = pScriptDef;
}







void TInstanceManager::AddScriptDef(TScriptDef* pScriptDef)
{
	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefLast->m_pScriptDefNextSibling = pScriptDef;
		sm_pScriptDefLast = pScriptDef;
	}
	else
	{
		sm_pScriptDefRoot = pScriptDef;
		sm_pScriptDefLast = pScriptDef;
	}
}


TScriptDef* TInstanceManager::sm_pScriptDefRoot;
TScriptDef* TInstanceManager::sm_pScriptDefLast;
TScriptDef* TScriptDef::sm_pScriptDefProp; int TScriptDef::sm_nPropertyCount;
THashString<TProperty*, 1513>* TInstanceManager::sm_property;
THash<TScriptDef*>* TInstanceManager::sm_scriptDefLookup;
THashString<TScriptDef*, 237>* TInstanceManager::sm_scriptDefStringLookup;
TArray<TScriptDef*>* TInstanceManager::sm_dAllScriptDef;









unsigned char* TInstanceManager::GetInstanceData(IInstance* pInstance, int& nSize)
{
	unsigned char* pReturn = 0;
	TFileMemory aFile;

	if (aFile.Open(0))
	{
		TArchiveWriteFile aArchive(aFile, false);

		pInstance->Serialize(aArchive);
		nSize = aFile.GetSize();

		pReturn = new unsigned char[nSize];
		MemCpy(pReturn, aFile.GetData(), nSize);

		aFile.Close();
	}

	return pReturn;
}

bool TInstanceManager::SetInstanceData(IInstance* pInstance, unsigned char* pData, int nSize)
{
	bool bReturn = false;
	TFileMemory aFile;

	if (aFile.Open(pData, nSize))
	{
		TArchiveReadFile aArchive(aFile, false);

		pInstance->Serialize(aArchive);

		bReturn = true;
		aFile.Close();
	}

	return bReturn;
}

IInstance* TInstanceManager::CreateInstance(const char* pszScript)
{
	IInstance* pReturn = 0;

	if (TScriptDef* pScriptDef = FindScriptDef(pszScript))
	{
		pReturn = pScriptDef->CreateInstance();
	}









	return pReturn;
}



























IInstance* TInstanceManager::CreateInstance(TScriptDef* pDef)
{
	if (pDef)
		return pDef->CreateInstance();
	else
	{
		if (pDef->GetTypeInfo() != TTypeInfoPrim()) // BUG: the null path calls GetTypeInfo through pDef at 00596350.
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", pDef->GetTypeInfo().m_nID));
		}
	}

	return 0;
}


static bool S_GatherAll(TScriptDef* pDef, int, void* pAppData)
{

	static_cast<TArray<TScriptDef*>*>(pAppData)->Add(pDef);
	return true;
}

TScriptDef* TInstanceManager::FindScriptDef(const char* pszScript)
{
	if (!sm_scriptDefStringLookup)
	{
		TArray<TScriptDef*> dAll;
		TScriptDef::ForEachScriptDef(S_GatherAll, &dAll);

		sm_scriptDefStringLookup = new THashString<TScriptDef*, 237>(false, dAll.Length());
		for (int i = 0; i < dAll.Length(); ++i)
		{
			sm_scriptDefStringLookup->Insert(dAll[i]->m_szScript, dAll[i]);
		}
	}

	return sm_scriptDefStringLookup->Find(pszScript);
}













void TInstanceManager::BuildScriptDefLookup()
{
	if (!sm_scriptDefLookup)
	{
		sm_scriptDefLookup = new THash<TScriptDef*>(1009);

		if (sm_pScriptDefRoot)
		{

			for (TScriptDef* pScan = sm_pScriptDefRoot; pScan; pScan = pScan->m_pScriptDefNextSibling)
				FillScriptDefLookup(pScan);
		}
	}
}

void TInstanceManager::FillScriptDefLookup(TScriptDef* pDef) // NONMATCHING: recursive inlining and hash insertion depth
{

	sm_scriptDefLookup->Insert(pDef->GetTypeInfo().m_nID, pDef);

	for (TScriptDef* pScan = pDef->m_pScriptDefChild; pScan; pScan = pScan->m_pScriptDefNextSibling)
	{
		FillScriptDefLookup(pScan);
	}

}

TScriptDef* TInstanceManager::FindScriptDef(TTypeInfoPrim nRuntimeID)
{
	if (nRuntimeID != TTypeInfoPrim())
	{

		if (!sm_scriptDefLookup)
			BuildScriptDefLookup();


		TScriptDef* pDef = sm_scriptDefLookup->Find(nRuntimeID.m_nID);

		if (pDef)
			return pDef;



		return 0; // QUIRK: lookup failure (00595988) and invalid ID (00595990) have separate null returns.
	}
	return 0;
}

void TInstanceManager::ReassembleScriptDefTree()
{
	for (TScriptDef* pScriptDef = sm_pScriptDefRoot; pScriptDef; pScriptDef = pScriptDef->m_pScriptDefNextSibling)
	{
		if (!pScriptDef->m_pScriptDefParent && pScriptDef->m_szScriptParent[0])
		{
			pScriptDef->m_pScriptDefParent = FindScriptDef(pScriptDef->m_szScriptParent);
		}

	}


	TScriptDef* pScriptDefRoot = 0;
	for (TScriptDef* pScriptDef = sm_pScriptDefRoot; pScriptDef;)
	{
		TScriptDef* pScriptDefNext = pScriptDef->m_pScriptDefNextSibling;

		if (pScriptDef->m_pScriptDefParent)
		{
			InsertScriptDef(pScriptDef->m_pScriptDefParent->m_pScriptDefChild, pScriptDef);
		}
		else
		{

			InsertScriptDef(pScriptDefRoot, pScriptDef);
		}

		pScriptDef = pScriptDefNext;
	}

	sm_pScriptDefRoot = pScriptDefRoot;

	for (sm_pScriptDefLast = sm_pScriptDefRoot; sm_pScriptDefLast; sm_pScriptDefLast = sm_pScriptDefLast->m_pScriptDefNextSibling)
	{
		if (!sm_pScriptDefLast->m_pScriptDefNextSibling)
			break;


	}
}


























void TInstanceManager::UpdateScriptDefProperties(bool dynamicsOnly)
{
	delete sm_property;
	sm_property = new THashString<TProperty*, 1513>(false, 2900);


	sm_property->SetHashPointersOnly(true);


	if (sm_pScriptDefRoot)
	{
		sm_pScriptDefRoot->UpdateProperties(dynamicsOnly);
	}
}

inline void TScriptDef::ClearAllProperties()
{
	while (TInstancePropertyData::GetFirstProperty())
	{
		TProperty* pProperty = TInstancePropertyData::GetFirstProperty();
		while (pProperty)
		{
			TProperty* pNext = ((TInstancePropertyData*)pProperty->GetItemDataPtr())->m_pPropertyNext;
			MTInstanceProperty::UnInstance(pProperty);
			pProperty = pNext;
		}
	}
}

inline void TInstanceManager::ClearScriptDefProperties()
{
	if (sm_pScriptDefRoot)
		sm_pScriptDefRoot->ClearProperties(true);
	delete sm_property;
	sm_property = 0;
	TScriptDef::ClearAllProperties();
}

inline void TInstanceManager::ClearDefaultInstances(bool forceDelete)
{
	if (sm_pScriptDefRoot)
		sm_pScriptDefRoot->ClearDefaultInstances(forceDelete);
}
void TInstanceManager::RemoveNonPersistentData()
{






	ClearScriptDefProperties();
	UpdateScriptDefProperties(true);
	ClearDefaultInstances(false);










}








TProperty* TInstanceManager::ShareProperty(TProperty* pInput, bool& bShared)
{
	bShared = false;

	if (!(pInput->flags & PROPERTY_STATIC))
	{
		MTInstanceProperty::Instance(pInput);
	}

	if (pInput->flags & 0x40)
	{
		if (pInput->flags & PROPERTY_STATIC)
		{
			pInput = pInput->DuplicateProperty();
		}
	}
	else
	{
		TProperty* pFirst = sm_property->Find(pInput->pszDesc);

		for (TProperty* pNext = pFirst; pNext; pNext = ((TInstancePropertyData*)pNext->GetItemDataPtr())->pHashNext)
		{
			if (MTInstanceProperty::Equal(pNext, pInput, false))
			{
				if (!(pInput->flags & PROPERTY_STATIC))
				{
					MTInstanceProperty::UnInstance(pInput);
				}

				MTInstanceProperty::Instance(pNext);
				bShared = true;

				return pNext;
			}
		}

		if (pInput->flags & PROPERTY_STATIC)
		{
			pInput = pInput->DuplicateProperty();
		}


		if (!pFirst)
		{

			sm_property->Insert(pInput->pszDesc, pInput);
		}
		else
		{

			((TInstancePropertyData*)pInput->GetItemDataPtr())->pHashNext = ((TInstancePropertyData*)pFirst->GetItemDataPtr())->pHashNext;
			((TInstancePropertyData*)pFirst->GetItemDataPtr())->pHashNext = pInput;
		}
	}

	return pInput;
}










TScriptDef::TScriptDef(const char* pszScript, const char* pszScriptParent, unsigned int nScriptSize)
{

	StrCpy(m_szScript, pszScript);

	if (pszScriptParent)
	{
		StrCpy(m_szScriptParent, pszScriptParent);
	}
	else
	{
		m_szScriptParent[0] = 0;
	}

	m_nScriptSize = nScriptSize;

	m_treeDepth = 0;
	m_spawnCount = 0;
	m_disabledByGameMode = false;








	m_pScriptDefParent = 0;
	m_pScriptDefNextSibling = 0;
	m_pScriptDefChild = 0;





	m_pInstanceDefault = 0;

	m_pObjectFirst = 0;
	m_pObjectLast = 0;

	m_bMayContainPropertyInstances = false;
	m_bIsPersistent = false;
}

TScriptDef::~TScriptDef()
{
	if (m_pInstanceDefault)
	{
		delete m_pInstanceDefault;
		m_pInstanceDefault = 0;
	}

	m_pObjectFirst = 0;
	m_pObjectLast = 0;
}

















































































































int TScriptDef::NameMatchScore(const char* pszScript)
{


	TString myName(static_cast<const char*>(m_szScript));
	TString testName(pszScript);

	myName.ToLower();
	testName.ToLower();

	int score = 0;
	bool bInSynch = true;


	for (int n = 1; n < testName.Length(); ++n)
	{
		if (bInSynch && n < myName.Length() && myName[n] == testName[n])
			score += 15;
		else
			bInSynch = false;

		if (!bInSynch)
		{

			for (int i = 1, end = myName.Length(); i < end; ++i)
			{
				if (myName[i] == testName[n])
				{
					int diff = i - n;
					if (diff < 0)
						diff = -diff;
					if (diff < 4)
						score += 3 - diff;
				}
			}
		}
	}

	return score;
}

void TScriptDef::FindEstimatedScriptDef(const char* pszScript, int* pBestScore, TScriptDef** pBestDef, const TArray<TTypeInfoPrim>& dTypes)
{

	bool bMatchType = false;
	for (TScriptDef* pDef = this; pDef; pDef = pDef->m_pScriptDefParent)
	{
		for (int n = 0; n < dTypes.Length(); ++n)
		{
			if (dTypes[n] == pDef->GetTypeInfo())
				bMatchType = true;
		}
	}

	if (bMatchType)
	{
		int score = NameMatchScore(pszScript);

		if (score > *pBestScore)
		{
			*pBestScore = score;
			*pBestDef = this;
		}
	}

	if (m_pScriptDefChild)
		m_pScriptDefChild->FindEstimatedScriptDef(pszScript, pBestScore, pBestDef, dTypes);

	if (m_pScriptDefNextSibling)
		m_pScriptDefNextSibling->FindEstimatedScriptDef(pszScript, pBestScore, pBestDef, dTypes);
}

void TScriptDef::RemoveNonPersistentData()
{
	if (!m_bIsPersistent)
	{
		ClearProperties(false);
	}

	if (m_pScriptDefNextSibling)
	{
		m_pScriptDefNextSibling->RemoveNonPersistentData();
	}

	if (m_pScriptDefChild)
	{
		m_pScriptDefChild->RemoveNonPersistentData();
	}

	delete sm_property;
	sm_property = 0;
}

bool TScriptDef::ForEachScriptDef(bool (*callback)(TScriptDef*, int, void*), void* pAppData, TScriptDef* pRoot, int depth)
{
	if (sm_dAllScriptDef)
	{

		int count = sm_dAllScriptDef->Length();
		TScriptDef** pData = sm_dAllScriptDef->Data();
		while (count)

		{
			if (!(*pData)->m_disabledByGameMode && !callback(*pData, (*pData)->m_treeDepth, pAppData))
				return false;

			++pData;
			--count;
		}
		return true;
	}
	if (!pRoot)
	{
		TArray<TScriptDef*> dAll;
		ForEachScriptDef(S_GatherAll, &dAll, sm_pScriptDefRoot);

		sm_dAllScriptDef = new TArray<TScriptDef*>;
		*sm_dAllScriptDef = dAll;

		return ForEachScriptDef(callback, pAppData);
	}

	pRoot->m_treeDepth = depth;


	if (!pRoot->m_disabledByGameMode && !callback(pRoot, depth, pAppData))
		return false;

	if (pRoot->m_pScriptDefChild)
		ForEachScriptDef(callback, pAppData, pRoot->m_pScriptDefChild, depth + 1); // QUIRK: child failure is ignored at 00594b6c.

	if (pRoot->m_pScriptDefNextSibling)
		ForEachScriptDef(callback, pAppData, pRoot->m_pScriptDefNextSibling, depth);

	return true;
}

TScriptDef* TScriptDef::Find(const char* pszScript)
{

	for (TScriptDef* pScan = this; pScan; pScan = pScan->m_pScriptDefNextSibling)
	{
		if (!StrICmp(pScan->m_szScript, pszScript))
			return pScan;

		if (pScan->m_pScriptDefChild)
		{
			TScriptDef* pReturn = pScan->m_pScriptDefChild->Find(pszScript);
			if (pReturn)
				return pReturn;
		}
	}
	return 0;






















}

TScriptDef* TScriptDef::Find(TTypeInfoPrim nRuntimeID)
{

	for (TScriptDef* pScan = this; pScan; pScan = pScan->m_pScriptDefNextSibling)
	{
		if (pScan->GetTypeInfo() == nRuntimeID)
			return pScan;

		if (pScan->m_pScriptDefChild)
		{
			TScriptDef* pReturn = pScan->m_pScriptDefChild->Find(nRuntimeID);
			if (pReturn)
				return pReturn;
		}
	}
	return 0;




















}

TProperty* TScriptDef::FindProperty(const char* pszDescription, bool bScanChildren)
{
	return TProperty::FindProperty(GetPropertyArray(), pszDescription, bScanChildren);
}

TProperty* TScriptDef::FindProperty(int nOffset, bool bScanChildren)
{
	return TProperty::FindProperty(GetPropertyArray(), nOffset, bScanChildren);
}

TProperty** L_FindProperty(TArray<TProperty*>& aPropertyArray, int nOffset, bool bScanChildren)
{
	TProperty** pReturn = 0;

	for (int ii = 0; ii < aPropertyArray.Length() && !pReturn; ii++)
	{
		if (TProperty* pProperty = aPropertyArray[ii])
		{
			if (pProperty->offset == nOffset)
			{
				pReturn = &aPropertyArray[ii];
			}
			else if (bScanChildren)
			{
				if (TArray<TProperty*>* pChildPropertyArray = pProperty->GetChildren())
				{
					pReturn = L_FindProperty(*pChildPropertyArray, nOffset, bScanChildren);
				}
			}
		}
	}

	return pReturn;
}






void TScriptDef::UpdateProperties(bool dynamicsOnly)
{

	bool create = false;
	if (!m_disabledByGameMode)
	{
		if (dynamicsOnly)


			create = m_bIsPersistent;
		else
		{

			create = true;
			m_pInstanceDefault = CreateDefaultInstance();

			if (m_pInstanceDefault->managerFlags & MANAGER_SINGLETON)
			{
				m_spawnCount++;
			}
		}
	}


	if (create)
	{
		Prop_DefineType(m_pInstanceDefault);

		m_pInstanceDefault->Prop_Serialize();
		Prop_UndefineType();


		TArray<TProperty*>& aPropertyArray = GetPropertyArray();

		for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ii++)
		{


			if (!StrCmp(aPropertyArray[ii]->pszDesc, "ID"))
			{

				break;
			}
		}
	}

























	if (m_pScriptDefNextSibling)

		m_pScriptDefNextSibling->UpdateProperties(dynamicsOnly);


	if (m_pScriptDefChild)

		m_pScriptDefChild->UpdateProperties(dynamicsOnly);

}

void TScriptDef::ClearProperties(bool bRecursive)
{
	m_aPropertyStack.Reset();

	MTInstanceProperty::UnInstance(m_aPropertyArray);
	m_aPropertyArray.Reset();

	if (bRecursive)
	{

		if (m_pScriptDefNextSibling)

			m_pScriptDefNextSibling->ClearProperties(true);


		if (m_pScriptDefChild)

			m_pScriptDefChild->ClearProperties(true);
	}

}
void TScriptDef::ClearDefaultInstances(bool forceDelete)
{
	if (forceDelete || (!m_bIsPersistent && m_pInstanceDefault && !(m_pInstanceDefault->managerFlags & MANAGER_SINGLETON)))
	{
		delete m_pInstanceDefault;
		m_pInstanceDefault = 0;
	}



	if (m_pScriptDefNextSibling)
	{
		m_pScriptDefNextSibling->ClearDefaultInstances(forceDelete);
	}

	if (m_pScriptDefChild)
	{
		m_pScriptDefChild->ClearDefaultInstances(forceDelete);
	}
}




IInstance* TScriptDef::GetDefaultInstance() { return m_pInstanceDefault; }




void TScriptDef::Object_Add(IObject* pObject)
{
	if (!m_pObjectFirst)
	{
		m_pObjectFirst = pObject;
	}

	if (m_pObjectLast)
	{
		m_pObjectLast->m_pObjectNext = pObject;
		pObject->m_pObjectPrev = m_pObjectLast;
	}

	m_pObjectLast = pObject;
}


void TScriptDef::Object_Remove(IObject* pObject)
{
	if (m_pObjectFirst == pObject)
	{
		m_pObjectFirst = pObject->m_pObjectNext;
	}

	if (m_pObjectLast == pObject)
	{
		m_pObjectLast = pObject->m_pObjectPrev;
	}

	if (pObject->m_pObjectNext)
	{
		pObject->m_pObjectNext->m_pObjectPrev = pObject->m_pObjectPrev;
	}

	if (pObject->m_pObjectPrev)
	{
		pObject->m_pObjectPrev->m_pObjectNext = pObject->m_pObjectNext;
	}

	pObject->m_pObjectNext = 0;
	pObject->m_pObjectPrev = 0;
}


void TScriptDef::Object_QueryList(TArray<IObject*>& aObjectList, bool)
{
	TScriptDef* dStack[256];
	int nStack = 0;

	dStack[nStack++] = this;

	while (nStack)
	{
		TScriptDef* pDef = dStack[--nStack];
		for (IObject* pObject = pDef->m_pObjectFirst; pObject; pObject = pObject->m_pObjectNext)
		{
			aObjectList.Add(pObject);
		}

		for (TScriptDef* pScriptDef = pDef->m_pScriptDefChild; pScriptDef; pScriptDef = pScriptDef->m_pScriptDefNextSibling)
		{
			dStack[nStack++] = pScriptDef;

		}
	}
}




















































































void TScriptDef::Prop_ReadOnly(void* aPropertyDataPtr, bool bReadOnly)
{


	if (TProperty** pProperty = L_FindProperty(GetPropertyArray(), Prop_GetOffset(aPropertyDataPtr), true))
	{
		TProperty* pTest = (*pProperty)->DuplicateProperty();

		if (bReadOnly)
		{
			pTest->flags |= PROPERTY_READ_ONLY;
		}
		else
		{
			pTest->flags &= ~PROPERTY_READ_ONLY;
		}

		*pProperty = ShareProperty(pTest);
	}
}
























void TScriptDef::Prop_Show(void* aPropertyDataPtr, bool bShow)
{


	if (TProperty** pProperty = L_FindProperty(GetPropertyArray(), Prop_GetOffset(aPropertyDataPtr), false))
	{


		TProperty* pTest = (*pProperty)->DuplicateProperty();

		if (bShow)
		{
			pTest->flags &= ~PROPERTY_HIDDEN;
		}
		else
		{
			pTest->flags |= PROPERTY_HIDDEN;
		}

		*pProperty = ShareProperty(pTest);
	}
}


















































bool TScriptDef::Prop_StandardPropertyAdd(TProperty*& pProperty, void* pItemData)
{
	bool sharedProperty = false;

	((TInstancePropertyData*)pProperty->GetItemDataPtr())->pScriptDefOwner = this;
	pProperty = ShareProperty(pProperty, sharedProperty);

	if (GetWorkingScriptDef()->m_aPropertyStack.Length() > 1)
	{
		TProperty* pParent = GetWorkingScriptDef()->m_aPropertyStack.Back().pParent;

		switch (pParent->GetType())
		{
		case 10:
			{




				TControllerItemData* pControllerItemData = (TControllerItemData*)pItemData;
				static_cast<TProperty_Controller*>(pParent)->AddChildGroup(pControllerItemData->pszDesc, static_cast<TProperty_Group*>(pProperty), pControllerItemData->aControllerHandler);
				break;
			}


		case 7:
		case 34:
			static_cast<TProperty_GroupInterface*>(pParent)->dChild.Add(pProperty);
			break;




		case 9:
			static_cast<TProperty_Flags*>(pParent)->AddBit(static_cast<TProperty_FlagBit*>(pProperty));
			break;
		default:
			break;
		}
	}
	else
	{





		GetPropertyArray().Add(pProperty);
	}

	switch (pProperty->GetType())
	{
	case 25:
	case 26:

		GetWorkingScriptDef()->m_bMayContainPropertyInstances = true;
		break;
	}


	sm_nPropertyCount++;
	return !sharedProperty;
}






















short TScriptDef::Prop_GetOffset(void* aPropertyDataPtr)
{
	return (char*)aPropertyDataPtr - (char*)GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr;
}

TProperty* TScriptDef::Prop_AddBool(const char* pFieldName, bool& field, unsigned short flags)
{


	TInstanceProperty_Bool aProperty;
	TInstanceProperty_Bool* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}













TProperty* TScriptDef::Prop_AddInt(const char* pFieldName, int& field, unsigned short flags, int min, int max)
{


	TInstanceProperty_Integer aProperty;
	TInstanceProperty_Integer* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddIntList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags, int min, int max)
{


	TInstanceProperty_Integer aProperty;
	TInstanceProperty_Integer* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddShrtInt(const char* pFieldName, short& field, unsigned short flags, short min, short max)
{


	TInstanceProperty_ShortInteger aProperty;
	TInstanceProperty_ShortInteger* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddShrtIntList(const char* pFieldName, TArray<short>& field, short nMaxItems, unsigned short flags, short min, short max)
{


	TInstanceProperty_ShortInteger aProperty;
	TInstanceProperty_ShortInteger* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddFlt(const char* pFieldName, float& field, unsigned short flags, float min, float max)
{


	TInstanceProperty_Float aProperty;
	TInstanceProperty_Float* pProperty = &aProperty;
	pProperty->SetConstraints(min, max);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}














TProperty* TScriptDef::Prop_AddClr(const char* pFieldName, TRGB& field, unsigned short flags)
{


	TInstanceProperty_Color aProperty;
	TInstanceProperty_Color* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}













TProperty* TScriptDef::Prop_AddClrMdl(const char* pFieldName, TColorModel& field, unsigned short flags)
{


	TInstanceProperty_ColorModel aProperty;
	TInstanceProperty_ColorModel* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}













TProperty* TScriptDef::Prop_AddStr(const char* pFieldName, TString& field, unsigned short flags)
{


	TInstanceProperty_String aProperty;
	TInstanceProperty_String* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags)
{


	TInstanceProperty_String aProperty;
	TInstanceProperty_String* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}
























TProperty* TScriptDef::Prop_AddIDStr(const char* pFieldName, TIDString& field, unsigned short flags)
{


	TInstanceProperty_IDString aProperty;
	TInstanceProperty_IDString* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}








































// The name is not recorded: both const char* list overloads inline it on one line. SHH's
// TPropertySystem::ConvertStringList is the later form, which takes the count instead of a null-terminated list.
static inline void ConvertStringList(const char* const* pszList, TArray<const char*>& aList)
{
	int nListCount = 0;
	while (pszList[nListCount])
		nListCount++;
	aList.SetLength(nListCount, 0);
	for (int i = 0; i < nListCount; i++)
		aList[i] = pszList[i];
}


TProperty* TScriptDef::Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const char* const* pDropList)
{
	TArray<const char*> aDropList;

	ConvertStringList(pDropList, aDropList);

	return Prop_AddDrp(pFieldName, field, flags, aDropList);
}

TProperty* TScriptDef::Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<const char*>& aDropList) // NONMATCHING: retail's inlined array destructor calls TArrayImpl<int>::Length out of line
{



	TInstanceProperty_DropList aProperty;
	TInstanceProperty_DropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}
























TProperty* TScriptDef::Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const char** pDropList)
{
	TArray<const char*> aDropList;

	ConvertStringList(pDropList, aDropList);

	return Prop_AddDrpStr(pFieldName, field, flags, aDropList);
}

TProperty* TScriptDef::Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const TArray<const char*>& aDropList) // NONMATCHING: retail's inlined array destructor calls TArrayImpl<int>::Length out of line
{



	TInstanceProperty_StringDropList aProperty;
	TInstanceProperty_StringDropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}



















































TProperty* TScriptDef::Prop_AddDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, const TArray<TIDString>& aDropIDList)
{



	TInstanceProperty_StringDropIDList aProperty;
	TInstanceProperty_StringDropIDList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropIDList);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}















TProperty* TScriptDef::Prop_AddDynDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList)
{



	TInstanceProperty_DynamicDropList aProperty;
	TInstanceProperty_DynamicDropList* pProperty = &aProperty;
	pProperty->SetConstraints(aDropList);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}




























TProperty* TScriptDef::Prop_AddDataDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList)
{



	TInstanceProperty_DataDropList aProperty;
	TInstanceProperty_DataDropList* pProperty = &aProperty;
	pProperty->SetConstraints(Prop_GetOffset(&aDropList));
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddTfm(const char* pFieldName, TMatrix4& matrix, unsigned short flags)
{


	TInstanceProperty_Transform aProperty;
	TInstanceProperty_Transform* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&matrix), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}













TProperty* TScriptDef::Prop_AddTfmInst(const char* pFieldName, TMatrix4& matrix, unsigned short flags)
{


	TInstanceProperty_TransformInstance aProperty;
	TInstanceProperty_TransformInstance* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&matrix), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}













TProperty* TScriptDef::__Prop_AddInst(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
{


	TInstanceProperty_Instance aProperty;
	TInstanceProperty_Instance* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList, bID);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::__Prop_AddInstList(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
{


	TInstanceProperty_Instance aProperty;
	TInstanceProperty_Instance* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList, bID);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

































































TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, TTypeInfoPrim nID)
{
	TArray<TTypeInfoPrim> aRuntimeIDList;

	aRuntimeIDList.Add(nID);

	return Prop_AddClass(pFieldName, field, flags, aRuntimeIDList);
}








TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, TTypeInfoPrim nID)
{
	TArray<TTypeInfoPrim> aRuntimeIDList;

	aRuntimeIDList.Add(nID);

	return Prop_AddClassList(pFieldName, field, nMaxItems, flags, aRuntimeIDList);
}

TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
{


	TInstanceProperty_Class aProperty;
	TInstanceProperty_Class* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
{


	TInstanceProperty_Class aProperty;
	TInstanceProperty_Class* pProperty = &aProperty;
	pProperty->SetConstraints(aRuntimeIDList);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags)
{


	TInstanceProperty_Mesh aProperty;
	TInstanceProperty_Mesh* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = "";
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::Prop_AddMeshList(const char* pFieldName, const char* pszPath, TArray<TGMMeshSpec>& field, short nMaxItems, unsigned short flags)
{


	TInstanceProperty_Mesh aProperty;
	TInstanceProperty_Mesh* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = "";
	pProperty->maxItem = nMaxItems;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}














TProperty* TScriptDef::Prop_AddSnd(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags)
{


	TInstanceProperty_Sound aProperty;
	TInstanceProperty_Sound* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}






























TProperty* TScriptDef::Prop_AddMusic(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags)
{


	TInstanceProperty_Music aProperty;
	TInstanceProperty_Music* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = pszInitialFolder;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}















TProperty* TScriptDef::Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags)
{


	TInstanceProperty_ResourceString aProperty;
	TInstanceProperty_ResourceString* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = pszInitialFolder;
	pProperty->pszExt = pszExt;
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}
















TProperty* TScriptDef::Prop_AddImg(const char* pFieldName, const char* pszPath, TString& field, unsigned short flags)
{


	TInstanceProperty_Image aProperty;
	TInstanceProperty_Image* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->pszPath = pszPath;
	pProperty->pszInitialFolder = "";
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}






































TProperty* TScriptDef::Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask)
{
	if (m_ignoreFlagAdds)
	{

		return static_cast<TProperty_Flags*>(m_flagsQuickProp)->dBitList[m_flagsQuickIdx++];
	}



	TInstanceProperty_FlagBit aProperty;
	TInstanceProperty_FlagBit* pProperty = &aProperty;
	pProperty->SetConstraints(nMask);
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);
	return pProperty;
}

TProperty* TScriptDef::_fl_Prop_AddFlg_Begin(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line) // NONMATCHING: retail calls ~TInstancePropertyTemplate<> out of line here, we inline it (inlining budget)
{


	TInstanceProperty_Flags aProperty(pFile, line);
	TInstanceProperty_Flags* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);

	if (Prop_StandardPropertyAdd((TProperty*&)pProperty, 0))
	{
		__Prop_Group_Begin(pProperty);

		m_ignoreFlagAdds = false;
	}
	else {
		m_ignoreFlagAdds = true;
		m_flagsQuickProp = pProperty;
		m_flagsQuickIdx = 0;
	}
	return pProperty;
}
























void TScriptDef::Prop_AddFlg_End()
{
	if (!m_ignoreFlagAdds)
		GetWorkingScriptDef()->m_aPropertyStack.Pop();
}

TProperty* TScriptDef::__Prop_Group_Init(short nOffset, const char* pFieldName, unsigned short flags, const char* pFile, int line, bool& bShared)
{
	TInstanceProperty_Group aProperty(pFile, line);
	TInstanceProperty_Group* pProperty = &aProperty;

	pProperty->Init(nOffset, pFieldName, flags | PROPERTY_STATIC);

	bShared = !Prop_StandardPropertyAdd((TProperty*&)pProperty, 0);

	return pProperty;
}

void TScriptDef::__Prop_Group_Begin(TProperty* pProperty)
{
	GetWorkingScriptDef()->m_aPropertyStack.Push(TPropertyInstanceInfo(pProperty, GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr));
}

void TScriptDef::__Prop_GroupList_Begin(TProperty* pProperty)
{
	GetWorkingScriptDef()->m_aPropertyStack.Push(TPropertyInstanceInfo(pProperty, static_cast<TProperty_GroupInterface*>(pProperty)->GetPropertyDataPtrForItem(GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr, 0)));
}

void TScriptDef::__Prop_Group_End()
{
	GetWorkingScriptDef()->m_aPropertyStack.Pop();
}

TProperty* TScriptDef::_fl_Prop_AddModGrp(const char* pFieldName, TModAttribute& field, unsigned short flags, const char* pFile, int line)
{


	TInstanceProperty_ModulatorGroup aProperty(pFile, line);
	TInstanceProperty_ModulatorGroup* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);

	if (Prop_StandardPropertyAdd((TProperty*&)pProperty, 0))
	{
		__Prop_Group_Begin(pProperty);
		field.Prop_Serialize(this);
		__Prop_Group_End();
	}
	return pProperty;
}































TProperty* TScriptDef::_fl_Prop_Controller_Begin(const char* pFieldName, TControllerInterface<int, void>& field, unsigned short flags, const char* pFile, int line) // NONMATCHING: retail calls ~TInstancePropertyTemplate<> out of line here, we inline it (inlining budget)
{
	TInstanceProperty_Controller aProperty(pFile, line);
	TInstanceProperty_Controller* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);

	if (Prop_StandardPropertyAdd((TProperty*&)pProperty, 0))
	{

		__Prop_Group_Begin(pProperty);

		m_ignoreControllerAdds = false;
	}
	else {
		m_ignoreControllerAdds = true;
		m_controllerQuickProp = pProperty;
		m_controllerQuickIdx = 0;
	}
	return pProperty;
}

TProperty* TScriptDef::_fl_Prop_ControllerList_Begin(const char* pFieldName, TArray<TControllerInterface<int, void> >& field, short nMaxItems, unsigned short flags, const char* pFile, int line) // NONMATCHING: retail calls ~TInstancePropertyTemplate<> out of line here, we inline it (inlining budget)
{
	TInstanceProperty_Controller aProperty(pFile, line);
	TInstanceProperty_Controller* pProperty = &aProperty;
	pProperty->Init(Prop_GetOffset(&field), pFieldName, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;

	if (Prop_StandardPropertyAdd((TProperty*&)pProperty, 0))
	{
		__Prop_Group_Begin(pProperty);

		m_ignoreControllerAdds = false;
	}
	else {
		m_ignoreControllerAdds = true;
		m_controllerQuickProp = pProperty;
		m_controllerQuickIdx = 0;
	}
	return pProperty;
}

TProperty* TScriptDef::__Prop_Controller_Add_NextRef()
{
	return static_cast<TProperty_Controller*>(m_controllerQuickProp)->dChild[m_controllerQuickIdx++];
}

TProperty* TScriptDef::__Prop_Controller_Add_Begin(bool& newProp, const void* pAddress, TControllerItemData& aControllerItemData, const char* pFile, int line)
{


	TInstanceProperty_Group aProperty(pFile, line);
	TInstanceProperty_Group* pProperty = &aProperty;

	newProp = false;
	pProperty->Init(0, aControllerItemData.pszDesc, PROPERTY_STATIC);

	if (Prop_StandardPropertyAdd((TProperty*&)pProperty, &aControllerItemData))
	{
		GetWorkingScriptDef()->m_aPropertyStack.Push(TPropertyInstanceInfo(pProperty, (void*)pAddress));
		newProp = true;
	}

	return pProperty;
}

void TScriptDef::__Prop_Controller_Add_End(const void*)
{
	GetWorkingScriptDef()->m_aPropertyStack.Pop();
}


void TScriptDef::Prop_Controller_AddNull(const char* pszDesc)
{
	if (m_ignoreControllerAdds)
	{
		return;
	}
	TProperty* pGroupProp = GetWorkingScriptDef()->m_aPropertyStack.Back().pParent;

	static_cast<TProperty_Controller*>(pGroupProp)->AddChildGroup(pszDesc, 0, TControllerHandler());
}

void TScriptDef::Prop_Controller_End() // NONMATCHING: retail loads AddItem's second argument before looking up the stack for the first
{
	if (m_ignoreControllerAdds)
		return;

	TProperty* pProperty = GetWorkingScriptDef()->m_aPropertyStack.Back().pParent;

	__Prop_Group_End();

	if (pProperty->maxItem && !pProperty->GetListLength(GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr))
	{
		pProperty->AddItem(GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr, GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr);
	}
}























TArray<TProperty*>& TScriptDef::GetPropertyArray()
{
	return GetWorkingScriptDef()->m_aPropertyArray;
}






















































extern "C" void Inst_Init()
{


	TLinkScript::Init();
	TCine_Event::Init();
	TInstanceManager::ReassembleScriptDefTree();
	TGCoreInterface::GetGCoreInterface()->DisableUnusedScriptdefs(TInstanceManager::sm_pScriptDefRoot);
	TInstanceManager::UpdateScriptDefProperties(false);











	TGCoreInterface::GetGCoreInterface()->UnDeadstrip(true);







}

extern "C" void Inst_Term()
{
	TCine_Event::ReleaseEventMap();
	TCine_Event::Deinit();

	TLinkScript::Term();
	TInstanceManager::ClearScriptDefProperties();

	TInstanceManager::ClearDefaultInstances(true);






}
