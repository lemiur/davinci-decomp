#ifndef TPROPERTYHANDLER_H
#define TPROPERTYHANDLER_H
#include "TProperty.h"
















class TDataInterface : public TRTTI
{
public:
	PROPERTY_RTTI(TDataInterface, TRTTI)
	enum { PropertyData = 1 };
	virtual unsigned char* GetData(int nDataType, unsigned int& nSize) = 0;
	virtual bool SetData(int nDataType, unsigned char* pData, unsigned int nSize, bool bArchiveDefaults) = 0;
};





class TPropertyHandler : public TDataInterface
{
public:
	PROPERTY_RTTI(TPropertyHandler, TDataInterface)
	virtual unsigned char* GetData(int nDataType, unsigned int& nSize);
	virtual bool SetData(int nDataType, unsigned char* pData, unsigned int nSize, bool bArchiveDefaults);
	virtual void Serialize(TArchive& aArchive);
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_ConstructDefaults() = 0;
	virtual void Prop_Serialize() = 0;
	virtual void* Prop_GetPropertyDataPtr() = 0;
	virtual void* Prop_GetPropertyDataPtrDefault() = 0;
	virtual TArray<TProperty*>& Prop_GetPropertyArray() = 0;
	virtual TProperty* Prop_FindProperty(const char* pszDesc) = 0;
};
#endif
