#ifndef TINSTANCEPROPERTYTEMPLATE_H
#define TINSTANCEPROPERTYTEMPLATE_H
#include "TPropertyTemplates.h"
#include "Properties.h"
#include "GMMeshSpec.h"
// The script definitions instance each property type: TInstancePropertyTemplate adds the instance bookkeeping
// (TInstancePropertyData) and each type gives the editor its own RTTI and copy. Only GetRTTI and NewProperty
// lines are recorded for the simple types; the out-of-line members are in TInstancePropertyTemplate.cpp.
class TModAttribute;




struct TInstanceProperty_Bool : public TInstancePropertyTemplate<TProperty_Bool>
{
	PROPERTY_RTTI(TInstanceProperty_Bool, TProperty_Bool)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_Bool; }
};





struct TInstanceProperty_Integer : public TInstancePropertyTemplate<TProperty_Integer>
{
	PROPERTY_RTTI(TInstanceProperty_Integer, TProperty_Integer)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_Integer; }
};








struct TInstanceProperty_ShortInteger : public TInstancePropertyTemplate<TProperty_ShortInteger>
{
	PROPERTY_RTTI(TInstanceProperty_ShortInteger, TProperty_ShortInteger)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_ShortInteger; }
};








struct TInstanceProperty_Float : public TInstancePropertyTemplate<TProperty_Float>
{
	PROPERTY_RTTI(TInstanceProperty_Float, TProperty_Float)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_Float; }
};





struct TInstanceProperty_Color : public TInstancePropertyTemplate<TProperty_Color>
{
	PROPERTY_RTTI(TInstanceProperty_Color, TProperty_Color)

	TInstanceProperty_Color() { nSlayEdPropType = 2; }


	virtual TProperty* NewProperty() const { return new TInstanceProperty_Color; }
};





struct TInstanceProperty_ColorModel : public TInstancePropertyTemplate<TProperty_ColorModel>
{
	PROPERTY_RTTI(TInstanceProperty_ColorModel, TProperty_ColorModel)

	TInstanceProperty_ColorModel() { nSlayEdPropType = 2; }


	virtual TProperty* NewProperty() const { return new TInstanceProperty_ColorModel; }
};





struct TInstanceProperty_String : public TInstancePropertyTemplate<TProperty_String>
{
	PROPERTY_RTTI(TInstanceProperty_String, TProperty_String)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_String; }
};

















struct TInstanceProperty_IDString : public TInstancePropertyTemplate<TProperty_IDString>
{
	PROPERTY_RTTI(TInstanceProperty_IDString, TProperty_IDString)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_IDString; }
};

















struct TInstanceProperty_DropList : public TInstancePropertyTemplate<TProperty_DropList>
{
	PROPERTY_RTTI(TInstanceProperty_DropList, TProperty_DropList)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_DropList; }
};





struct TInstanceProperty_StringDropList : public TInstancePropertyTemplate<TProperty_StringDropList>
{
	PROPERTY_RTTI(TInstanceProperty_StringDropList, TProperty_StringDropList)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_StringDropList; }
};

















struct TInstanceProperty_StringDropIDList : public TInstancePropertyTemplate<TProperty_StringDropIDList>
{
	PROPERTY_RTTI(TInstanceProperty_StringDropIDList, TProperty_StringDropIDList)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_StringDropIDList; }
};





struct TInstanceProperty_DynamicDropList : public TInstancePropertyTemplate<TProperty_DynamicDropList>
{
	PROPERTY_RTTI(TInstanceProperty_DynamicDropList, TProperty_DynamicDropList)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_DynamicDropList; }
};





struct TInstanceProperty_DataDropList : public TInstancePropertyTemplate<TProperty_DataDropList>
{
	PROPERTY_RTTI(TInstanceProperty_DataDropList, TProperty_DataDropList)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_DataDropList; }
};





struct TInstanceProperty_Group : public TInstancePropertyTemplate<TProperty_Group>
{
	PROPERTY_RTTI(TInstanceProperty_Group, TProperty_Group)

	TInstanceProperty_Group(const char* _file, int _line) : pCreatedFile(_file), nCreatedLine(_line) { nSlayEdPropType = 2; }







	virtual TProperty* NewProperty() const { return new TInstanceProperty_Group(pCreatedFile, nCreatedLine); }
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr);
	virtual bool IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr);
	virtual void UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray);
	const char* pCreatedFile;
	int nCreatedLine;
};




struct TInstanceProperty_FlagBit : public TInstancePropertyTemplate<TProperty_FlagBit>
{
	PROPERTY_RTTI(TInstanceProperty_FlagBit, TProperty_FlagBit)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_FlagBit; }
};





struct TInstanceProperty_Flags : public TInstancePropertyTemplate<TProperty_Flags>
{
	PROPERTY_RTTI(TInstanceProperty_Flags, TProperty_Flags)

	TInstanceProperty_Flags(const char* _file, int _line) : pCreatedFile(_file), nCreatedLine(_line) {}






	virtual TProperty* NewProperty() const { return new TInstanceProperty_Flags(pCreatedFile, nCreatedLine); }
	const char* pCreatedFile;
	int nCreatedLine;
};



struct TInstanceProperty_Controller : public TInstancePropertyTemplate<TProperty_Controller>
{
	PROPERTY_RTTI(TInstanceProperty_Controller, TProperty_Controller)

	TInstanceProperty_Controller(const char* _file, int _line) : pCreatedFile(_file), nCreatedLine(_line) {}






	virtual TProperty* NewProperty() const { return new TInstanceProperty_Controller(pCreatedFile, nCreatedLine); }
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr);
	virtual bool IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr);
	virtual void UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray);
	const char* pCreatedFile;
	int nCreatedLine;
};




struct TInstanceProperty_Transform : public TInstancePropertyTemplate<TProperty_Transform>
{
	PROPERTY_RTTI(TInstanceProperty_Transform, TProperty_Transform)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_Transform; }
};





struct TInstanceProperty_TransformInstance : public TInstanceProperty_Transform
{
	PROPERTY_RTTI(TInstanceProperty_TransformInstance, TInstanceProperty_Transform)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_TransformInstance; }

	virtual const char* GetTypeName() const { return "Transform Instance"; }
	virtual unsigned int GetType() const { return 23; }
};

























































































































































































































































































































struct TInstanceProperty_ResourceString : public TInstancePropertyTemplate<TProperty_ResourceString>
{
	PROPERTY_RTTI(TInstanceProperty_ResourceString, TProperty_ResourceString)


	virtual TProperty* NewProperty() const { return new TInstanceProperty_ResourceString; }
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);

	virtual int GetResourceManagerType() { return -1; }
	virtual void RemapResource(TString& strPath);
};





struct TInstanceProperty_Instance : public TInstancePropertyTemplate<TProperty>
{
	PROPERTY_RTTI(TInstanceProperty_Instance, TProperty)

	TArray<TTypeInfoPrim> aRuntimeIDList;
	bool bKeepID;

	TInstanceProperty_Instance() { nSlayEdPropType = 2; }
	virtual void SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList, bool _bKeepID);
	virtual void InitProperty(const TProperty* pProperty);
	virtual ~TInstanceProperty_Instance() {}
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual TProperty* NewProperty() const { return new TInstanceProperty_Instance; }

	virtual int GetSize() const { return maxItem ? sizeof(TArray<IInstance*>) : sizeof(IInstance*); }
	virtual const char* GetTypeName() const { return "Instance"; }
	virtual unsigned int GetType() const { return 25; }
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);
	virtual void SerializeItem(TArchive& aArchive, void* aPropertyDataPtr, short nArrayIndex);






	virtual TArray<IInstance*>* GetList(void* aPropertyDataPtr) const { return (TArray<IInstance*>*)GetPropertyDataPtr(aPropertyDataPtr); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual IInstance* GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual IInstance* GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, IInstance* pNewValue, short nArrayIndex);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, void* aPropertyDataPtr);
	virtual bool IsInstanceRef(IInstance* pInstance, void* aPropertyDataPtr);
	virtual void UpdateInstanceRef(void* aPropertyDataPtr, IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(void* aPropertyDataPtr, TArray<IInstance*>& aInstanceArray);
};





















































struct TInstanceProperty_Class : public TInstancePropertyTemplate<TProperty>
{
	PROPERTY_RTTI(TInstanceProperty_Class, TProperty)

	TArray<TTypeInfoPrim> aRuntimeIDList;

	TInstanceProperty_Class() { nSlayEdPropType = 2; }
	virtual void SetConstraints(const TArray<TTypeInfoPrim>& _aRuntimeIDList);
	virtual void InitProperty(const TProperty* pProperty);
	virtual ~TInstanceProperty_Class() {}
	virtual bool Equals(const TProperty* pProperty, bool bCompareDesc) const;
	virtual TString GetString(void* pCurrent, short nArrayIndex) const;
	virtual TString GetConstraintsString() const;
	virtual TProperty* NewProperty() const { return new TInstanceProperty_Class; }

	virtual int GetSize() const { return maxItem ? sizeof(TArray<TTypeInfoPrim>) : sizeof(TTypeInfoPrim); }
	virtual const char* GetTypeName() const { return "Class"; }
	virtual unsigned int GetType() const { return 27; }
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);






	virtual TArray<TTypeInfoPrim>* GetList(void* aPropertyDataPtr) const { return (TArray<TTypeInfoPrim>*)GetPropertyDataPtr(aPropertyDataPtr); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }
	virtual TTypeInfoPrim GetDefaultValue(void* aPropertyDataPtrDefault) const;
	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault) { GetList(aPropertyDataPtr)->Add(GetValue(aPropertyDataPtrDefault, 0)); }
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
	virtual TTypeInfoPrim GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TTypeInfoPrim newValue, short nArrayIndex);
};







struct TInstanceProperty_Mesh : public TInstancePropertyTemplate<TProperty_Resource>
{
	PROPERTY_RTTI(TInstanceProperty_Mesh, TProperty_Resource)

	TInstanceProperty_Mesh() { pszExt = ".msh"; nSlayEdPropType = 2; }

	virtual ~TInstanceProperty_Mesh() {}

	virtual TProperty* NewProperty() const { return new TInstanceProperty_Mesh; }

	virtual int GetSize() const { return maxItem ? sizeof(TArray<TGMMeshSpec>) : sizeof(TGMMeshSpec); }
	virtual const char* GetTypeName() const { return "Mesh"; }
	virtual unsigned int GetType() const { return 30; }
	virtual void Serialize(TArchive& aArchive, void* aPropertyDataPtr, void* aPropertyDataPtrDefault, short nIndex);
	virtual TString GetValue(void* aPropertyDataPtr, short nArrayIndex) const;
	virtual void SetValue(void* aPropertyDataPtr, TString newValue, short nArrayIndex);
	virtual TArray<TGMMeshSpec>* GetList(void* aPropertyDataPtr) const { return (TArray<TGMMeshSpec>*)GetPropertyDataPtr(aPropertyDataPtr); }
	virtual int GetListLength(void* aPropertyDataPtr) const { return GetList(aPropertyDataPtr)->Length(); }

	virtual void AddItem(void* aPropertyDataPtr, void* aPropertyDataPtrDefault)
	{
		(*GetList(aPropertyDataPtr))[GetList(aPropertyDataPtr)->Add(TGMMeshSpec())].m_file.SetFile(GetValue(aPropertyDataPtrDefault, 0));
	}
	virtual void RemoveItem(void* aPropertyDataPtr, short nArrayIndex) { GetList(aPropertyDataPtr)->Remove(nArrayIndex); }
};








struct TInstanceProperty_MapMesh : public TInstanceProperty_Mesh
{
	PROPERTY_RTTI(TInstanceProperty_MapMesh, TInstanceProperty_Mesh)
	virtual TProperty* NewProperty() const { return new TInstanceProperty_MapMesh; }
};





























struct TInstanceProperty_Sound : public TInstanceProperty_ResourceString
{
	PROPERTY_RTTI(TInstanceProperty_Sound, TInstanceProperty_ResourceString)

	TInstanceProperty_Sound() { pszExt = ".wav"; nSlayEdPropType = 1; }

	virtual ~TInstanceProperty_Sound() {}

	virtual TProperty* NewProperty() const { return new TInstanceProperty_Sound; }

	virtual const char* GetTypeName() const { return "Sound"; }
	virtual unsigned int GetType() const { return 31; }
	virtual int GetResourceManagerType();
};






struct TInstanceProperty_Music : public TInstanceProperty_ResourceString
{
	PROPERTY_RTTI(TInstanceProperty_Music, TInstanceProperty_ResourceString)

	TInstanceProperty_Music() { pszExt = ".mp3"; nSlayEdPropType = 1; }

	virtual ~TInstanceProperty_Music() {}

	virtual TProperty* NewProperty() const { return new TInstanceProperty_Music; }

	virtual const char* GetTypeName() const { return "Music"; }
	virtual unsigned int GetType() const { return 33; }
	virtual int GetResourceManagerType();
};






struct TInstanceProperty_Image : public TInstanceProperty_ResourceString
{
	PROPERTY_RTTI(TInstanceProperty_Image, TInstanceProperty_ResourceString)

	TInstanceProperty_Image() { pszExt = ".st"; nSlayEdPropType = 2; }

	virtual ~TInstanceProperty_Image() {}

	virtual TProperty* NewProperty() const { return new TInstanceProperty_Image; }

	virtual const char* GetTypeName() const { return "Image"; }
	virtual unsigned int GetType() const { return 32; }
};







































struct TInstanceProperty_ModulatorGroup : public TInstanceProperty_Group
{
	PROPERTY_RTTI(TInstanceProperty_ModulatorGroup, TInstanceProperty_Group)

	TInstanceProperty_ModulatorGroup(const char* _file, int _line) : TInstanceProperty_Group(_file, _line) {}



	virtual TProperty* NewProperty() const { return new TInstanceProperty_ModulatorGroup(pCreatedFile, nCreatedLine); }

	virtual const char* GetTypeName() const { return "Modulator"; }
	virtual unsigned int GetType() const { return 34; }
	virtual TModAttribute* GetModAttribute(void* aPropertyDataPtr, short nArrayIndex) const;
};

#endif
