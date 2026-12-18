#include "Properties.h"
#include "InstanceManager.h"






























































TArchive& operator<<(TArchive& aArchive, TTypeInfoPrim& aTypeInfo)
{
	TString strClass;

	if (aArchive.IsReading())
	{
		aArchive << strClass;

		if (TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(strClass.GetBufPtr()))
		{
			aTypeInfo = pScriptDef->GetTypeInfo();
		}
		else
		{
			aTypeInfo = TTypeInfoPrim();
		}
	}
	else
	{
		TScriptDef* pScriptDef = TInstanceManager::FindScriptDef(aTypeInfo);

		strClass = pScriptDef ? pScriptDef->m_szScript : "";
		aArchive << strClass;
	}

	return aArchive;
}





void MTInstanceProperty::Instance(TProperty* pProperty)
{
	((TInstancePropertyData*)pProperty->GetItemDataPtr())->Register(pProperty);
}



























bool MTInstanceProperty::UnInstance(TProperty* pProperty)
{
	bool bReturn = true;

	if (pProperty)

		bReturn = ((TInstancePropertyData*)pProperty->GetItemDataPtr())->Unregister();


	return bReturn;
}

void MTInstanceProperty::UnInstance(TArray<TProperty*>& aPropertyArray)
{
	for (int ii = 0, iTotal = aPropertyArray.Length(); ii < iTotal; ii++)
	{
		UnInstance(aPropertyArray[ii]);
	}

	aPropertyArray.Clear();
}

bool MTInstanceProperty::Equal(const TProperty* pProperty1, const TProperty* pProperty2, bool bCompareDesc)
{
	TInstancePropertyData* pInstancePropertyData1 = (TInstancePropertyData*)pProperty1->GetItemDataPtr();
	TInstancePropertyData* pInstancePropertyData2 = (TInstancePropertyData*)pProperty2->GetItemDataPtr();

	return pInstancePropertyData1->pScriptDefOwner == pInstancePropertyData2->pScriptDefOwner && pProperty1->Equals(pProperty2, bCompareDesc);

}


TProperty* TInstancePropertyData::sm_pPropertyFirst;



TInstancePropertyData::TInstancePropertyData()
{
	instanceCount = 0;
	pScriptDefOwner = 0;
	pHashNext = 0;

	m_pPropertyPrev = 0;
	m_pPropertyNext = 0;
}


void TInstancePropertyData::InitPropertyData(const TInstancePropertyData* pInstancePropertyData)
{
	pScriptDefOwner = pInstancePropertyData->pScriptDefOwner;
}

TProperty* TInstancePropertyData::GetFirstProperty()
{
	return sm_pPropertyFirst;
}



















bool TInstancePropertyData::Unregister()
{
	bool bReturn = true;

	instanceCount--;



	if (instanceCount == 0)
	{
		TProperty* pProperty = GetThisProperty();
		TProperty* pPropertyNext = m_pPropertyNext;
		TProperty* pPropertyPrev = m_pPropertyPrev;

		if (sm_pPropertyFirst == pProperty)

			sm_pPropertyFirst = pPropertyNext;


		if (pPropertyNext)

			((TInstancePropertyData*)pPropertyNext->GetItemDataPtr())->m_pPropertyPrev = pPropertyPrev;


		if (pPropertyPrev)

			((TInstancePropertyData*)pPropertyPrev->GetItemDataPtr())->m_pPropertyNext = pPropertyNext;


		if (!(pProperty->flags & PROPERTY_STATIC))

			delete pProperty;


		bReturn = false;
	}

	return bReturn;
}

