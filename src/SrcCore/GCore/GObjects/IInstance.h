#ifndef IINSTANCE_H
#define IINSTANCE_H
#include "StdHash.h"
#include "TPropertyHandler.h"
#include "StdIDString.h"

class TScriptDef;
class IInstance; class TIDLinkHash : public THash<IInstance*> {}; // saved instance IDs to the loaded instances

class TMatrix4;

#define INSTANCE_RTTI(Type, Parent) \
	PROPERTY_RTTI(Type, Parent) \
	virtual bool IsEditorType() const { return false; }














































class IInstance : public TPropertyHandler
{
public:
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;

	INSTANCE_RTTI(IInstance, TPropertyHandler)
	IInstance();
	virtual void Serialize(TArchive& aArchive);
	virtual void SerializeProperties(TArchive& aArchive);

	virtual void Prop_Serialize();
	virtual void* Prop_GetPropertyDataPtr();
	virtual void* Prop_GetPropertyDataPtrDefault();
	virtual TArray<TProperty*>& Prop_GetPropertyArray();
	virtual TProperty* Prop_FindProperty(const char* pszDesc);
	void ResetNameToDefault();
	static void SetSceneArchiveVersion(unsigned int version) { sm_nSceneArchiveVersion = version; }
	virtual void Prop_ConstructDefaults() {}





	virtual ~IInstance();


	virtual bool Init() { return true; }
	virtual void InitLevelLoaded() {}
	virtual int NewID();

















	virtual const int& GetID() const { return id; }
	virtual void SetID(int nID);
	virtual void OnNew();
	virtual void SerializeClass(TArchive&);
	virtual void SerializeHierarchy(TArchive&);









	virtual int QueryInputStreamId() { return -1; }
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes);
	virtual bool IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray, unsigned int nUpdateTypes);
	static unsigned int sm_nSceneArchiveVersion;

	virtual bool StaticMeshesCastShadows() { return false; }
	static int sm_nLastID;
	static TMatrix4* sm_pCameraTransform;
	static TMatrix4* sm_pPlayerTransform;
	static void SetCameraTransform(TMatrix4* pMatrix) { sm_pCameraTransform = pMatrix; }
	static void SetPlayerTransform(TMatrix4* pMatrix) { sm_pPlayerTransform = pMatrix; }
	int id;
	TIDString m_instanceName;
	unsigned int managerFlags;
};
TArchive& operator<<(TArchive& aArchive, IInstance*& pInstance);
#endif
