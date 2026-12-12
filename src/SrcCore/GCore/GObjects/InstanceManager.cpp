#include "InstanceManager.h"
#include "IObject.h"
#include "TPropertyTemplates.h"
#include "StdSimple.h"

TScriptDef* TInstanceManager::sm_pScriptDefRoot;
TScriptDef* TInstanceManager::sm_pScriptDefLast;
TScriptDef* TScriptDef::sm_pScriptDefProp;

THashString<TProperty*, 1513>* TInstanceManager::sm_property;

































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


















// UNWRITTEN: /* static */ unsigned char* TInstanceManager::GetInstanceData(IInstance* pInstance, int& nSize)
// {
//   unsigned char* pReturn;
//   TFileMemory aFile;
//   TArchiveWriteFile aArchive;














// }

// UNWRITTEN: /* static */ unsigned char TInstanceManager::SetInstanceData(IInstance* pInstance, unsigned char* pData, int nSize)
// {
//   unsigned char bReturn;
//   TFileMemory aFile;
//   TArchiveReadFile aArchive;











// }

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

// UNWRITTEN: /* static */ TScriptDef* TInstanceManager::FindScriptDef(const char* pszScript)
// {
//   TArray dAll;
//   int i;











// }













// UNWRITTEN: /* static */ void TInstanceManager::BuildScriptDefLookup()
// {
//   TScriptDef* pScan;










// }

// UNWRITTEN: /* static */ void TInstanceManager::FillScriptDefLookup(TScriptDef* pDef)
// {
//   TScriptDef* pScan;







// }

// UNWRITTEN: /* static */ TScriptDef* TInstanceManager::FindScriptDef(TTypeInfoPrim nRuntimeID)
// {

















// }

// UNWRITTEN: /* static */ void TInstanceManager::ReassembleScriptDefTree()
// {
//   TScriptDef* pScriptDef;
//   TScriptDef* pScriptDefRoot;
//   TScriptDef* pScriptDef;
//   TScriptDef* pScriptDefNext;

































// }


























// UNWRITTEN: /* static */ void TInstanceManager::UpdateScriptDefProperties(bool dynamicsOnly)
// {











// }





























// UNWRITTEN: /* static */ void TInstanceManager::RemoveNonPersistentData()
// {



















// }








// UNWRITTEN: /* static */ TProperty* TInstanceManager::ShareProperty(TProperty* pInput, bool& bShared)
// {
//   TProperty* pNext;





















































// }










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

// UNWRITTEN: TScriptDef::~TScriptDef()
// {








// }

















































































































// UNWRITTEN: int TScriptDef::NameMatchScore(const char* pszScript)
// {
//   TString myName;
//   TString testName;
//   int score;
//   unsigned char bInSynch;
//   int n;
//   int i;
//   int end;
//   int diff;





























// }

// UNWRITTEN: void TScriptDef::FindEstimatedScriptDef(const char* pszScript, int* pBestScore, TScriptDef** pBestDef, const TArray<TTypeInfoPrim>& dTypes)
// {
//   unsigned char bMatchType;
//   TScriptDef* pDef;
//   int n;
//   int score;























// }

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

// UNWRITTEN: /* static */ unsigned char TScriptDef::ForEachScriptDef(bool (*callback)(TScriptDef*,int,void*), void* pAppData, TScriptDef* pRoot, int depth)
// {
//   int count;
//   TScriptDef** pData;
//   TArray dAll;





































// }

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

// UNWRITTEN: TProperty** L_FindProperty(TArray<TProperty*>& aPropertyArray, int nOffset, bool bScanChildren)
// {
//   TProperty** pReturn;
//   int ii;
//   TProperty* pProperty;
//   TArray* pChildPropertyArray;

















// }






// UNWRITTEN: void TScriptDef::UpdateProperties(bool dynamicsOnly)
// {
//   unsigned char create;
//   TArray& aPropertyArray;
//   int ii;










































































// }

// UNWRITTEN: void TScriptDef::ClearProperties(bool bRecursive)
// {


















// }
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




















































































// UNWRITTEN: void TScriptDef::Prop_ReadOnly(void* aPropertyDataPtr, bool bReadOnly)
// {
//   TProperty** pProperty;
//   TProperty* pTest;















// }
























// UNWRITTEN: void TScriptDef::Prop_Show(void* aPropertyDataPtr, bool bShow)
// {
//   TProperty** pProperty;
//   TProperty* pTest;

















// }


















































// UNWRITTEN: unsigned char TScriptDef::Prop_StandardPropertyAdd(TProperty*& pProperty, void* pItemData)
// {
//   unsigned char sharedProperty;
//   TControllerItemData* pControllerItemData;


























































// }






















short TScriptDef::Prop_GetOffset(void* aPropertyDataPtr)
{
	return (char*)aPropertyDataPtr - (char*)GetWorkingScriptDef()->m_aPropertyStack.Back().aPropertyDataPtr;
}

// UNWRITTEN: TProperty* TScriptDef::Prop_AddBool(const char* pFieldName, bool& field, unsigned short flags)
// {
//   TInstanceProperty_Bool aProperty;
//   TInstanceProperty_Bool* pProperty;





// }













// UNWRITTEN: TProperty* TScriptDef::Prop_AddInt(const char* pFieldName, int& field, unsigned short flags, int min, int max)
// {
//   TInstanceProperty_Integer aProperty;
//   TInstanceProperty_Integer* pProperty;






// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddIntList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags, int min, int max)
// {
//   TInstanceProperty_Integer aProperty;
//   TInstanceProperty_Integer* pProperty;







// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddShrtInt(const char* pFieldName, short& field, unsigned short flags, short min, short max)
// {
//   TInstanceProperty_ShortInteger aProperty;
//   TInstanceProperty_ShortInteger* pProperty;






// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddShrtIntList(const char* pFieldName, TArray<short>& field, short nMaxItems, unsigned short flags, short min, short max)
// {
//   TInstanceProperty_ShortInteger aProperty;
//   TInstanceProperty_ShortInteger* pProperty;







// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddFlt(const char* pFieldName, float& field, unsigned short flags, float min, float max)
// {
//   TInstanceProperty_Float aProperty;
//   TInstanceProperty_Float* pProperty;






// }














// UNWRITTEN: TProperty* TScriptDef::Prop_AddClr(const char* pFieldName, TRGB& field, unsigned short flags)
// {
//   TInstanceProperty_Color aProperty;
//   TInstanceProperty_Color* pProperty;





// }













// UNWRITTEN: TProperty* TScriptDef::Prop_AddClrMdl(const char* pFieldName, TColorModel& field, unsigned short flags)
// {
//   TInstanceProperty_ColorModel aProperty;
//   TInstanceProperty_ColorModel* pProperty;





// }













// UNWRITTEN: TProperty* TScriptDef::Prop_AddStr(const char* pFieldName, TString& field, unsigned short flags)
// {
//   TInstanceProperty_String aProperty;
//   TInstanceProperty_String* pProperty;





// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags)
// {
//   TInstanceProperty_String aProperty;
//   TInstanceProperty_String* pProperty;






// }
























// UNWRITTEN: TProperty* TScriptDef::Prop_AddIDStr(const char* pFieldName, TIDString& field, unsigned short flags)
// {
//   TInstanceProperty_IDString aProperty;
//   TInstanceProperty_IDString* pProperty;





// }





















































// UNWRITTEN: TProperty* TScriptDef::Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const char* const* pDropList)
// {
//   TArray aDropList;




// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<const char*>& aDropList)
// {
//   TInstanceProperty_DropList aProperty;
//   TInstanceProperty_DropList* pProperty;







// }
























// UNWRITTEN: TProperty* TScriptDef::Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const char** pDropList)
// {
//   TArray aDropList;




// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const TArray<const char*>& aDropList)
// {
//   TInstanceProperty_StringDropList aProperty;
//   TInstanceProperty_StringDropList* pProperty;







// }



















































// UNWRITTEN: TProperty* TScriptDef::Prop_AddDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, const TArray<TIDString>& aDropIDList)
// {
//   TInstanceProperty_StringDropIDList aProperty;
//   TInstanceProperty_StringDropIDList* pProperty;







// }















// UNWRITTEN: TProperty* TScriptDef::Prop_AddDynDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList)
// {
//   TInstanceProperty_DynamicDropList aProperty;
//   TInstanceProperty_DynamicDropList* pProperty;







// }




























// UNWRITTEN: TProperty* TScriptDef::Prop_AddDataDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList)
// {
//   TInstanceProperty_DataDropList aProperty;
//   TInstanceProperty_DataDropList* pProperty;








// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddTfm(const char* pFieldName, TMatrix4& matrix, unsigned short flags)
// {
//   TInstanceProperty_Transform aProperty;
//   TInstanceProperty_Transform* pProperty;





// }













// UNWRITTEN: TProperty* TScriptDef::Prop_AddTfmInst(const char* pFieldName, TMatrix4& matrix, unsigned short flags)
// {
//   TInstanceProperty_TransformInstance aProperty;
//   TInstanceProperty_TransformInstance* pProperty;





// }













// UNWRITTEN: TProperty* TScriptDef::__Prop_AddInst(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
// {
//   TInstanceProperty_Instance aProperty;
//   TInstanceProperty_Instance* pProperty;






// }

// UNWRITTEN: TProperty* TScriptDef::__Prop_AddInstList(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
// {
//   TInstanceProperty_Instance aProperty;
//   TInstanceProperty_Instance* pProperty;







// }

































































// UNWRITTEN: TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, TTypeInfoPrim nID)
// {
//   TArray aRuntimeIDList;




// }








// UNWRITTEN: TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, TTypeInfoPrim nID)
// {
//   TArray aRuntimeIDList;




// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
// {
//   TInstanceProperty_Class aProperty;
//   TInstanceProperty_Class* pProperty;






// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList)
// {
//   TInstanceProperty_Class aProperty;
//   TInstanceProperty_Class* pProperty;







// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags)
// {
//   TInstanceProperty_Mesh aProperty;
//   TInstanceProperty_Mesh* pProperty;







// }

// UNWRITTEN: TProperty* TScriptDef::Prop_AddMeshList(const char* pFieldName, const char* pszPath, TArray<TGMMeshSpec>& field, short nMaxItems, unsigned short flags)
// {
//   TInstanceProperty_Mesh aProperty;
//   TInstanceProperty_Mesh* pProperty;








// }














// UNWRITTEN: TProperty* TScriptDef::Prop_AddSnd(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags)
// {
//   TInstanceProperty_Sound aProperty;
//   TInstanceProperty_Sound* pProperty;







// }






























// UNWRITTEN: TProperty* TScriptDef::Prop_AddMusic(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags)
// {
//   TInstanceProperty_Music aProperty;
//   TInstanceProperty_Music* pProperty;







// }















// UNWRITTEN: TProperty* TScriptDef::Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags)
// {
//   TInstanceProperty_ResourceString aProperty;
//   TInstanceProperty_ResourceString* pProperty;








// }
















// UNWRITTEN: TProperty* TScriptDef::Prop_AddImg(const char* pFieldName, const char* pszPath, TString& field, unsigned short flags)
// {
//   TInstanceProperty_Image aProperty;
//   TInstanceProperty_Image* pProperty;







// }






































// UNWRITTEN: TProperty* TScriptDef::Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int nMask)
// {
//   TInstanceProperty_FlagBit aProperty;
//   TInstanceProperty_FlagBit* pProperty;












// }

// UNWRITTEN: TProperty* TScriptDef::_fl_Prop_AddFlg_Begin(const char* pFieldName, unsigned int& field, unsigned short flags, const char* pFile, int line)
// {
//   TInstanceProperty_Flags aProperty;
//   TInstanceProperty_Flags* pProperty;
















// }
























void TScriptDef::Prop_AddFlg_End()
{
	if (!m_ignoreFlagAdds)
		GetWorkingScriptDef()->m_aPropertyStack.Pop();
}

// UNWRITTEN: TProperty* TScriptDef::__Prop_Group_Init(short nOffset, const char* pFieldName, unsigned short flags, const char* pFile, int line, bool& bShared)
// {
//   TInstanceProperty_Group aProperty;
//   TInstanceProperty_Group* pProperty;






// }

// UNWRITTEN: void TScriptDef::__Prop_Group_Begin(TProperty* pProperty)
// {

// }

// UNWRITTEN: void TScriptDef::__Prop_GroupList_Begin(TProperty* pProperty)
// {

// }

void TScriptDef::__Prop_Group_End()
{
	GetWorkingScriptDef()->m_aPropertyStack.Pop();
}

// UNWRITTEN: TProperty* TScriptDef::_fl_Prop_AddModGrp(const char* pFieldName, TModAttribute& field, unsigned short flags, const char* pFile, int line)
// {
//   TInstanceProperty_ModulatorGroup aProperty;
//   TInstanceProperty_ModulatorGroup* pProperty;











// }































// UNWRITTEN: TProperty* TScriptDef::_fl_Prop_Controller_Begin(const char* pFieldName, TControllerInterface<int, void>& field, unsigned short flags, const char* pFile, int line)
// {
//   TInstanceProperty_Controller aProperty;
//   TInstanceProperty_Controller* pProperty;















// }

// UNWRITTEN: TProperty* TScriptDef::_fl_Prop_ControllerList_Begin(const char* pFieldName, TArray<TControllerInterface<int, void> >& field, short nMaxItems, unsigned short flags, const char* pFile, int line)
// {
//   TInstanceProperty_Controller aProperty;
//   TInstanceProperty_Controller* pProperty;















// }

TProperty* TScriptDef::__Prop_Controller_Add_NextRef()
{
	return static_cast<TProperty_Controller*>(m_controllerQuickProp)->dChild[m_controllerQuickIdx++];
}

// UNWRITTEN: TProperty* TScriptDef::__Prop_Controller_Add_Begin(bool& newProp, const void* pAddress, TControllerItemData& aControllerItemData, const char* pFile, int line)
// {
//   TInstanceProperty_Group aProperty;
//   TInstanceProperty_Group* pProperty;













// }

void TScriptDef::__Prop_Controller_Add_End(const void*)
{
	GetWorkingScriptDef()->m_aPropertyStack.Pop();
}


// UNWRITTEN: void TScriptDef::Prop_Controller_AddNull(const char* pszDesc)
// {
//   TProperty* pGroupProp;






// }

// UNWRITTEN: void TScriptDef::Prop_Controller_End()
// {











// }























TArray<TProperty*>& TScriptDef::GetPropertyArray()
{
	return GetWorkingScriptDef()->m_aPropertyArray;
}






















































// UNWRITTEN: void Inst_Init(void)
// {


























// }

// UNWRITTEN: void Inst_Term(void)
// {













// }
