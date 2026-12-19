#ifndef TPROPERTY_H
#define TPROPERTY_H
#include "StdRtti.h"
#include "StdDynArray.h"
#include "StdString.h"

#define PROPERTY_RTTI(Type, Parent) \
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim((unsigned int)GetRTTI); } \
	virtual TTypeInfoPrim GetTypeInfo() const { return GetRTTI(); } \
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const { return GetRTTI() == aTypeInfo || Parent::IsTypeOf(aTypeInfo); } \
	virtual TTypeInfoPrim GetParentTypeInfo() const { return Parent::GetRTTI(); } \
	virtual const char* GetTypeName() { return #Type; }

enum PropertyFlags
{
	PROPERTY_READ_ONLY = 0x1, PROPERTY_HIDDEN = 0x2,
	PROPERTY_WRITE_DEFAULT = 0x4,
	PROPERTY_STATIC = 0x8000
};



















































template <class T, class Data> class TControllerInterface
{
public:
	T m_nTrait;
	Data* m_pData;

	TControllerInterface() : m_nTrait(-1), m_pData(0) {}
	~TControllerInterface() {}

	TControllerInterface<int, void>* GetController() { return reinterpret_cast<TControllerInterface<int, void>*>(this); }
	Data* GetData() const { return m_pData; }
};































template <class T> class TControllerItemInterface
{
public:
	static void* PropConstructor() { return new T; }
	static T* Constructor() { return new T; }
	static void Destructor(void* pItem) { delete static_cast<T*>(pItem); } // NONMATCHING: AI controller cleanup inlines the base destructor
};










class TControllerHandler
{
public:
	void* (*aConstructor)();
	void (*aDestructor)(void*);
	TControllerHandler(void* (*_aConstructor)() = 0, void (*_aDestructor)(void*) = 0) : aConstructor(_aConstructor), aDestructor(_aDestructor) {}
};























































































































































































































































































































































class TProperty : public TRTTI
{
public:
	PROPERTY_RTTI(TProperty, TRTTI)

	short offset;
	short maxItem;
	const char* pszDesc;
	unsigned short flags;
	unsigned short nSlayEdPropType;
	void SetSlayEdPropType(unsigned short nType) { nSlayEdPropType = nType; } // not in the debug info; TFXStripTemplate::Prop_Serialize reloads the type for each store
	TProperty();
	virtual ~TProperty();
	static TProperty* FindProperty(TArray<TProperty*>& aPropertyArray, int nOffset, bool bScanChildren);
	static TProperty* FindProperty(TArray<TProperty*>& aPropertyArray, const char* pszDescription, bool bScanChildren);
	virtual void Init(short _offset, const char* _pszDesc, unsigned short _flags);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* DuplicateProperty() const;
	virtual TProperty* NewProperty() const = 0;
	virtual unsigned int GetType() const = 0;
	virtual const char* GetTypeName() const = 0;
	virtual TString GetString(void*, short) const = 0;
	virtual TString GetConstraintsString() const;
	virtual const char* GetHelpText();
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual void SerializeProperty(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);
	virtual bool SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);
	virtual TArray<TProperty*>* GetChildren();
	virtual int GetListLength(void*) const;
	virtual void SetListLength(void*, int);










#ifndef _DEBUG
#define SetHelpText(text) _SetHelpText()
	TProperty* _SetHelpText() { return this; }
#else
	TProperty* SetHelpText(const char* text);
#endif











	virtual void AddItem(void*, void*) {}
	virtual void RemoveItem(void*, short) {}
	virtual bool IsEqual(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nIndex);
	virtual bool IsSameAsDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);


	virtual void* GetPropertyDataPtr(void* aPropertyDataPtr) const { return (char*)aPropertyDataPtr + offset; }
	virtual bool IsPropertyReadOnly() { return (flags & 0x11) ? 1 : 0; }

	virtual void* GetItemDataPtr() const { return 0; }
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Serialize(TArchive&, void*, void*, short) = 0;
};










class TProperty_GroupInterface : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_GroupInterface, TProperty)
	TArray<TProperty*> dChild;
	bool m_bDestroyChildren;
	TProperty_GroupInterface() : m_bDestroyChildren(false) {}




	virtual ~TProperty_GroupInterface() { if (m_bDestroyChildren) ClearAndDelete(dChild); }
	virtual void InitProperty(const TProperty* pProperty);



	virtual unsigned int GetType() const { return 7; }
	virtual const char* GetTypeName() const { return "Group"; }
	virtual TString GetString(void*, short) const;


	virtual TArray<TProperty*>* GetChildren() { return &dChild; }
	virtual bool IsEqualItem(void*, TProperty*, void*, void*, short);
	virtual void Serialize(TArchive&, void*, void*, short);
	virtual void SetConstraints(const TArray<TProperty*>& aPropertyArray);
	virtual void* GetPropertyDataPtrForItem(void*, short) const = 0;
	virtual void SerializeItem(TArchive&, void*, void*);
};






template <class T> class TProperty_GroupList : public TProperty_GroupInterface
{
public:

	virtual ~TProperty_GroupList() {}

	virtual TProperty* NewProperty() const { return new TProperty_GroupList<T>; }

	virtual void* GetPropertyDataPtrForItem(void* aPropertyDataPtr, short nArrayIndex) const { return GetValue(aPropertyDataPtr, nArrayIndex); }

	virtual TArray<T>* GetList(void* aPropertyDataPtr) const { return (TArray<T>*)GetPropertyDataPtr(aPropertyDataPtr); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual void SetListLength(void* aPropertyDataPtr, int nLength) { GetList(aPropertyDataPtr)->SetAllocLength(nLength); }

	virtual void* GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }
	virtual void* GetValue(void* aPropertyDataPtr, short nArrayIndex) const
	{
		T* pReturn = 0;

		if (aPropertyDataPtr)
		{
			if (maxItem)
			{
				TArray<T>& aList = *GetList(aPropertyDataPtr);

				if (nArrayIndex >= 0 && nArrayIndex < aList.Length())

					pReturn = aList.Begin() + nArrayIndex;

			}
			else
			{
				pReturn = (T*)GetPropertyDataPtr(aPropertyDataPtr);
			}
		}

		return pReturn;
	}

	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { T* pT = (T*)GetValue(aPropertyDataPtrDefault, 0); GetList(aPropertyDataPtr)->Add(pT ? *pT : T()); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
};



#endif
