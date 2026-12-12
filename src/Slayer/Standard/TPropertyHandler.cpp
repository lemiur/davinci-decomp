#include "TPropertyHandler.h"
#include "StdFile.h"
#include "stdMemory.h"














































































































































unsigned char* TPropertyHandler::GetData(int nDataType, unsigned int& nSize)
{
	unsigned char* pReturn = 0;

	if (nDataType == PropertyData)
	{
		TFileMemory aFile;

		if (aFile.Open(FILE_CREATE))
		{
			TArchiveWriteFile aArchive(aFile, false);

			aArchive.m_bArchiveDefaults = true;
			SerializeProperties(aArchive);

			nSize = aFile.GetSize();

			pReturn = new unsigned char[nSize];
			MemCpy(pReturn, aFile.GetData(), nSize);

			aFile.Close();
		}
	}

	return pReturn;
}

bool TPropertyHandler::SetData(int nDataType, unsigned char* pData, unsigned int nSize, bool bArchiveDefaults)
{
	bool bReturn = false;

	if (nDataType == PropertyData)
	{
		if (pData)
		{
			TFileMemory aFile;

			if (aFile.Open(pData, nSize))
			{
				TArchiveReadFile aArchive(aFile, false);

				aArchive.m_bArchiveDefaults = bArchiveDefaults;
				SerializeProperties(aArchive);
				bReturn = true;

				aFile.Close();
			}
		}
	}

	return bReturn;
}



void TPropertyHandler::Serialize(TArchive& aArchive) { SerializeProperties(aArchive); }




void TPropertyHandler::SerializeProperties(TArchive& aArchive)
{
	if (aArchive.IsReading())
	{
		int len;
		char szStrDesc[256];
		int nTotal;


		aArchive << nTotal;

		for (int ii = 0; ii < nTotal; ++ii)
		{

			aArchive << len;

			aArchive.Serialize(szStrDesc, len);
			szStrDesc[len] = 0;

			TProperty* pProperty = Prop_FindProperty(szStrDesc);

			aArchive.SizePush();

			if (pProperty && !(pProperty->flags & PROPERTY_READ_ONLY))
			{
				pProperty->SerializeProperty(aArchive, Prop_GetPropertyDataPtr(), Prop_GetPropertyDataPtrDefault(), -1);
			}

			aArchive.SizePop();
		}
	}
	else
	{
		TArray<TProperty*> aSerializePropertyArray;
		TArray<TProperty*>& aPropertyArray = Prop_GetPropertyArray();

		aSerializePropertyArray.Reserve(aPropertyArray.Length());

		for (int ii = 0, nTotal = aPropertyArray.Length(); ii < nTotal; ++ii)
		{
			TProperty* pProperty = aPropertyArray[ii];

			if (aArchive.m_bArchiveDefaults || (pProperty->flags & PROPERTY_WRITE_DEFAULT) || !pProperty->IsSameAsDefault(Prop_GetPropertyDataPtr(), Prop_GetPropertyDataPtrDefault(), -1))
			{
				aSerializePropertyArray.Add(pProperty);
			}
		}

		int nLength = aSerializePropertyArray.Length();

		aArchive << nLength;

		for (int ii = 0, nTotal = aSerializePropertyArray.Length(); ii < nTotal; ++ii)
		{
			TProperty* pProperty = aSerializePropertyArray[ii];
			TString strDesc(pProperty->pszDesc);

			aArchive << strDesc;

			aArchive.SizePush();
			pProperty->SerializeProperty(aArchive, Prop_GetPropertyDataPtr(), Prop_GetPropertyDataPtrDefault(), -1);
			aArchive.SizePop();
		}
	}
}
