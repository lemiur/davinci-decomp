#ifndef PROPERTIES_H
#define PROPERTIES_H
#include "TProperty.h"
#include "StdDynArray.h"

class IInstance;
class TIDLinkHash;
class TScriptDef;
class TArchive;

// Properties.h -- instanced properties: the per-property data that links every property a script definition
// instances into one list, and the templates that add that data to a TProperty type.

TArchive& operator<<(TArchive& aArchive, TTypeInfoPrim& aTypeInfo);


























































































class TInstancePropertyData
{
public:
	TInstancePropertyData();


	virtual ~TInstancePropertyData() {}

	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr) {}
	virtual bool IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr) { return false; }
	virtual void UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew) {}
	virtual void AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray) {}
	virtual TProperty* GetThisProperty() { return 0; }
	void InitPropertyData(const TInstancePropertyData* pInstancePropertyData);
	bool Unregister();
	static TProperty* GetFirstProperty();

	// Links pProperty at the head of the instanced list on its first instance. The name is not recorded:
	// MTInstanceProperty::Instance inlines it on one line, the counterpart of Unregister.
	void Register(TProperty* pProperty)
	{
		if (!instanceCount)
		{
			if (sm_pPropertyFirst)
			{
				((TInstancePropertyData*)sm_pPropertyFirst->GetItemDataPtr())->m_pPropertyPrev = pProperty;
				m_pPropertyNext = sm_pPropertyFirst;
			}
			sm_pPropertyFirst = pProperty;
		}
		instanceCount++;
	}

	short instanceCount;
	TProperty* pHashNext;
	TScriptDef* pScriptDefOwner;
	TProperty* m_pPropertyNext;
	TProperty* m_pPropertyPrev;
	static TProperty* sm_pPropertyFirst;
};

class MTInstanceProperty
{
public:
	static void Instance(TProperty* pProperty);
	static bool UnInstance(TProperty* pProperty);
	static void UnInstance(TArray<TProperty*>& aPropertyArray);
	static bool Equal(const TProperty* pProperty1, const TProperty* pProperty2, bool bCompareDesc);
};

template <class T> class TInstancePropertyTemplate : public T, public TInstancePropertyData
{
public:
	virtual TProperty* GetThisProperty() { return this; }

	virtual TProperty* DuplicateProperty() const { TProperty* pReturn = T::DuplicateProperty(); MTInstanceProperty::Instance(pReturn); return pReturn; }
	virtual void InitProperty(const TProperty* pProperty) { T::InitProperty(pProperty); InitPropertyData((const TInstancePropertyData*)pProperty->GetItemDataPtr()); }

	virtual void* GetItemDataPtr() { return static_cast<TInstancePropertyData*>(this); }
	virtual void* GetItemDataPtr() const { return const_cast<TInstancePropertyData*>(static_cast<const TInstancePropertyData*>(this)); }
};










template <class T> class TInstanceProperty_GroupList : public TInstancePropertyTemplate<TProperty_GroupList<T> >
{
public:
	TInstanceProperty_GroupList(const char* _file, int _line) : pCreatedFile(_file), nCreatedLine(_line) { nSlayEdPropType = 2; }

	virtual TProperty* NewProperty() const { return new TInstanceProperty_GroupList<T>(pCreatedFile, nCreatedLine); }

	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr)
	{
		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
		{
			for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
			{
				((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->UpdateIDLinks(aIDLinkHash, GetPropertyDataPtrForItem(aPropertyDataPtr, ii));
			}
		}
	}

	virtual bool IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr)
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

	virtual void UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew)
	{
		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
		{
			for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
			{
				((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->UpdateInstanceRef(GetPropertyDataPtrForItem(aPropertyDataPtr, ii), pInstanceOld, pInstanceNew);
			}
		}
	}

	virtual void AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray)
	{
		for (int ii = 0, nTotal = maxItem ? GetListLength(aPropertyDataPtr) : 1; ii < nTotal; ii++)
		{
			for (int jj = 0, nCount = dChild.Length(); jj < nCount; jj++)
			{
				((TInstancePropertyData*)dChild[jj]->GetItemDataPtr())->AccumulateInstanceRef(GetPropertyDataPtrForItem(aPropertyDataPtr, ii), aInstanceArray);
			}
		}
	}

	const char* pCreatedFile;
	int nCreatedLine;
};





























#endif // PROPERTIES_H
