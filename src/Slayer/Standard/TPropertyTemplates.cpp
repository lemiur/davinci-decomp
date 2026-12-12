#include "TPropertyTemplates.h"
#include "StdSimple.h"
#include "stdMemory.h"
#include "StdMathTrig.h"

// The archive operator is supplied by the matrix header in the original build.
TArchive& operator<<(TArchive& archive, TMatrix4& matrix);
// flags: -inline auto,level=8,bottomup
// Controller array growth calls SetAllocLength, and the ID range loop calls Add.






































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































TString TProperty_Bool::GetString(void* pCurrent, short nArrayIndex) const
{
	TString strReturn;

	switch (GetValue(pCurrent, nArrayIndex))
	{

	case false:
		strReturn = "false";
		break;

	case true:

		strReturn = "true";
		break;
	}









	return strReturn;
}





void TProperty_Integer::SetConstraints(int _nMin, int _nMax)
{
	nMin = _nMin;
	nMax = _nMax;
}

void TProperty_Integer::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_Integer* pPropertyInteger = static_cast<const TProperty_Integer*>(pProperty);
	SetConstraints(pPropertyInteger->nMin, pPropertyInteger->nMax);
}

TProperty* TProperty_Integer::NewProperty() const
{
	return new TProperty_Integer;
}

bool TProperty_Integer::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	const TProperty_Integer* pPropertyInteger = static_cast<const TProperty_Integer*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMin == pPropertyInteger->nMin && nMax == pPropertyInteger->nMax;
}



int TProperty_Integer::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


int TProperty_Integer::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	int nReturn = (-2147483647 - 1);

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<int>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				nReturn = aList[nArrayIndex];
			}
		}
		else
		{
			nReturn = *static_cast<int*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return nReturn;
}

void TProperty_Integer::SetValue(void* aPropertyDataPtr, int newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<int*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_Integer::GetString(void* pCurrent, short nArrayIndex) const
{
	return TString("%d", GetValue(pCurrent, nArrayIndex));
}

TString TProperty_Integer::GetConstraintsString() const
{
	return TString("min: %d, max: %d %s", nMin, nMax, *TProperty::GetConstraintsString());
}

bool TProperty_Integer::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_Integer>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_Integer::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<int*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





void TProperty_ShortInteger::SetConstraints(short _nMin, short _nMax)
{
	nMin = _nMin;
	nMax = _nMax;
}

void TProperty_ShortInteger::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_ShortInteger* pPropertyShortInteger = static_cast<const TProperty_ShortInteger*>(pProperty);
	SetConstraints(pPropertyShortInteger->nMin, pPropertyShortInteger->nMax);
}

TProperty* TProperty_ShortInteger::NewProperty() const
{
	return new TProperty_ShortInteger;
}

bool TProperty_ShortInteger::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	const TProperty_ShortInteger* pPropertyShortInteger = static_cast<const TProperty_ShortInteger*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMin == pPropertyShortInteger->nMin && nMax == pPropertyShortInteger->nMax;
}



short TProperty_ShortInteger::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


short TProperty_ShortInteger::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	short nReturn = -32767;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<short>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				nReturn = aList[nArrayIndex];
			}
		}
		else
		{
			nReturn = *static_cast<short*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return nReturn;
}

void TProperty_ShortInteger::SetValue(void* aPropertyDataPtr, short newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<short*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_ShortInteger::GetString(void* pCurrent, short nArrayIndex) const
{
	return TString("%d", GetValue(pCurrent, nArrayIndex));
}

TString TProperty_ShortInteger::GetConstraintsString() const
{
	return TString("min: %d, max: %d %s", nMin, nMax, *TProperty::GetConstraintsString());
}

bool TProperty_ShortInteger::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_ShortInteger>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_ShortInteger::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<short*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





void TProperty_Float::SetConstraints(float _fMin, float _fMax)
{
	fMin = _fMin;
	fMax = _fMax;
}

void TProperty_Float::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_Float* pPropertyFloat = static_cast<const TProperty_Float*>(pProperty);
	SetConstraints(pPropertyFloat->fMin, pPropertyFloat->fMax);
}

TProperty* TProperty_Float::NewProperty() const
{
	return new TProperty_Float;
}

bool TProperty_Float::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	const TProperty_Float* pPropertyFloat = static_cast<const TProperty_Float*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && fMin == pPropertyFloat->fMin && fMax == pPropertyFloat->fMax;
}



float TProperty_Float::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


float TProperty_Float::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	float fReturn = -3.402823466e+38f;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<float>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				fReturn = aList[nArrayIndex];
			}
		}
		else
		{
			fReturn = *static_cast<float*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return fReturn;
}

void TProperty_Float::SetValue(void* aPropertyDataPtr, float newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<float*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_Float::GetString(void* pCurrent, short nArrayIndex) const
{
	return GetValueString(GetValue(pCurrent, nArrayIndex));
}

TString TProperty_Float::GetConstraintsString() const
{
	TString strReturn;

	strReturn.Set("min: %s, max: %s %s", *GetValueString(fMin), *GetValueString(fMax), *TProperty::GetConstraintsString());

	return strReturn;
}

TString TProperty_Float::GetValueString(float fValue) const // NONMATCHING: needs inline abs.s in MAbs(float) in StdMathTrig.h
{
	TString strReturn;

	strReturn.Set(MAbs(fValue) >= 100000000 ? "%0.4e" : "%0.4f", fValue);

	return strReturn;
}

bool TProperty_Float::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_Float>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_Float::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<float*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





TProperty* TProperty_Color::NewProperty() const
{
	return new TProperty_Color;
}



TRGB TProperty_Color::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TRGB TProperty_Color::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TRGB rgbReturn(0.0f, 0.0f, 0.0f);

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TRGB>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				rgbReturn = aList[nArrayIndex];
			}
		}
		else
		{
			rgbReturn = *static_cast<TRGB*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return rgbReturn;
}

void TProperty_Color::SetValue(void* aPropertyDataPtr, TRGB newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<TRGB*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_Color::GetString(void* pCurrent, short nArrayIndex) const
{
	TRGB rgb = GetValue(pCurrent, nArrayIndex);
	return TString("r: %0.3f, g: %0.3f, b: %0.3f", rgb.r, rgb.g, rgb.b);
}

bool TProperty_Color::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_Color>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_Color::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TRGB*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





TProperty* TProperty_ColorModel::NewProperty() const
{
	return new TProperty_ColorModel;
}



TColorModel TProperty_ColorModel::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TColorModel TProperty_ColorModel::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TColorModel aColorModel;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TColorModel>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				aColorModel = aList[nArrayIndex];
			}
		}
		else
		{
			aColorModel = *static_cast<TColorModel*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return aColorModel;
}

void TProperty_ColorModel::SetValue(void* aPropertyDataPtr, TColorModel newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<TColorModel*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_ColorModel::GetString(void* pCurrent, short nArrayIndex) const
{
	TColorModel aColorModel = GetValue(pCurrent, nArrayIndex);
	return TString("%d Colors", aColorModel.m_nCount);
}

void TProperty_ColorModel::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TColorModel*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





TProperty_String::TProperty_String()
{
	maxLength = 0;
}




void TProperty_String::SetConstraints(int _maxLen) { maxLength = _maxLen; }

void TProperty_String::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_String*>(pProperty)->maxLength);
}

TProperty* TProperty_String::NewProperty() const
{
	return new TProperty_String;
}

bool TProperty_String::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	const TProperty_String* pPropertyString = static_cast<const TProperty_String*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pPropertyString->maxLength;
}



TString TProperty_String::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TString TProperty_String::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TString strReturn("{ Undefined }");

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				strReturn = aList[nArrayIndex];
			}
		}
		else
		{
			strReturn = *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return strReturn;
}

void TProperty_String::SetValue(void* aPropertyDataPtr, TString newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}



TString TProperty_String::GetString(void* pCurrent, short nArrayIndex) const { return GetValue(pCurrent, nArrayIndex); }


TString TProperty_String::GetConstraintsString() const
{
	return maxLength ? TString("max length: %d %s", maxLength, *TProperty::GetConstraintsString()) : TProperty::GetConstraintsString();
}

bool TProperty_String::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_String>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_String::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}




















































































































TProperty_IDString::TProperty_IDString()
{
	maxLength = 0;
}




void TProperty_IDString::SetConstraints(int _maxLen) { maxLength = _maxLen; }

void TProperty_IDString::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_IDString*>(pProperty)->maxLength);
}

TProperty* TProperty_IDString::NewProperty() const
{
	return new TProperty_IDString;
}

bool TProperty_IDString::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	const TProperty_IDString* pPropertyString = static_cast<const TProperty_IDString*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && maxLength == pPropertyString->maxLength;
}



TIDString TProperty_IDString::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TIDString TProperty_IDString::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TIDString strReturn("{ Undefined }");

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TIDString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				strReturn = aList[nArrayIndex];
			}
		}
		else
		{
			strReturn = *static_cast<TIDString*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return strReturn;
}

void TProperty_IDString::SetValue(void* aPropertyDataPtr, TIDString newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<TIDString*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_IDString::GetString(void*, short) const
{

	IStandard->base.pAbort(*TString("This function not supported in final builds!"));
	return TString();



}

TString TProperty_IDString::GetConstraintsString() const
{
	return maxLength ? TString("max length: %d %s", maxLength, *TProperty::GetConstraintsString()) : TProperty::GetConstraintsString();
}

bool TProperty_IDString::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_IDString>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_IDString::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TIDString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}


























































































































void TProperty_DropList::SetConstraints(const TArray<const char*>& aDropStringArray) { dChoose = aDropStringArray; }


void TProperty_DropList::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_DropList*>(pProperty)->dChoose);
}

TProperty* TProperty_DropList::NewProperty() const
{
	return new TProperty_DropList;
}

bool TProperty_DropList::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_DropList* pPropertyDropList = static_cast<const TProperty_DropList*>(pProperty);

		if (dChoose.Length() == pPropertyDropList->dChoose.Length())
		{
			bReturn = true;

			for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
			{
				if (StrCmp(dChoose[ii], pPropertyDropList->dChoose[ii]))
				{
					bReturn = false;
					break;
				}
			}
		}
	}

	return bReturn;
}



int TProperty_DropList::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


int TProperty_DropList::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	int nReturn = -1;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<int>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				nReturn = aList[nArrayIndex];
			}
		}
		else
		{
			nReturn = *static_cast<int*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return nReturn;
}

void TProperty_DropList::SetValue(void* aPropertyDataPtr, int newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<int*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_DropList::GetString(void* pCurrent, short nArrayIndex) const
{
	int nIndex = GetValue(pCurrent, nArrayIndex);


	return TString(nIndex >= 0 ? dChoose[nIndex] : "{ Undefined }");
}

bool TProperty_DropList::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_DropList>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_DropList::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
{
	struct TInline
	{
		static void SerializeItem(TArchive& aArchive, int& nIndex, TArray<const char*>& dChoose, const char* pszDesc)
		{
			if (aArchive.version >= 0x52011)
			{
				if (aArchive.IsReading())
				{
					int len;
					char szStrDesc[256];

					aArchive << len;
					aArchive.Serialize(szStrDesc, len);
					szStrDesc[len] = 0;

					for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
					{
						if (!StrCmp(dChoose[ii], szStrDesc))
						{
							nIndex = ii;
							break;
						}
					}
				}
				else
				{
					TString strTemp(nIndex >= 0 ? dChoose[nIndex] : "{ Undefined }");
					aArchive << strTemp;
				}
			}
			else
			{
				int nTemp = nIndex;
				aArchive << nTemp;
				if (nTemp < dChoose.Length())
					nIndex = nTemp;
			}
		}
	};











	if (maxItem)
	{
		if (nIndex == -1)
		{
			TArray<int>& aList = *GetList(aPropertyDataPtr);

			if (aArchive.version >= 0x52011)
			{
				int nCount = aList.Length();

				aArchive << nCount;

				if (aArchive.IsReading())
				{
					int ii = aList.Length();

					aList.SetLength(nCount);

					for (; ii < nCount; ++ii)
					{
						aList[ii] = -1;
					}
				}

				for (int ii = 0; ii < nCount; ++ii)
				{
					TInline::SerializeItem(aArchive, aList[ii], dChoose, pszDesc);
				}
			}
			else
			{
				int nChooseCount = dChoose.Length();

				aArchive << aList;

				for (int ii = 0, iTotal = aList.Length(); ii < iTotal; ++ii)
				{
					if (aList[ii] >= nChooseCount)
					{

						aList[ii] = 0;
					}
				}
			}
		}
		else if (nIndex < GetListLength(aPropertyDataPtr))
		{
			TInline::SerializeItem(aArchive, (*GetList(aPropertyDataPtr))[nIndex], dChoose, pszDesc);
		}
	}
	else
	{
		TInline::SerializeItem(aArchive, *static_cast<int*>(GetPropertyDataPtr(aPropertyDataPtr)), dChoose, pszDesc);
	}
}







void TProperty_StringDropList::SetConstraints(const TArray<const char*>& aDropStringArray) { dChoose = aDropStringArray; }


void TProperty_StringDropList::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_StringDropList*>(pProperty)->dChoose);
}

TProperty* TProperty_StringDropList::NewProperty() const
{
	return new TProperty_StringDropList;
}

bool TProperty_StringDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_StringDropList* pPropertyStringDropList = static_cast<const TProperty_StringDropList*>(pProperty);

		if (dChoose.Length() == pPropertyStringDropList->dChoose.Length())
		{
			bReturn = true;

			for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
			{
				if (StrCmp(dChoose[ii], pPropertyStringDropList->dChoose[ii]))
				{
					bReturn = false;
					break;
				}
			}
		}
	}

	return bReturn;
}



TString TProperty_StringDropList::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TString TProperty_StringDropList::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TString strReturn;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				strReturn = aList[nArrayIndex];
			}
		}
		else
		{
			strReturn = *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return strReturn;
}

void TProperty_StringDropList::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = strValue;
		}
	}
	else
	{
		*static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr)) = strValue;
	}

}


TString TProperty_StringDropList::GetString(void* pCurrent, short nArrayIndex) const { return GetValue(pCurrent, nArrayIndex); }


bool TProperty_StringDropList::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_StringDropList>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_StringDropList::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





































































































































































































































void TProperty_StringDropIDList::SetConstraints(const TArray<TIDString>& aDropIDStringArray) { dChoose = aDropIDStringArray; }


void TProperty_StringDropIDList::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_StringDropIDList*>(pProperty)->dChoose);
}

TProperty* TProperty_StringDropIDList::NewProperty() const
{
	return new TProperty_StringDropIDList;
}

bool TProperty_StringDropIDList::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_StringDropIDList* pPropertyStringDropIDList = static_cast<const TProperty_StringDropIDList*>(pProperty);

		if (dChoose.Length() == pPropertyStringDropIDList->dChoose.Length())
		{
			bReturn = true;

			for (int ii = 0, iTotal = dChoose.Length(); ii < iTotal; ++ii)
			{
				if (dChoose[ii] != pPropertyStringDropIDList->dChoose[ii])
				{
					bReturn = false;
					break;
				}
			}
		}
	}

	return bReturn;
}



TIDString TProperty_StringDropIDList::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TIDString TProperty_StringDropIDList::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TIDString strReturn;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TIDString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				strReturn = aList[nArrayIndex];
			}
		}
		else
		{
			strReturn = *static_cast<TIDString*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return strReturn;
}

void TProperty_StringDropIDList::SetValue(void* aPropertyDataPtr, const TIDString& strValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = strValue;
		}
	}
	else
	{
		*static_cast<TIDString*>(GetPropertyDataPtr(aPropertyDataPtr)) = strValue;
	}

}
TString TProperty_StringDropIDList::GetString(void*, short) const
{

	IStandard->base.pAbort(*TString("This function not supported in final builds!"));
	return TString();



}

bool TProperty_StringDropIDList::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_StringDropIDList>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_StringDropIDList::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TIDString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}








void TProperty_DynamicDropList::SetConstraints(const TArray<TString>& aDropStringArray) { m_pDropStringArray = &aDropStringArray; }

void TProperty_DynamicDropList::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(*static_cast<const TProperty_DynamicDropList*>(pProperty)->m_pDropStringArray);
}

TProperty* TProperty_DynamicDropList::NewProperty() const
{
	return new TProperty_DynamicDropList;
}

bool TProperty_DynamicDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const
{












	return TProperty::Equals(pProperty, bCompareDesc) && m_pDropStringArray == static_cast<const TProperty_DynamicDropList*>(pProperty)->m_pDropStringArray;
}



TString TProperty_DynamicDropList::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TString TProperty_DynamicDropList::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TString strReturn;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				strReturn = aList[nArrayIndex];
			}
		}
		else
		{
			strReturn = *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return strReturn;
}

void TProperty_DynamicDropList::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = strValue;
		}
	}
	else
	{
		*static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr)) = strValue;
	}

}


TString TProperty_DynamicDropList::GetString(void* pCurrent, short nArrayIndex) const { return GetValue(pCurrent, nArrayIndex); }


bool TProperty_DynamicDropList::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_DynamicDropList>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_DynamicDropList::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





TArray<TString>* TProperty_DataDropList::GetDropStringArray(void* aPropertyDataPtr)
{
	return reinterpret_cast<TArray<TString>*>((char*)aPropertyDataPtr + m_nStringArrayOffset);
}




void TProperty_DataDropList::SetConstraints(int nStringArrayOffset) { m_nStringArrayOffset = nStringArrayOffset; }

void TProperty_DataDropList::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_DataDropList*>(pProperty)->m_nStringArrayOffset);
}

TProperty* TProperty_DataDropList::NewProperty() const
{
	return new TProperty_DataDropList;
}

bool TProperty_DataDropList::Equals(const TProperty* pProperty, bool bCompareDesc) const
{












	return TProperty::Equals(pProperty, bCompareDesc) && m_nStringArrayOffset == static_cast<const TProperty_DataDropList*>(pProperty)->m_nStringArrayOffset;
}



TString TProperty_DataDropList::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TString TProperty_DataDropList::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TString strReturn;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				strReturn = aList[nArrayIndex];
			}
		}
		else
		{
			strReturn = *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return strReturn;
}

void TProperty_DataDropList::SetValue(void* aPropertyDataPtr, const TString& strValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = strValue;
		}
	}
	else
	{
		*static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr)) = strValue;
	}

}


TString TProperty_DataDropList::GetString(void* pCurrent, short nArrayIndex) const { return GetValue(pCurrent, nArrayIndex); }


bool TProperty_DataDropList::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_DataDropList>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_DataDropList::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





TProperty* TProperty_Group::NewProperty() const
{
	return new TProperty_Group;
}




void* TProperty_Group::GetPropertyDataPtrForItem(void* aPropertyDataPtr, short) const { return aPropertyDataPtr; }








void TProperty_FlagBit::SetConstraints(unsigned int _nMask) { nMask = _nMask; }

void TProperty_FlagBit::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);

	SetConstraints(static_cast<const TProperty_FlagBit*>(pProperty)->nMask);
}

TProperty* TProperty_FlagBit::NewProperty() const
{
	return new TProperty_FlagBit;
}

bool TProperty_FlagBit::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	const TProperty_FlagBit* pPropertyFlagBit = static_cast<const TProperty_FlagBit*>(pProperty);
	return TProperty::Equals(pProperty, bCompareDesc) && nMask == pPropertyFlagBit->nMask;
}




unsigned int TProperty_FlagBit::GetDefaultValue(void*) const { return nMask; }

unsigned int TProperty_FlagBit::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	unsigned int nReturn = 0;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<unsigned int>& aList = *static_cast<TArray<unsigned int>*>(GetPropertyDataPtr(aPropertyDataPtr));

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				nReturn = aList[nArrayIndex];
			}
		}
		else
		{
			nReturn = *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return nReturn & nMask;
}

void TProperty_FlagBit::SetValue(void* aPropertyDataPtr, bool fOn, short nArrayIndex) const
{
	unsigned int newValue;

	if (maxItem)
	{
		newValue = (*static_cast<TArray<unsigned int>*>(GetPropertyDataPtr(aPropertyDataPtr)))[nArrayIndex];
	}
	else
	{
		newValue = *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
	}

	if (fOn)
	{
		newValue |= nMask;
	}
	else
	{
		newValue &= ~nMask;
	}

	if (maxItem)
	{
		if (nArrayIndex < static_cast<TArray<unsigned int>*>(GetPropertyDataPtr(aPropertyDataPtr))->Length())
		{
			(*static_cast<TArray<unsigned int>*>(GetPropertyDataPtr(aPropertyDataPtr)))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_FlagBit::GetString(void* aPropertyDataPtr, short nArrayIndex) const
{


	TString strReturn;

	if ((nMask & GetValue(aPropertyDataPtr, nArrayIndex)) == nMask)
	{
		strReturn = "On";
	}
	else
	{
		strReturn = "Off";
	}

	return strReturn;
}

bool TProperty_FlagBit::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_FlagBit>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_FlagBit::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
{
	unsigned int nTempMask = GetValue(aPropertyDataPtr, nIndex);

	aArchive << nTempMask;
	SetValue(aPropertyDataPtr, (nTempMask & nMask) ? 1 : 0, nIndex);
}





void TProperty_Flags::SetConstraints(const TArray<TProperty_FlagBit*>& aPropertyFlagBitArray)
{
	for (int ii = 0, iTotal = aPropertyFlagBitArray.Length(); ii < iTotal; ++ii)
	{
		dBitList.Add(static_cast<TProperty_FlagBit*>(aPropertyFlagBitArray[ii]->DuplicateProperty()));
	}
}

void TProperty_Flags::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_Flags* pPropertyFlags = static_cast<const TProperty_Flags*>(pProperty);
	SetConstraints(pPropertyFlags->dBitList);
	m_bDestroyChildren = pPropertyFlags->m_bDestroyChildren;
}

TProperty* TProperty_Flags::NewProperty() const
{
	return new TProperty_Flags;
}



bool TProperty_Flags::Equals(const TProperty* pProperty, bool bCompareDesc) const { return TProperty::Equals(pProperty, bCompareDesc); }




unsigned int TProperty_Flags::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


unsigned int TProperty_Flags::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	unsigned int nReturn = 0;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<unsigned int>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				nReturn = aList[nArrayIndex];
			}
		}
		else
		{
			nReturn = *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return nReturn;
}

void TProperty_Flags::SetValue(void* aPropertyDataPtr, unsigned int newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

TString TProperty_Flags::GetString(void* pCurrent, short nArrayIndex) const
{
	TString dst("{");
	unsigned int v = GetValue(pCurrent, nArrayIndex);
	bool bFirst = true;

	for (int i = 0; i < dBitList.Length(); ++i)
	{
		if ((dBitList[i]->nMask & v) == dBitList[i]->nMask)
		{
			if (bFirst)
			{
				bFirst = false;
			}

			else
				dst += " + ";


			dst += dBitList[i]->pszDesc;
		}
	}

	dst += "}";

	return dst;
}

bool TProperty_Flags::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_Flags>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}

void TProperty_Flags::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
{
	unsigned int mask = 0;
	for (int i = 0; i < dBitList.Length(); ++i)
		mask |= dBitList[i]->nMask;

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
		if (aArchive.IsReading())
		{
			unsigned int value;
			aArchive << value;
			unsigned int curValue = *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
			curValue &= ~mask;
			curValue |= value & mask;
			*static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr)) = curValue;
		}
		else
		{
			unsigned int value = *static_cast<unsigned int*>(GetPropertyDataPtr(aPropertyDataPtr));
			value &= mask;
			aArchive << value;
		}
	}
}





void TProperty_Controller::SetConstraints(const TArray<const char*>& aGroupDescArray, const TArray<TProperty_Group*>& aPropertyGroupArray, const TArray<TControllerHandler>& aControllerHandlerArray)
{
	for (int ii = 0, iTotal = aPropertyGroupArray.Length(); ii < iTotal; ++ii)
	{
		AddChildGroup(aGroupDescArray[ii], aPropertyGroupArray[ii] ? static_cast<TProperty_Group*>(aPropertyGroupArray[ii]->DuplicateProperty()) : 0, aControllerHandlerArray[ii]);
	}
}

void TProperty_Controller::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_Controller* pPropertyController = static_cast<const TProperty_Controller*>(pProperty);
	SetConstraints(pPropertyController->dDesc, pPropertyController->dChild, pPropertyController->dControllerHandlers);
	m_bDestroyChildren = pPropertyController->m_bDestroyChildren;
}

TProperty* TProperty_Controller::NewProperty() const
{
	return new TProperty_Controller;
}












bool TProperty_Controller::Equals(const TProperty*, bool) const { return false; }

TControllerInterface<int, void>* TProperty_Controller::GetController(void* aPropertyDataPtr, short nArrayIndex) const
{
	TControllerInterface<int, void>* pReturn = 0;

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TControllerInterface<int, void> >& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				pReturn = &aList[nArrayIndex];
			}
		}
		else
		{
			pReturn = static_cast<TControllerInterface<int, void>*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return pReturn;
}



int TProperty_Controller::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


int TProperty_Controller::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, nArrayIndex);

	return pController ? pController->m_nTrait : -1;
}

void TProperty_Controller::SetValue(void* aPropertyDataPtr, int newValue, short nArrayIndex)
{
	if (TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, nArrayIndex))
	{
		if (pController->m_pData)
		{
			dControllerHandlers[pController->m_nTrait].aDestructor(pController->m_pData);
			pController->m_pData = 0;
		}

		pController->m_nTrait = newValue;

		if (dControllerHandlers[pController->m_nTrait].aConstructor)
		{
			pController->m_pData = dControllerHandlers[pController->m_nTrait].aConstructor();
		}
	}
}

TString TProperty_Controller::GetString(void* pCurrent, short nArrayIndex) const
{
	int nIndex = GetValue(pCurrent, nArrayIndex);

	return TString(nIndex != -1 ? dDesc[nIndex] : "{ Undefined }");
}

void TProperty_Controller::AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault)
{
	short value = AddItemPrim(aPropertyDataPtr);
	int nDefault = GetValue(aPropertyDataPtrDefault, 0);

	SetValue(aPropertyDataPtr, 0 >= nDefault ? 0 : nDefault, value);
}

short TProperty_Controller::AddItemPrim(void* aPropertyDataPtr)
{
	short nReturn = GetList(aPropertyDataPtr)->Add(TControllerInterface<int, void>());
	TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, nReturn);

	pController->m_nTrait = 0;
	pController->m_pData = 0;

	return nReturn;
}

bool TProperty_Controller::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	bool bReturn = false;
	TProperty_Controller* pPropertyController = rtti_cast<TProperty_Controller>(pProperty2);
	TControllerInterface<int, void>* pController = GetController(aPropertyDataPtr, nArrayIndex);
	TControllerInterface<int, void>* pController2 = pPropertyController->GetController(aPropertyDataPtr2, nArrayIndex);

	if (pController == pController2)
	{
		bReturn = true;
	}
	else if (pController && pController2 && pController->m_nTrait == pController2->m_nTrait)
	{
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];
		TProperty_Group* pPropertyGroup2 = pPropertyController->dChild[pController2->m_nTrait];

		if (!pPropertyGroup && !pPropertyGroup2)
		{
			bReturn = true;
		}
		else if (pPropertyGroup && pPropertyGroup2 && pPropertyGroup->dChild.Length() == pPropertyGroup2->dChild.Length())
		{
			TControllerInterface<int, void>* pControllerDefault = GetController(aPropertyDataPtrDefault, 0);

			if (pPropertyGroup->IsEqual(pController->m_pData, pPropertyGroup2, pController2->m_pData, pControllerDefault ? pControllerDefault->m_pData : 0, -1))
			{
				bReturn = true;
			}
		}
	}

	return bReturn;
}

void TProperty_Controller::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex)
{
	TControllerInterface<int, void>* pControllerDefault = GetController(aPropertyDataPtrDefault, 0);

	if (maxItem && nIndex == -1)
	{
		int iTotal = GetListLength(aPropertyDataPtr);

		if (aArchive.IsReading())
		{
			for (int ii = iTotal - 1; ii >= 0; --ii)
			{
				RemoveItem(aPropertyDataPtr, ii);
			}
		}

		aArchive << iTotal;

		if (aArchive.IsReading())
		{
			SetListLength(aPropertyDataPtr, iTotal);
		}

		for (int ii = 0; ii < iTotal; ++ii)
		{
			SerializeItem(aArchive, GetController(aPropertyDataPtr, aArchive.IsReading() ? AddItemPrim(aPropertyDataPtr) : ii), pControllerDefault);
		}
	}
	else
	{
		SerializeItem(aArchive, GetController(aPropertyDataPtr, nIndex), pControllerDefault);
	}
}

void TProperty_Controller::SerializeItem(TArchive& aArchive, TControllerInterface<int, void>* pController, TControllerInterface<int, void>* pControllerDefault)
{
	bool bContinue = true;

	if (aArchive.version >= 0x42003)
	{
		if (aArchive.IsReading())
		{
			TString strType;

			aArchive << strType;

			if (pController->m_pData)
			{
				dControllerHandlers[pController->m_nTrait].aDestructor(pController->m_pData);
				pController->m_pData = 0;
			}

			pController->m_nTrait = -1;

			for (int ii = 0, iTotal = dDesc.Length(); ii < iTotal; ++ii)
			{
				if (!StrCmp(dDesc[ii], *strType))
				{
					pController->m_nTrait = ii;
					break;
				}
			}

			if (pController->m_nTrait < 0)
			{
				pController->m_nTrait = 0;
				bContinue = false;
			}

			int nPos = aArchive.Pos();

			int nSize = aArchive.SizePush() - nPos;

			if (nSize < 5)
			{
				bContinue = false;
			}
		}
		else
		{
			TString strTemp(pController && pController->m_nTrait != -1 ? dDesc[pController->m_nTrait] : "{ Undefined }");

			aArchive << strTemp;
			aArchive.SizePush();
		}
	}
	else
	{
		aArchive << pController->m_nTrait;
	}

	if (pController && pController->m_nTrait != -1)
	{
		TProperty_Group* pPropertyGroup = dChild[pController->m_nTrait];

		if (pPropertyGroup && pPropertyGroup->dChild.Length())
		{
			if (aArchive.IsReading())
			{
				pController->m_pData = dControllerHandlers[pController->m_nTrait].aConstructor ? dControllerHandlers[pController->m_nTrait].aConstructor() : 0;
			}

			if (bContinue)
			{
				if (pControllerDefault && pController->m_nTrait != pControllerDefault->m_nTrait)
				{
					pControllerDefault = 0;
				}

				pPropertyGroup->SerializeProperty(aArchive, pController->m_pData, pControllerDefault ? pControllerDefault->m_pData : 0, -1);
			}
		}
		else if (aArchive.IsReading())
		{
			pController->m_pData = 0;
		}
	}

	if (aArchive.version >= 0x42003)
	{
		aArchive.SizePop();
	}
}

void TProperty_Controller::AddChildGroup(const char* pszDesc, TProperty_Group* pChild, const TControllerHandler& aControllerHandler)
{
	dDesc.Add(pszDesc);
	dChild.Add(pChild);
	dControllerHandlers.Add(aControllerHandler);
}





TProperty* TProperty_Transform::NewProperty() const
{
	return new TProperty_Transform;
}



TMatrix4 TProperty_Transform::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }


TMatrix4 TProperty_Transform::GetValue(void* aPropertyDataPtr, short nArrayIndex) const // NONMATCHING: needs inline TMatrix4::Identity in StdMathMatrix.h
{
	TMatrix4 aReturn(!aPropertyDataPtr);

	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TMatrix4>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
			{
				aReturn = aList[nArrayIndex];
			}
		}
		else
		{
			aReturn = *static_cast<TMatrix4*>(GetPropertyDataPtr(aPropertyDataPtr));
		}
	}

	return aReturn;
}

void TProperty_Transform::SetValue(void* aPropertyDataPtr, TMatrix4& newValue, short nArrayIndex)
{
	if (maxItem)
	{
		if (nArrayIndex < GetList(aPropertyDataPtr)->Length())
		{
			(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
		}
	}
	else
	{
		*static_cast<TMatrix4*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}



TString TProperty_Transform::GetString(void*, short) const { return TString("{ Many numbers! }"); }


void TProperty_Transform::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex) // NONMATCHING: needs inline matrix archive operator in StdMathMatrix.h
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
		aArchive << *static_cast<TMatrix4*>(GetPropertyDataPtr(aPropertyDataPtr));
	}
}





void TProperty_Resource::SetConstraints(const char* _pszPath, const char* _pszInitialFolder, const char* _pszExt)
{
	pszPath = _pszPath;
	pszInitialFolder = _pszInitialFolder;
	pszExt = _pszExt;
}

void TProperty_Resource::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_Resource* pPropertyResource = static_cast<const TProperty_Resource*>(pProperty);
	SetConstraints(pPropertyResource->pszPath, pPropertyResource->pszInitialFolder, pPropertyResource->pszExt);
}

bool TProperty_Resource::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (TProperty::Equals(pProperty, bCompareDesc))
	{
		const TProperty_Resource* pPropertyResource = static_cast<const TProperty_Resource*>(pProperty);

		if (!StrCmp(pszPath, pPropertyResource->pszPath) &&
			!StrCmp(pszInitialFolder, pPropertyResource->pszInitialFolder) &&
			!StrCmp(pszExt, pPropertyResource->pszExt))
		{
			bReturn = true;
		}
	}

	return bReturn;
}



TString TProperty_Resource::GetDefaultValue(void* aPropertyDataPtrDefault) const { return GetValue(aPropertyDataPtrDefault, 0); }




TString TProperty_Resource::GetString(void* pCurrent, short nArrayIndex) const { return GetValue(pCurrent, nArrayIndex); }


TString TProperty_Resource::GetConstraintsString() const
{
	return TString("Path: %s %s", *pszPath ? pszPath : "{}", *TProperty::GetConstraintsString());
}

bool TProperty_Resource::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void*, short nArrayIndex)
{
	return GetValue(aPropertyDataPtr, nArrayIndex) == rtti_cast<TProperty_Resource>(pProperty2)->GetValue(aPropertyDataPtr2, nArrayIndex);
}





TString TProperty_ResourceString::GetValue(void* aPropertyDataPtr, short nArrayIndex) const
{
	if (aPropertyDataPtr)
	{
		if (maxItem)
		{
			TArray<TString>& aList = *GetList(aPropertyDataPtr);

			if (nArrayIndex >= 0 && nArrayIndex < aList.Length())
				return aList[nArrayIndex];
		}
		else
			return *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}

	return TString();
}

void TProperty_ResourceString::SetValue(void* aPropertyDataPtr, TString newValue, short nArrayIndex)
{
	if (maxItem)
	{
		(*GetList(aPropertyDataPtr))[nArrayIndex] = newValue;
	}
	else
	{
		*static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr)) = newValue;
	}
}

void TProperty_ResourceString::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void*, short nIndex)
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
		aArchive << *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));
	}

	if (aArchive.IsReading() && aArchive.version < 0x30007)
	{
		if (maxItem)
		{
			if (nIndex == -1)
			{
				TArray<TString>& aFileList = *GetList(aPropertyDataPtr);

				for (int ii = 0, nTotal = aFileList.Length(); ii < nTotal; ++ii)
				{
					TString& strFile = aFileList[ii];

					strFile = TString(pszInitialFolder) + "\\" + strFile;
				}
			}
			else if (nIndex < GetListLength(aPropertyDataPtr))
			{
				TString& strFile = (*GetList(aPropertyDataPtr))[nIndex];

				strFile = TString(pszInitialFolder) + "\\" + strFile;
			}
		}
		else
		{
			TString& strFile = *static_cast<TString*>(GetPropertyDataPtr(aPropertyDataPtr));

			strFile = TString(pszInitialFolder) + "\\" + strFile;
		}
	}
}
