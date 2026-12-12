#ifndef ILENSFLARESLAYERMANAGER_H
#define ILENSFLARESLAYERMANAGER_H

#include "ILensFlare.h"

class TGlow;
class TLensSectorData;
class TMaterial;






















class TLensFlareSectorRange
{
public:
	TLensFlareSectorRange() : m_nStartIdx(0), m_nCount(0) {}

	int m_nStartIdx;
	int m_nCount;
};




























class ILensFlareSlayerEnabler : public IEntity
{
public:
	PROPERTY_RTTI(ILensFlareSlayerEnabler, IEntity) virtual bool IsEditorType() const { return true; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	bool m_bZone;
	TString m_textureName;
	void* m_hndTexture;
};





class ILensFlareSlayerManager : public IObject
{
public:
	PROPERTY_RTTI(ILensFlareSlayerManager, IObject) virtual bool IsEditorType() const { return false; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ILensFlareSlayerManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void RenderAsSectorManager(int iSector, bool alphaMode, bool, float fTimeElapsed);
	virtual void Enable(bool bEnable, void* texture, int zone);
	TArray<TLensFlare> m_dLensFlareInitData;
	TLensFlareSectorRange* m_pLensFlareSectors;
	int m_nLensFlareSectorCount;
	unsigned char unk1E4[12]; // m_dLensGlowInitData needs TGlow in ILensGlow.h
	int m_nLensGlowSectorCount;
	TLensSectorData* m_pSectorList;
	int m_nSectorCount;
	void Sort_LensGlowsBySector();
	void Sort_LensFlaresBySector();
	int EnumerateAndCreateSectors();
	static int Sort_LensFlareSector_LessThan(const TLensFlare* p1, const TLensFlare* p2);
	static TMaterial* GetMaterial();
	ILensFlareSlayerManager();

	static ILensFlareSlayerManager* s_pLenFlareSlayerManager;
	static TMaterial sm_aMaterial;
};

#endif
