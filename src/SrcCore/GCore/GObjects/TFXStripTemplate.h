#ifndef TFXSTRIPTEMPLATE_H
#define TFXSTRIPTEMPLATE_H

#include "TFXTemplate.h"
#include "StripFXSupport.h"
#include "TColorModel.h"
#include "stdMemory.h"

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


	virtual TFXType GetType() const { return FX_STRIP; }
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
	// TModTexUVAttribute and TModAttribute need TModAttribute.h.
	unsigned char unk24[0x28]; // m_uvScrollSpeed
	unsigned char unk4C[0x14]; // m_stripAlpha
	unsigned char unk60[0x14]; // m_fadeInTime
	unsigned char unk74[0x14]; // m_fadeOutTime
	unsigned char unk88[0x14]; // m_fadeInRatio
	unsigned char unk9C[0x14]; // m_fadeOutRatio
	unsigned char unkB0[0x14]; // m_texLength
	unsigned char unkC4[0x14]; // m_texFrameTime
	unsigned char unkD8[0x14]; // m_endPointAlpha
	unsigned char unkEC[0x14]; // m_baseAlpha
	unsigned char unk100[0x14]; // m_tipAlpha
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
