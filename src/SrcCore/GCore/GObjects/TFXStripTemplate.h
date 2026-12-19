#ifndef TFXSTRIPTEMPLATE_H
#define TFXSTRIPTEMPLATE_H

#include "TFXTemplate.h"
#include "StripFXSupport.h"
#include "TColorModel.h"
#include "stdMemory.h"
#include "TModAttribute.h"
class TFXStripInstance;















class TFXStripTemplate : public TFXTemplate
{
public:
	PROPERTY_RTTI(TFXStripTemplate, TFXTemplate)

	TFXStripTemplate();
	~TFXStripTemplate();
	virtual bool PreCache();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);
	virtual const char* GetStripID() const { return 0; }
	virtual TFXStripInstance* CreateInstance() const = 0;


	virtual TFXType GetType() const { return FXSTRIP; }
	virtual const char* GetName() const { return "StripFX"; }
	virtual void SetName(const char*) {}
	virtual bool IsNamed(const char* name) const { return !StrICmp(name, GetName()); }
	virtual TString toString() const { return TString((const char*)0); }

	virtual int GetBindingCount() const { return 0; }
	virtual const char* GetBindingName(int) const { return 0; }



	virtual bool SetDefaultBinding(int, const TVector&) { return false; }
	virtual bool GetDefaultBinding(int, TVector&) const { return false; }
	virtual void ClearTextures();

	static bool SerializeStrip(TFXStripTemplate*& pStripTemplate, TArchive& aArchive);
	static void ResourceFree(void* pData);
	static void* ResourceSerialize(TArchive& aArchive, int, const TFileName&);

	TColorModel m_stripColor;
	// TModTexUVAttribute has no class in TModAttribute.h yet.
	unsigned char unk24[0x28]; // m_uvScrollSpeed
	TModAttribute m_stripAlpha;
	TModAttribute m_fadeInTime;
	TModAttribute m_fadeOutTime;
	TModAttribute m_fadeInRatio;
	TModAttribute m_fadeOutRatio;
	TModAttribute m_texLength;
	TModAttribute m_texFrameTime;
	TModAttribute m_endPointAlpha;
	TModAttribute m_baseAlpha;
	TModAttribute m_tipAlpha;
	TStripFXWaveDeformer m_deformer;
	float m_lifetime;
	float m_segLifetime;
	int m_textureFrames;
	bool m_persistent;
	bool m_addMode;
	bool m_UseHeatHaze;
	bool m_lifetimeFade;
	TString m_texturePath;
	TArray<void*> m_textures;
};

#endif
