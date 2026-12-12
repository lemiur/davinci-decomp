#ifndef TMENUTYPES_H
#define TMENUTYPES_H

#include "TPropertyHandler.h"
#include "TPropertySystem.h"
#include "StdColor.h"







































class TMenuProps : public TPropertyHandler, public TPropertySystem
{
public:
	PROPERTY_RTTI(TMenuProps, TPropertyHandler)


	virtual void Prop_ConstructDefaults() {}
	virtual void* Prop_GetPropertyDataPtr();
	virtual TArray<TProperty*>& Prop_GetPropertyArray();
	virtual TProperty* Prop_FindProperty(const char* pszDesc);
};











class TFontResourceTrack;

class TGUIFont : public TPropertyDef<TGUIFont, TMenuProps>
{
public:
	TGUIFont();
	TGUIFont(int ID, const char* name, const char* pFile, float scale);
	static TFontResourceTrack* s_pFontList;
	void InitHandle();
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
