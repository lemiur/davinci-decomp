#ifndef TPROPERTYSYSTEM_H
#define TPROPERTYSYSTEM_H
#include "TPropertyTemplates.h"

class TPropertyInstanceInfo
{
public:
	TProperty* pParent;
	void* aPropertyDataPtr;
	TPropertyInstanceInfo(TProperty* parent, void* data) : pParent(parent), aPropertyDataPtr(data) {}
	TPropertyInstanceInfo(const TPropertyInstanceInfo& other)
		: pParent(other.pParent), aPropertyDataPtr(other.aPropertyDataPtr) {}
};

class TControllerItemData
{
public:
	const char* pszDesc;
	TControllerHandler aControllerHandler;
};

class TPropertySystem
{
public:
	virtual TArray<TPropertyInstanceInfo>& GetPropertyStack() = 0;
	virtual TArray<TProperty*>& GetPropertyArray() = 0;

	TProperty* FindProperty(const char* pszDescription, bool bScanChildren);
	TProperty* Prop_AddClr(const char* pFieldName, TRGB& field, unsigned short flags);
	TProperty* Prop_AddStr(const char* pFieldName, TString& field, unsigned short flags);
	TProperty* Prop_AddDrpStr(const char* pFieldName, TString& field, unsigned short flags, TArray<const char*>& aDropList);

	short GetOffset(void* pField)
	{
		return (char*)pField - (char*)GetPropertyStack().Back().aPropertyDataPtr;
	}

	void AddProperty(TProperty* const& pProperty, const TControllerItemData* pControllerItem = 0)
	{
		if (GetPropertyStack().Length() > 1)
		{
			TProperty* pParent = GetPropertyStack().Back().pParent;
			switch (pParent->GetType())
			{
			case 10:
				static_cast<TProperty_Controller*>(pParent)->AddChildGroup(pControllerItem->pszDesc, static_cast<TProperty_Group*>(pProperty), pControllerItem->aControllerHandler); // QUIRK: controller parents require a descriptor even though ordinary fields pass null.
				break;
			case 7:
				static_cast<TProperty_GroupInterface*>(pParent)->dChild.Add(pProperty);
				break;
			case 9:
				static_cast<TProperty_Flags*>(pParent)->AddBit(static_cast<TProperty_FlagBit*>(pProperty));
				break;
			}
		}
		else
			GetPropertyArray().Add(pProperty);
	}
};
#endif
