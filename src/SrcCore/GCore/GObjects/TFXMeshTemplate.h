#ifndef TFXMESHTEMPLATE_H
#define TFXMESHTEMPLATE_H

#include "TFXTemplate.h"
#include "IGroupEntity.h"
#include "InstanceManager.h"
#include "stdMemory.h"
#include "TModAttribute.h"
class TFXMeshInstance;


















class TFXMeshTemplate : public TFXTemplate
{
public:
	PROPERTY_RTTI(TFXMeshTemplate, TFXTemplate)
	virtual bool PreCache();
	virtual void Prop_Serialize(TScriptDef* pScript);
	virtual void Serialize(TArchive& aArchive);
	virtual TString toString() const;
	virtual ~TFXMeshTemplate();
	TString m_strMeshName;
	TString m_strMeshFilename;
	TString m_strBoneAnimFilename;
	unsigned char unk14[4]; // m_aMeshToUse (EMesh)
	unsigned char m_meshLoaded;
	unsigned char unk1C[0x30]; // m_aTrivialMesh needs the full TTrivialMesh in StdTrivialMesh.h
	float m_fLifetime;
	TModColorAttribute m_aColor;
	TModAttribute m_anOpacity;
	TModAttribute m_aDistortion;
	TModVectorAttribute m_aScale;
	TModVectorAttribute m_aOffset;
	TModVectorAttribute m_aRotation;
	TModTexUVAttribute m_aTextureCoords;
	unsigned int m_flgOptions;
	bool m_bRequiresMaterialOveride;
	static void ResourceFree(void* pData);
	static void* ResourceSerialize(TArchive& aArchive, int, const TFileName&);
	TFXMeshTemplate();











	virtual TFXType GetType() const { return FXMESH; }
	virtual const char* GetName() const { return *m_strMeshName; }
	virtual void SetName(const char* pszName) { m_strMeshName.Set("%s", pszName); }
	virtual bool IsNamed(const char* pszNameToCheck) const { return StrICmp(*m_strMeshName, pszNameToCheck) == 0; }
};































class IFXMeshTemplate : public IGroupEntity
{
public:
	PROPERTY_RTTI(IFXMeshTemplate, IGroupEntity) virtual bool IsEditorType() const { return true; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IFXMeshTemplate();
	TFXMeshTemplate m_Template;
	TFXMeshInstance* m_pInstance;
	IFXMeshTemplate();
};

#endif
