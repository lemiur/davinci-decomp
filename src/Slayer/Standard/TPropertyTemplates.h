#ifndef TPROPERTYTEMPLATES_H
#define TPROPERTYTEMPLATES_H
#include "TProperty.h"
#include "TColorModel.h"
#include "StdIDString.h"
#include "StdMathMatrix.h"















































































































































































































































































































































































































































































































































































































































































































































































template <class Property, class T> class TPropertyTemplate : public TProperty
{
public:

	virtual TProperty* NewProperty() const { return new Property; }

	virtual TArray<T>& GetList(void* aPropertyDataPtr) const { return *static_cast<TArray<T>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr).Length(); }

	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr).Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr).Remove(nArrayIndex); }

	virtual T GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }
	virtual T GetValue(void* aPropertyDataPtr, short nArrayIndex) const
	{
		T aReturn = T();

		if (aPropertyDataPtr)
		{
			if (maxItem)
			{
				if (nArrayIndex >= 0 && nArrayIndex < GetListLength(aPropertyDataPtr))
				{
					aReturn = GetList(aPropertyDataPtr)[nArrayIndex];
				}
			}
			else
			{
				aReturn = *static_cast<T*>(GetPropertyDataPtr(aPropertyDataPtr));
			}
		}

		return aReturn;
	}

	virtual void SetValue(void* aPropertyDataPtr, T newValue, short nArrayIndex)
	{
		if (maxItem)
		{
			if (nArrayIndex < GetListLength(aPropertyDataPtr))
			{
				GetList(aPropertyDataPtr)[nArrayIndex] = newValue;
			}
		}
		else
		{
			*static_cast<T*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
		}
	}


	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
	{
		return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<Property>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
	}

	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
	{
		if (maxItem)
		{
			if (nIndex == -1)
			{
				aArchive << GetList(aPropertyDataPtr);
			}
			else if (nIndex < GetListLength(aPropertyDataPtr))
			{
				aArchive << GetList(aPropertyDataPtr)[nIndex];
			}
		}
		else
		{
			aArchive << *static_cast<T*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}
};




class TProperty_Bool : public TPropertyTemplate<TProperty_Bool, bool>
{
public:
	PROPERTY_RTTI(TProperty_Bool, TProperty)
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;


	virtual ~TProperty_Bool() {}

	virtual unsigned int GetType() const { return 0; }
	virtual const char* GetTypeName() const { return "Boolean"; }
};






class TProperty_Integer : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Integer, TProperty)
	virtual void SetConstraints(int _nMin, int _nMax);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual ~TProperty_Integer() {}
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	int nMin;
	int nMax;


	virtual unsigned int GetType() const { return 1; }
	virtual const char* GetTypeName() const { return "Integer"; }






	virtual TArray<int>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<int>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual int GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual int GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, int newValue, short nArrayIndex);
};










class TProperty_ShortInteger : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_ShortInteger, TProperty)
	virtual void SetConstraints(short _nMin, short _nMax);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual ~TProperty_ShortInteger() {}
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	short nMin;
	short nMax;


	virtual unsigned int GetType() const { return 2; }
	virtual const char* GetTypeName() const { return "Short Integer"; }






	virtual TArray<short>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<short>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual short GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual short GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, short newValue, short nArrayIndex);
};










class TProperty_Float : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Float, TProperty)
	virtual void SetConstraints(float _fMin, float _fMax);
	virtual TString GetValueString(float fValue) const;
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual ~TProperty_Float() {}
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	float fMin;
	float fMax;

	virtual unsigned int GetType() const { return 3; }
	virtual const char* GetTypeName() const { return "Real"; }







	virtual TArray<float>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<float>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual float GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual float GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, float newValue, short nArrayIndex);
};










class TProperty_Color : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Color, TProperty)
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual ~TProperty_Color() {}
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);


	virtual unsigned int GetType() const { return 11; }
	virtual const char* GetTypeName() const { return "Color"; }



	virtual TArray<TRGB>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TRGB>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TRGB GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TRGB GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TRGB newValue, short nArrayIndex);
};










class TProperty_ColorModel : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_ColorModel, TProperty)
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	virtual ~TProperty_ColorModel() {}



	virtual unsigned int GetType() const { return 18; }
	virtual const char* GetTypeName() const { return "ColorModel"; }



	virtual TArray<TColorModel>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TColorModel>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TColorModel GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TColorModel GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TColorModel newValue, short nArrayIndex);
};









class TProperty_String : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_String, TProperty)
	virtual void SetConstraints(int _maxLen);
	TProperty_String();
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual ~TProperty_String() {}
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	int maxLength;

	virtual unsigned int GetType() const { return 4; }
	virtual const char* GetTypeName() const { return "String"; }






	virtual TArray<TString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TString newValue, short nArrayIndex);
};




















































class TProperty_IDString : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_IDString, TProperty)
	virtual void SetConstraints(int _maxLen);
	TProperty_IDString();
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void*, short) const;
	virtual TString GetConstraintsString() const;
	virtual ~TProperty_IDString() {}
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	int maxLength;

	virtual unsigned int GetType() const { return 20; }
	virtual const char* GetTypeName() const { return "String"; }






	virtual TArray<TIDString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TIDString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TIDString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TIDString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TIDString newValue, short nArrayIndex);
};




















































class TProperty_DropList : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_DropList, TProperty)
	virtual void SetConstraints(const TArray<const char*>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	TArray<const char*> dChoose;

	virtual ~TProperty_DropList() {}





	virtual unsigned int GetType() const { return 5; }
	virtual const char* GetTypeName() const { return "Drop List"; }





	virtual TArray<int>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<int>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual int GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual int GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, int newValue, short nArrayIndex);
};










class TProperty_StringDropList : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_StringDropList, TProperty)
	virtual void SetConstraints(const TArray<const char*>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	TArray<const char*> dChoose;

	virtual ~TProperty_StringDropList() {}





	virtual unsigned int GetType() const { return 5; }
	virtual const char* GetTypeName() const { return "Drop List"; }





	virtual TArray<TString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex);
};






















































class TProperty_StringDropIDList : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_StringDropIDList, TProperty)
	virtual void SetConstraints(const TArray<TIDString>& aDropIDStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void*, short) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	TArray<TIDString> dChoose;

	virtual ~TProperty_StringDropIDList() {}





	virtual unsigned int GetType() const { return 22; }
	virtual const char* GetTypeName() const { return "Drop List"; }





	virtual TArray<TIDString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TIDString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TIDString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TIDString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, const TIDString& strValue, short nArrayIndex);
};










class TProperty_DynamicDropList : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_DynamicDropList, TProperty)
	virtual void SetConstraints(const TArray<TString>& aDropStringArray);
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	const TArray<TString>* m_pDropStringArray;

	virtual ~TProperty_DynamicDropList() {}





	virtual unsigned int GetType() const { return 6; }
	virtual const char* GetTypeName() const { return "Dynamic Drop List"; }





	virtual TArray<TString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex);
};










class TProperty_DataDropList : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_DataDropList, TProperty)
	virtual TArray<TString>* GetDropStringArray(void* aPropertyDataPtr);
	virtual void SetConstraints(int nStringArrayOffset);
	TProperty_DataDropList() : m_nStringArrayOffset(-1) {}
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	virtual ~TProperty_DataDropList() {}
	int m_nStringArrayOffset;






	virtual unsigned int GetType() const { return 19; }
	virtual const char* GetTypeName() const { return "Data Drop List"; }





	virtual TArray<TString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex);
};










class TProperty_Group : public TProperty_GroupInterface
{
public:
	PROPERTY_RTTI(TProperty_Group, TProperty_GroupInterface)
	virtual void* GetPropertyDataPtrForItem(void* aPropertyDataPtr, short) const;
	virtual TProperty* NewProperty() const;

	virtual ~TProperty_Group() {}
};







class TProperty_FlagBit : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_FlagBit, TProperty)
	virtual void SetConstraints(unsigned int _nMask);
	virtual unsigned int GetDefaultValue(void*) const;
	virtual unsigned int GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, bool fOn, short nArrayIndex) const;
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual ~TProperty_FlagBit() {}
	virtual TString GetString(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	unsigned int nMask;
	virtual unsigned int GetType() const { return 8; }
	virtual const char* GetTypeName() const { return "Bit"; }
};
















class TProperty_Flags : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Flags, TProperty)
	virtual void SetConstraints(const TArray<TProperty_FlagBit*>& aPropertyFlagBitArray);
	TProperty_Flags() : m_bDestroyChildren(false) {}
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	TArray<TProperty_FlagBit*> dBitList;
	bool m_bDestroyChildren;
	virtual ~TProperty_Flags() { if (m_bDestroyChildren) ClearAndDelete(dBitList); }





	virtual unsigned int GetType() const { return 9; }
	virtual const char* GetTypeName() const { return "Flags"; }
	void AddBit(TProperty_FlagBit* pBit) { dBitList.Add(pBit); }
	virtual TArray<TProperty_FlagBit*>* GetBits() { return &dBitList; }





	virtual TArray<unsigned int>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<unsigned int>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual unsigned int GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual unsigned int GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, unsigned int newValue, short nArrayIndex);
};










class TProperty_Controller : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Controller, TProperty)
	virtual void SetConstraints(const TArray<const char*>& aGroupDescArray, const TArray<TProperty_Group*>& aPropertyGroupArray, const TArray<TControllerHandler>& aControllerHandlerArray);
	virtual void AddChildGroup(const char* pszDesc, TProperty_Group* pChild, const TControllerHandler& aControllerHandler);
	virtual TControllerInterface<int, void>* GetController(void* aPropertyDataPtr, short nArrayIndex) const;
	TProperty_Controller() : m_bDestroyChildren(false) {}
	virtual void InitProperty(const TProperty* pProperty);
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual bool Equals(const TProperty*, bool) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault);
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex);
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);
	TArray<const char*> dDesc;
	TArray<TProperty_Group*> dChild;
	TArray<TControllerHandler> dControllerHandlers;
	virtual ~TProperty_Controller() { if (m_bDestroyChildren) ClearAndDelete(dChild); }
	bool m_bDestroyChildren;




	virtual unsigned int GetType() const { return 10; }
	virtual const char* GetTypeName() const { return "Controller"; }





	virtual TArray<TProperty*>* GetChildren() { return reinterpret_cast<TArray<TProperty*>*>(&dChild); }



	virtual void* GetPropertyDataPtrForChildGroup(void* aPropertyDataPtr, short nArrayIndex) const { return GetController(aPropertyDataPtr, nArrayIndex)->m_pData; }

	virtual TArray<TControllerInterface<int, void> >* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TControllerInterface<int, void> >*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual void SetListLength(void* aPropertyDataPtr, int nLength) { GetList(aPropertyDataPtr)->SetAllocLength(nLength); }

	virtual void* GetPropertyDataPtrForItem(void* aPropertyDataPtr, short nArrayIndex) const { return GetController(aPropertyDataPtr, nArrayIndex); }
	virtual int GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual int GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual void SetValue(void* aPropertyDataPtr, int newValue, short nArrayIndex);
	virtual void SerializeItem(TArchive& aArchive, TControllerInterface<int, void>* pController, TControllerInterface<int, void>* pControllerDefault);
	virtual short AddItemPrim(void* aPropertyDataPtr);
};











class TProperty_Transform : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Transform, TProperty)
	virtual TProperty* NewProperty() const;
	virtual TString GetString(void*, short) const;
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	virtual ~TProperty_Transform() {}



	virtual unsigned int GetType() const { return 13; }
	virtual const char* GetTypeName() const { return "Transform"; }



	virtual TArray<TMatrix4>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TMatrix4>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TMatrix4 GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TMatrix4 GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TMatrix4& newValue, short nArrayIndex);
};









class TProperty_Resource : public TProperty
{
public:
	PROPERTY_RTTI(TProperty_Resource, TProperty)
	virtual void SetConstraints(const char* _pszPath, const char* _pszInitialFolder, const char* _pszExt);
	virtual TString GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void InitProperty(const TProperty* pProperty);
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual bool IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex);
	const char* pszPath;
	virtual ~TProperty_Resource() {}
	const char* pszInitialFolder;
	const char* pszExt;
	virtual TString GetValue(void*, short) const = 0;
	virtual void SetValue(void*, TString, short) = 0;
	virtual const char* GetTypeName() const { return "Resource"; }
	virtual unsigned int GetType() const { return 14; }
	TProperty_Resource() { pszPath = 0; pszInitialFolder = 0; pszExt = 0; }
};














class TProperty_ResourceString : public TProperty_Resource
{
public:
	PROPERTY_RTTI(TProperty_ResourceString, TProperty_Resource)
	virtual TString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TString newValue, short nArrayIndex);
	virtual TProperty* NewProperty() const { return new TProperty_ResourceString; }

	virtual unsigned int GetType() const { return 15; }
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex);
	virtual TArray<TString>* GetList(void* aPropertyDataPtr) const { return static_cast<TArray<TString>*>(GetPropertyDataPtr(aPropertyDataPtr)); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }

	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
};



#endif
