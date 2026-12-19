#ifndef INSTANCEMANAGER_H
#define INSTANCEMANAGER_H
#include "StdHashString.h"
#include "IInstance.h"
#include "StdString.h"
#include "TPropertySystem.h"
template <class T> class THash; class TProperty; class TGMMeshSpec; class TRGB; class TColorModel; class TMatrix4; class TModAttribute;
class IObject;
class TScriptDef;
class IInstance;
class TInstanceManager
{
public:
	static TIDString BuildName(const char* pszScript, int nID) { return TIDString(TString("%s_%u", pszScript, nID)); }
	static TScriptDef* FindScriptDef(const char* pszScript);
	static TScriptDef* FindScriptDef(TTypeInfoPrim id);
	static IInstance* CreateInstance(TScriptDef* pDef);
	static IInstance* CreateInstance(const char* pszScript);
	static TScriptDef* sm_pScriptDefRoot;
	static TScriptDef* sm_pScriptDefLast;
	static void AddScriptDef(TScriptDef* pScriptDef);
	static THashString<TProperty*, 1513>* sm_property;
	static THash<TScriptDef*>* sm_scriptDefLookup;
	static THashString<TScriptDef*, 237>* sm_scriptDefStringLookup;
	static void BuildScriptDefLookup();
	static void FillScriptDefLookup(TScriptDef* pDef);
	static void UpdateScriptDefProperties(bool dynamicsOnly); static void RemoveNonPersistentData(); static void ClearScriptDefProperties(); static void ClearDefaultInstances(bool forceDelete); static TProperty* ShareProperty(TProperty* pInput, bool& bShared); static TProperty* ShareProperty(TProperty* pInput) { bool bShared = false; return ShareProperty(pInput, bShared); }
	static TArray<TScriptDef*>* sm_dAllScriptDef;
	static void ReassembleScriptDefTree();
	static unsigned char* GetInstanceData(IInstance* pInstance, int& nSize);
	static bool SetInstanceData(IInstance* pInstance, unsigned char* pData, int nSize);
};
class TTimeProfile
{
public:
	TTimeProfile() : m_sortOrder(-1), m_drawnLastFrame(false) {}
	float m_microSeconds;
	float m_spikeTime;
	int m_spikeID;
	int m_sortOrder;
	short m_objectCount;
	bool m_drawnLastFrame;
};
class TScriptDef : public TInstanceManager
{
public:
	TScriptDef(const char* pszScript, const char* pszScriptParent, unsigned int nScriptSize);
	virtual ~TScriptDef();
	virtual TScriptDef* Find(const char* pszScript);
	virtual TScriptDef* Find(TTypeInfoPrim nRuntimeID);
	virtual int NameMatchScore(const char* pszScript);
	virtual void FindEstimatedScriptDef(const char* pszScript, int* pBestScore, TScriptDef** pBestDef, const TArray<TTypeInfoPrim>& dTypes);
	virtual TProperty* FindProperty(const char* pszDescription, bool bScanChildren);
	virtual TProperty* FindProperty(int nOffset, bool bScanChildren);
	virtual void UpdateProperties(bool dynamicsOnly);
	virtual void ClearProperties(bool bRecursive);
	virtual void ClearDefaultInstances(bool forceDelete);
	virtual IInstance* GetDefaultInstance();
	static bool ForEachScriptDef(bool (*callback)(TScriptDef*, int, void*), void* pAppData, TScriptDef* pRoot = 0, int depth = 0);
	TProperty* __Prop_AddInst(const char* pFieldName, int& field, bool bID, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList);
	TProperty* __Prop_AddInstList(const char* pFieldName, TArray<int>& field, bool bID, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList);
	template <class T> TProperty* Prop_AddInst(const char* pFieldName, T*& field, unsigned short flags); // reconstructed name: SHH Prop_AddInstPtr
	template <class T> TProperty* Prop_AddInstList(const char* pFieldName, TArray<T*>& field, short nMaxItems, unsigned short flags); // reconstructed name: SHH Prop_AddInstPtrList
	TProperty* Prop_AddInstList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags); // reconstructed name: raw int list wrapper
	TProperty* Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, TTypeInfoPrim nID);
	TProperty* Prop_AddClass(const char* pFieldName, TTypeInfoPrim& field, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList);
	TProperty* Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, TTypeInfoPrim nID);
	TProperty* Prop_AddClassList(const char* pFieldName, TArray<TTypeInfoPrim>& field, short nMaxItems, unsigned short flags, const TArray<TTypeInfoPrim>& aRuntimeIDList);
	TProperty* Prop_AddClr(const char* pFieldName, TRGB& field, unsigned short flags);
	TProperty* Prop_AddClrMdl(const char* pFieldName, TColorModel& field, unsigned short flags);
	TProperty* Prop_AddDataDrpStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags, TArray<TString>& aDropList);
	TProperty* Prop_AddDrpIDStr(const char* pFieldName, TIDString& field, unsigned short flags, const TArray<TIDString>& aDropIDList);
	TProperty* Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const TArray<const char*>& aDropList);
	TProperty* Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, const char** pDropList);
	TProperty* Prop_AddDynDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<TString>& aDropList);
	TProperty* Prop_AddImg(const char* pFieldName, const char* pszPath, TString& field, unsigned short flags);
	TProperty* Prop_AddIntList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags, int min, int max);
	TProperty* Prop_AddMesh(const char* pFieldName, const char* pszPath, TGMMeshSpec& field, unsigned short flags);
	TProperty* Prop_AddMusic(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags);
	TProperty* Prop_AddRes(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, const char* pszExt, TString& field, unsigned short flags);
	TProperty* Prop_AddShrtInt(const char* pFieldName, short& field, unsigned short flags, short min, short max);
	TProperty* Prop_AddShrtIntList(const char* pFieldName, TArray<short>& field, short nMaxItems, unsigned short flags, short min, short max);
	TProperty* Prop_AddStrList(const char* pFieldName, TArray<TString>& field, short nMaxItems, unsigned short flags);
	TProperty* Prop_AddTfm(const char* pFieldName, TMatrix4& matrix, unsigned short flags);
	TProperty* Prop_AddTfmInst(const char* pFieldName, TMatrix4& matrix, unsigned short flags);
	TProperty* __Prop_Group_Init(short nOffset, const char* pFieldName, unsigned short flags, const char* pFile, int line, bool& bShared);
	void __Prop_Group_Begin(TProperty* pProperty);
	TProperty* _fl_Prop_ControllerList_Begin(const char* pFieldName, TArray<TControllerInterface<int, void> >& field, short nMaxItems, unsigned short flags, const char* pFile, int line);
	TProperty* _fl_Prop_AddModGrp(const char* pFieldName, TModAttribute& field, unsigned short flags, const char* pFile, int line);
	static void ClearAllProperties();
	void Prop_DefineType(void* aPropertyDataPtr) { sm_pScriptDefProp = this; m_aPropertyStack.Add(TPropertyInstanceInfo(0, aPropertyDataPtr)); }
	void Prop_UndefineType() { __Prop_Group_End(); sm_pScriptDefProp = 0; }
	TProperty* _fl_Prop_Group_Begin(const char* pFieldName, void* pField, unsigned short flags, const char* pFile, int line);











































	virtual TIDString BuildDefaultName(int nID) { return BuildName(m_szScript, nID); }
	virtual IInstance* CreateInstance() = 0;
	virtual TTypeInfoPrim GetTypeInfo() = 0;
	virtual void Object_Add(IObject* pObject);
	virtual void Object_Remove(IObject* pObject);
	virtual void Object_QueryList(TArray<IObject*>& aObjectList, bool);
	virtual TArray<TProperty*>& GetPropertyArray();
	virtual void RemoveNonPersistentData();




	virtual void SetPersistent(bool bPersistent) { m_bIsPersistent = bPersistent; }
	virtual IInstance* CreateDefaultInstance() = 0;
	TProperty* Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const TArray<const char*>& aDropList);
	TProperty* Prop_AddDrp(const char* pFieldName, unsigned int& field, unsigned short flags, const char* const* pDropList);
	TProperty* Prop_AddFlt(const char* pFieldName, float& field, unsigned short flags, float min, float max);
	TProperty* _fl_Prop_AddFlg_Begin(const char* pFieldName, unsigned int& field, unsigned short flags, const char* file, int line);
	TProperty* Prop_AddFlgBit(const char* pFieldName, unsigned int& field, unsigned short flags, unsigned int bit);
	void Prop_AddFlg_End();

	char m_szScript[40];
	char m_szScriptParent[40];
	unsigned int m_nScriptSize;
	unsigned int m_spawnCount;
	IInstance* m_pInstanceDefault;
	IObject* m_pObjectFirst;
	IObject* m_pObjectLast;
	TScriptDef* m_pScriptDefParent;
	TScriptDef* m_pScriptDefNextSibling;
	TScriptDef* m_pScriptDefChild;
	TTimeProfile m_renderProfile;
	TTimeProfile m_tickProfile;
	bool m_bMayContainPropertyInstances;
	bool m_disabledByGameMode;
	TArray<TProperty*> m_aPropertyArray;
	TArray<TPropertyInstanceInfo> m_aPropertyStack;
	bool m_bIsPersistent;
	short m_treeDepth;
	bool m_ignoreControllerAdds;
	TProperty* m_controllerQuickProp;
	int m_controllerQuickIdx;
	bool m_ignoreFlagAdds;
	TProperty* m_flagsQuickProp;
	int m_flagsQuickIdx;
	short Prop_GetOffset(void* aPropertyDataPtr);
	static TScriptDef* sm_pScriptDefProp; static int sm_nPropertyCount;
	TScriptDef* GetWorkingScriptDef() { return sm_pScriptDefProp ? sm_pScriptDefProp : this; }
	void __Prop_Group_End();
	TProperty* Prop_AddInt(const char* pFieldName, int& field, unsigned short flags, int min, int max);
	TProperty* Prop_AddIDStr(const char* pFieldName, TIDString& field, unsigned short flags);
	TProperty* Prop_AddBool(const char* pFieldName, bool& field, unsigned short flags);
	TProperty* Prop_AddStr(const char* pFieldName, TString& field, unsigned short flags);
	void Prop_Show(void* aPropertyDataPtr, bool bShow); void Prop_ReadOnly(void* aPropertyDataPtr, bool bReadOnly);
	TProperty* _fl_Prop_Controller_Begin(const char* pFieldName, TControllerInterface<int, void>& field, unsigned short flags, const char* pFile, int line);
	void Prop_Controller_End();
	TProperty* Prop_AddSnd(const char* pFieldName, const char* pszPath, const char* pszInitialFolder, TString& field, unsigned short flags);
	bool Prop_StandardPropertyAdd(TProperty*& pProperty, void* pItemData);
	void __Prop_GroupList_Begin(TProperty* pProperty);
	template <class T> TProperty* _fl_Prop_AddGrpList(const char* pszDesc, TArray<T>& field, short nMaxItems, unsigned short flags, const char* pFile, int line);
	TProperty* Prop_AddMeshList(const char* pFieldName, const char* pszPath, TArray<TGMMeshSpec>& field, short nMaxItems, unsigned short flags);
	template <class T> TProperty* _fl_Prop_AddGrp(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line);
	template <class T> TProperty* __Prop_AddGrp(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line);



























































































































































































	void Prop_Controller_AddNull(const char* pszDesc);
	TProperty* __Prop_Controller_Add_NextRef();
	TProperty* __Prop_Controller_Add_Begin(bool& newProp, const void* pAddress, TControllerItemData& aControllerItemData, const char* pFile, int line);
	void __Prop_Controller_Add_End(const void* pAddress);


	template <class T>
	TProperty* _fl_Prop_Controller_Add(const char* pszDesc, const T& field, void* (*aConstructor)(), void (*aDestructor)(void*), const char* pFile, int line)
	{
		if (m_ignoreControllerAdds)
		{
			return __Prop_Controller_Add_NextRef();
		}

		TControllerItemData aControllerItemData;

		aControllerItemData.pszDesc = pszDesc;
		aControllerItemData.aControllerHandler = TControllerHandler(aConstructor, aDestructor);

		bool newProp;
		TProperty* pProperty = __Prop_Controller_Add_Begin(newProp, &field, aControllerItemData, pFile, line);

		if (newProp)
		{
			const_cast<T&>(field).Prop_Serialize(this);
			__Prop_Controller_Add_End(&field);
		}

		return pProperty;
	}


	template <class T>
	TProperty* _fl_Prop_Controller_Add(const char* pszDesc, const T& field, const char* pFile, int line)
	{
		return _fl_Prop_Controller_Add(pszDesc, field, T::PropConstructor, T::Destructor, pFile, line);
	}
};
template <class T> inline
TProperty* TScriptDef::Prop_AddInst(const char* pFieldName, T*& field, unsigned short flags) // reconstructed name: SHH Prop_AddInstPtr
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	aRuntimeIDList.Add(T::GetRTTI());
	return __Prop_AddInst(pFieldName, (int&)field, false, flags, aRuntimeIDList);
}

template <class T> inline
TProperty* TScriptDef::Prop_AddInstList(const char* pFieldName, TArray<T*>& field, short nMaxItems, unsigned short flags) // reconstructed name: SHH Prop_AddInstPtrList
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	return __Prop_AddInstList(pFieldName, (TArray<int>&)field, false, nMaxItems, flags, aRuntimeIDList);
}

inline TProperty* TScriptDef::Prop_AddInstList(const char* pFieldName, TArray<int>& field, short nMaxItems, unsigned short flags) // reconstructed name: raw int list wrapper
{
	TArray<TTypeInfoPrim> aRuntimeIDList;
	return __Prop_AddInstList(pFieldName, field, false, nMaxItems, flags, aRuntimeIDList);
}

#include "Properties.h"

// Every caller inlines it on one line (ITip::Prop_Serialize, line 44), passing __FILE__ and __LINE__, so the debug
// info records no name: SHH's TPropertySystem calls it Prop_AddGrpList__, and _fl_ is this build's prefix for the
// file-and-line variants (_fl_Prop_Controller_Add). The property lives on this stack, so it is always added as
// PROPERTY_STATIC; one default item stands in while the element type serializes its fields into the group.
template <class T> inline
TProperty* TScriptDef::_fl_Prop_AddGrpList(const char* pszDesc, TArray<T>& field, short nMaxItems, unsigned short flags, const char* pFile, int line)
{
	TInstanceProperty_GroupList<T> aProperty(pFile, line);
	TProperty* pProperty = &aProperty;

	pProperty->Init(Prop_GetOffset(&field), pszDesc, flags | PROPERTY_STATIC);
	pProperty->maxItem = nMaxItems;

	if (Prop_StandardPropertyAdd(pProperty, 0))
	{
		int nLength = field.Length();

		if (!nLength)
			field.Add(T());

		__Prop_GroupList_Begin(pProperty);
		field.Front().Prop_Serialize(this);
		__Prop_Group_End();

		if (!nLength)
			field.Remove(0);
	}
	return pProperty;
}

// A group property: the field's own properties nested under one heading. SHH's TPropertySystem calls the body
// Prop_AddGrp__; callers reach it through _fl_Prop_AddGrp with their __FILE__ and __LINE__, one inline deeper
// (TFXStripTemplate::Prop_Serialize gives its flag the slot after the shallower ones). A held group is shared.
template <class T> inline
TProperty* TScriptDef::__Prop_AddGrp(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line)
{
	bool bShared = true;
	TProperty* pProperty = __Prop_Group_Init(Prop_GetOffset(&field), pFieldName, flags, pFile, line, bShared);
	if (!bShared)
	{
		__Prop_Group_Begin(pProperty);
		field.Prop_Serialize(this);
		__Prop_Group_End();
	}
	return pProperty;
}
template <class T> inline TProperty* TScriptDef::_fl_Prop_AddGrp(const char* pFieldName, T& field, unsigned short flags, const char* pFile, int line) { return __Prop_AddGrp(pFieldName, field, flags, pFile, line); }
// A group the caller fills: it adds the group's properties itself and closes the group with __Prop_Group_End.
// Every caller passes __FILE__ and __LINE__ (TFXStripTrailTemplate::Prop_Serialize, lines 36, 42 and 46), so the
// debug info records no name; the name follows _fl_Prop_AddGrp. Returns 0 when another definition already holds
// the group, so its properties are not added twice.
inline TProperty* TScriptDef::_fl_Prop_Group_Begin(const char* pFieldName, void* pField, unsigned short flags, const char* pFile, int line)
{
	bool bShared = true;
	TProperty* pProperty = __Prop_Group_Init(Prop_GetOffset(pField), pFieldName, flags, pFile, line, bShared);
	if (!bShared)
	{
		__Prop_Group_Begin(pProperty);
		return pProperty;
	}
	return 0;
}




















































template<class T>
class TScriptDefTemplate : public TScriptDef
{
public:
	TScriptDefTemplate(const char* pszScript, const char* pszScriptParent)
		: TScriptDef(pszScript, pszScriptParent, sizeof(T)) {}


	virtual IInstance* CreateInstance()
	{







		IInstance* pReturn = CreateDefaultInstance();

		pReturn->OnNew();

		++m_spawnCount;

		return pReturn;
	}



	virtual TTypeInfoPrim GetTypeInfo() { return T::GetRTTI(); }



	virtual IInstance* CreateDefaultInstance()
	{


		IInstance* pReturn = new T;

		pReturn->Prop_ConstructDefaults();

		return pReturn;
	}
};

enum { MANAGER_SINGLETON = 0x40000 };

#define IMPLEMENT_SINGLETON(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; } \
	IInstance* Type::GetSingleton() { \
		IInstance* pReturn = __s_##Type##ScriptDef.m_pInstanceDefault; \
		return pReturn && (pReturn->managerFlags & MANAGER_SINGLETON) ? pReturn : 0; \
	}

#define IMPLEMENT_INSTANCE(Type, ParentName) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, ParentName); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }

#define IMPLEMENT_OBJECT(Type, Parent) \
	IMPLEMENT_INSTANCE(Type, #Parent) \
	TScriptDef* Type::GetClassScriptDef() { return &__s_##Type##ScriptDef; }
#endif
