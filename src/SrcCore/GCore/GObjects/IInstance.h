#ifndef IINSTANCE_H
#define IINSTANCE_H

#include "TPropertyHandler.h"
#include "StdIDString.h"

class TScriptDef;
class TIDLinkHash;

class TMatrix4;






















































class IInstance : public TPropertyHandler
{
public:
	PROPERTY_RTTI(IInstance, TPropertyHandler)

	virtual void Serialize(TArchive& aArchive);
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_ConstructDefaults();
	virtual void Prop_Serialize();
	virtual void* Prop_GetPropertyDataPtr();
	virtual void* Prop_GetPropertyDataPtrDefault();
	virtual TArray<TProperty*>& Prop_GetPropertyArray();
	virtual TProperty* Prop_FindProperty(const char* pszDesc);




	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool IsEditorType() const;
	virtual ~IInstance();

	virtual bool Init();
	virtual void InitLevelLoaded();
	virtual int NewID();
	virtual const int& GetID() const;
	virtual void SetID(int nID);
	virtual void OnNew();
	virtual void SerializeClass(TArchive&);
	virtual void SerializeHierarchy(TArchive&);
	virtual int QueryInputStreamId();
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes);
	virtual bool IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray, unsigned int nUpdateTypes);
	virtual bool StaticMeshesCastShadows();
	static TMatrix4* sm_pCameraTransform;
	static TMatrix4* sm_pPlayerTransform;
	static void SetCameraTransform(TMatrix4* pMatrix) { sm_pCameraTransform = pMatrix; }
	static void SetPlayerTransform(TMatrix4* pMatrix) { sm_pPlayerTransform = pMatrix; }
	int id;
	TIDString m_instanceName;
	unsigned int managerFlags;
};

#endif
