#ifndef TMENUTYPES_H
#define TMENUTYPES_H

#include "TPropertyHandler.h"
#include "TPropertySystem.h"
#include "StdColor.h"

class TMenuProps : public TPropertyHandler, public TPropertySystem
{
public:
	virtual TTypeInfoPrim GetTypeInfo() const;
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	virtual const char* GetTypeName();
	virtual void Prop_ConstructDefaults();
	virtual void* Prop_GetPropertyDataPtr();
	virtual TArray<TProperty*>& Prop_GetPropertyArray();
	virtual TProperty* Prop_FindProperty(const char* pszDesc);
};

template <class T, class Base> class TPropertyDef : public Base
{
public:
	virtual void* Prop_GetPropertyDataPtrDefault();
	virtual ~TPropertyDef();
	virtual void ClearProperties();
	virtual TArray<TPropertyInstanceInfo>& GetPropertyStack();
	virtual TArray<TProperty*>& GetPropertyArray();
};

class TGUIFont : public TPropertyDef<TGUIFont, TMenuProps>
{
public:
	virtual void Serialize(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual ~TGUIFont();

	int m_ID;
	TRGB m_Color;
	bool m_bUseCustomColor;
	TRGB m_CustomColor;
	TString m_Name;
	TString m_DataFile;
	TString m_LoadMode;
	int m_FontHandle;
	void* m_RealFontRealHandle;
	float m_Scale;
};

#endif
