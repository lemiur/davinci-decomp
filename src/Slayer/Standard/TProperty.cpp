#include "TProperty.h"
#include "StdFile.h"
#include "stdMemory.h"






























































































































































































































































































































































































































TProperty::TProperty()
{
	offset = 0;
	maxItem = 0;
	pszDesc = "";
	flags = 0;
	nSlayEdPropType = 0;




}

TProperty::~TProperty()
{
}

TProperty* TProperty::FindProperty(TArray<TProperty*>& aPropertyArray, int nOffset, bool bScanChildren)
{
	TProperty* pReturn = 0;

	for (int ii = 0; !pReturn && ii < aPropertyArray.Length(); ++ii)
	{
		if (TProperty* pProperty = aPropertyArray[ii])
		{
			if (pProperty->offset == nOffset)
			{
				pReturn = pProperty;
			}
			else if (bScanChildren)
			{
				if (TArray<TProperty*>* pChildPropertyArray = pProperty->GetChildren())
				{
					pReturn = FindProperty(*pChildPropertyArray, nOffset, false);
				}
			}
		}
	}

	return pReturn;
}

TProperty* TProperty::FindProperty(TArray<TProperty*>& aPropertyArray, const char* pszDescription, bool bScanChildren)
{
	TProperty* pReturn = 0;

	for (int ii = 0; !pReturn && ii < aPropertyArray.Length(); ++ii)
	{
		if (TProperty* pProperty = aPropertyArray[ii])
		{
			if (!StrCmp(pProperty->pszDesc, pszDescription))
			{
				pReturn = pProperty;
			}
			else if (bScanChildren)
			{
				if (TArray<TProperty*>* pChildPropertyArray = pProperty->GetChildren())
				{
					pReturn = FindProperty(*pChildPropertyArray, pszDescription, false);
				}
			}
		}
	}

	return pReturn;
}

void TProperty::Init(short _offset, const char* _pszDesc, unsigned short _flags)
{
	if (_pszDesc)
	{
		pszDesc = _pszDesc;
	}

	offset = _offset;
	flags = _flags;
}

void TProperty::InitProperty(const TProperty* pProperty)
{
	Init(pProperty->offset, pProperty->pszDesc, pProperty->flags & ~PROPERTY_STATIC);

	maxItem = pProperty->maxItem;
	nSlayEdPropType = pProperty->nSlayEdPropType;




}

TProperty* TProperty::DuplicateProperty() const
{
	TProperty* pProperty = NewProperty();
	pProperty->InitProperty(this);
	return pProperty;
}









const char* TProperty::GetHelpText() { return 0; }










bool TProperty::Equals(const TProperty* pProperty, bool bCompareDesc) const
{
	bool bReturn = false;

	if (GetType() == pProperty->GetType() && offset == pProperty->offset &&
		(flags & ~PROPERTY_STATIC) == (pProperty->flags & ~PROPERTY_STATIC) &&
		maxItem == pProperty->maxItem)
	{

		bReturn = bCompareDesc ? !StrCmp(pszDesc, pProperty->pszDesc) : true;
	}

	return bReturn;
}

bool TProperty::SetToDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex)
{
	bool bReturn = false;

	if (aPropertyDataPtrDefault && !IsPropertyReadOnly() && (!maxItem || nIndex != -1))
	{
		TFileMemory aFile;

		if (aFile.Open(FILE_CREATE))
		{
			TArchiveWriteFile aArchiveWrite(aFile, false);

			aArchiveWrite.m_bArchiveDefaults = true;
			SerializeProperty(aArchiveWrite, aPropertyDataPtrDefault, aPropertyDataPtrDefault, 0);

			TArchiveReadFile aArchiveRead(aFile, true);

			aArchiveRead.m_bArchiveDefaults = true;
			SerializeProperty(aArchiveRead, aPropertyDataPtr, aPropertyDataPtrDefault, nIndex);
			bReturn = true;

			aFile.Close();
		}
	}

	return bReturn;
}




TArray<TProperty*>* TProperty::GetChildren() { return 0; }





int TProperty::GetListLength(void*) const { return 1; }




void TProperty::SetListLength(void*, int) {}

bool TProperty::IsEqual(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nIndex)
{
	bool bReturn = false;

	if (aPropertyDataPtr == aPropertyDataPtr2)
	{

		bReturn = true;
	}
	else if (aPropertyDataPtr && aPropertyDataPtrDefault)
	{
		if (maxItem && nIndex == -1)
		{
			if (GetListLength(aPropertyDataPtr) == pProperty2->GetListLength(aPropertyDataPtr2))
			{
				bReturn = true;

				for (int ii = 0, iTotal = GetListLength(aPropertyDataPtr); ii < iTotal; ++ii)
				{
					if (!IsEqual(aPropertyDataPtr, pProperty2, aPropertyDataPtr2, aPropertyDataPtrDefault, ii))
					{
						bReturn = false;
						break;
					}
				}
			}
		}
		else if (IsEqualItem(aPropertyDataPtr, pProperty2, aPropertyDataPtr2, aPropertyDataPtrDefault, nIndex))
		{
			bReturn = true;
		}
	}

	return bReturn;
}

bool TProperty::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	bool bReturn = false;
	TFileMemory aFile;
	TFileMemory aFile2;

	if (aFile.Open(FILE_CREATE) && aFile2.Open(FILE_CREATE))
	{
		TArchiveWriteFile aArchive(aFile, false);
		TArchiveWriteFile aArchive2(aFile2, false);

		aArchive.m_bArchiveDefaults = true;
		aArchive2.m_bArchiveDefaults = true;

		if (aPropertyDataPtr)
		{
			SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, nArrayIndex);
		}

		if (aPropertyDataPtr2)
		{
			pProperty2->SerializeProperty(aArchive2, aPropertyDataPtr2, aPropertyDataPtrDefault, nArrayIndex);
		}

		unsigned int nSize = aFile.Pos();
		unsigned int nSize2 = aFile2.Pos();

		if (nSize == nSize2)
		{



			if (!MemCmp(aFile.GetData(), aFile2.GetData(), nSize))
			{
				bReturn = true;
			}
		}

		aFile.Close();
		aFile2.Close();
	}

	return bReturn;
}




bool TProperty::IsSameAsDefault(void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex) { return IsEqual(aPropertyDataPtr, this, aPropertyDataPtrDefault, aPropertyDataPtrDefault, nIndex); }



















TString TProperty::GetConstraintsString() const
{
	return maxItem ? TString("(max items: %d)", maxItem) : TString();
}




void TProperty::SerializeProperty(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex) { Serialize(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, nIndex); }






void TProperty_GroupInterface::SetConstraints(const TArray<TProperty*>& aPropertyArray)
{
	for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
	{
		dChild.Add(aPropertyArray[ii]->DuplicateProperty());
	}
}

void TProperty_GroupInterface::InitProperty(const TProperty* pProperty)
{
	TProperty::InitProperty(pProperty);
	const TProperty_GroupInterface* pPropertyGroup = static_cast<const TProperty_GroupInterface*>(pProperty);
	SetConstraints(pPropertyGroup->dChild);
	m_bDestroyChildren = pPropertyGroup->m_bDestroyChildren;
}

TString TProperty_GroupInterface::GetString(void*, short) const
{
	return TString("%d Properties", dChild.Length());
}

bool TProperty_GroupInterface::IsEqualItem(void* aPropertyDataPtr, TProperty* pProperty2, void* aPropertyDataPtr2, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	bool bReturn = false;
	TProperty_GroupInterface* pPropertyGroup2 = rtti_cast<TProperty_GroupInterface>(pProperty2);
	TArray<TProperty*>& aPropertyArray = dChild;
	TArray<TProperty*>& aPropertyArray2 = pPropertyGroup2->dChild;
	int nChildPropertyCount = aPropertyArray.Length();

	if (nChildPropertyCount == aPropertyArray2.Length())
	{
		void* aChildPropertyDataPtr = GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex);
		void* aChildPropertyDataPtr2 = pPropertyGroup2->GetPropertyDataPtrForItem(aPropertyDataPtr2, nArrayIndex);
		void* aChildPropertyDataPtrDefault = GetPropertyDataPtrForItem(aPropertyDataPtrDefault, 0);

		for (int ii = 0, iTotal = nChildPropertyCount; ii < iTotal; ++ii)
		{
			TProperty* pPropertyChild = aPropertyArray[ii];
			TProperty* pPropertyChild2 = aPropertyArray2[ii];

			if (pPropertyChild->GetTypeInfo() == pPropertyChild2->GetTypeInfo() && pPropertyChild->IsEqual(aChildPropertyDataPtr, pPropertyChild2, aChildPropertyDataPtr2, aChildPropertyDataPtrDefault, -1))
			{
				--nChildPropertyCount;
			}
			else
			{
				break;
			}
		}

		if (nChildPropertyCount == 0)
		{
			bReturn = true;
		}
	}

	return bReturn;
}

void TProperty_GroupInterface::Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nArrayIndex)
{
	if (maxItem && nArrayIndex == -1)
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
			if (aArchive.IsReading())
			{
				AddItem(aPropertyDataPtr, aPropertyDataPtrDefault);
			}

			SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, ii), GetPropertyDataPtrForItem(aPropertyDataPtrDefault, 0));
		}
	}
	else
	{
		SerializeItem(aArchive, GetPropertyDataPtrForItem(aPropertyDataPtr, nArrayIndex), GetPropertyDataPtrForItem(aPropertyDataPtrDefault, 0));
	}
}

void TProperty_GroupInterface::SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault)
{
	if (aArchive.version > 0x10002)
	{
		if (aPropertyDataPtr)
		{
			if (aArchive.IsReading())
			{
				int iTotal;
				int len;
				char szStrDesc[256];

				aArchive << iTotal;

				for (int ii = 0; ii < iTotal; ++ii)
				{

					aArchive << len;

					aArchive.Serialize(szStrDesc, len);
					szStrDesc[len] = 0;

					TProperty* pProperty = FindProperty(dChild, szStrDesc, false);

					aArchive.SizePush();

					if (pProperty && !(pProperty->flags & PROPERTY_READ_ONLY))
					{
						pProperty->SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, -1);
					}

					aArchive.SizePop();
				}
			}
			else
			{
				TArray<TProperty*> aPropertyArray;

				for (int ii = 0, iTotal = dChild.Length(); ii < iTotal; ++ii)
				{
					TProperty* pProperty = dChild[ii];

					if (aArchive.m_bArchiveDefaults || (pProperty->flags & PROPERTY_WRITE_DEFAULT) || !pProperty->IsSameAsDefault(aPropertyDataPtr, aPropertyDataPtrDefault, -1))
					{
						aPropertyArray.Add(pProperty);
					}
				}

				int nLength = aPropertyArray.Length();

				aArchive << nLength;

				for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ++ii)
				{
					TProperty* pProperty = aPropertyArray[ii];


					TString temp(pProperty->pszDesc);
					aArchive << temp;

					aArchive.SizePush();
					pProperty->SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, -1);
					aArchive.SizePop();
				}
			}
		}
	}
	else
	{
		for (int i = 0; i < dChild.Length(); ++i)
		{
			dChild[i]->SerializeProperty(aArchive, aPropertyDataPtr, aPropertyDataPtrDefault, -1);
		}
	}
}
