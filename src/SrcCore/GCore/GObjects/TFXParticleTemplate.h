#ifndef TFXPARTICLETEMPLATE_H
#define TFXPARTICLETEMPLATE_H
#include "TFXTemplate.h"
#include "StdMathMatrix.h"
#include "StdColor.h"
#include "stdMemory.h"
class TParticleSynthBasic; class TIDLinkHash; class IInstance;
#include "StdNormal.h"
#include "TModAttribute.h"
#include "TParticleSynthEmitterObject.h"



struct TParticleSynthBasic_Base
{
	TVectorP wsPt __attribute__((aligned(64)));
	float wsSize;
	TColor wsColor;
	unsigned short wsRotation, indexNext;
	float wsAspect;
	unsigned char wsFrame, flags;
	unsigned short wsColorStart;
	TVectorP wsVel;
	TRFNormal normal;
	float wsAge, wsLifetime, wsLifetimeRcp;
	unsigned int m_pad; // DWARF: unsigned int m_pad at +0x3c
	virtual TParticleSynthBasic* Next() = 0;
	virtual TParticleSynthBasic* GetPoolPointer() const = 0;
};
class TParticleSynthBasic : public TParticleSynthBasic_Base
{
public:
	virtual TParticleSynthBasic* Next()
	{

		return indexNext > s_nFixedParticleCount - 1 ? 0 : &s_pFixedParticlePool[indexNext];

	}
	TParticleSynthBasic();
	static int s_nFixedParticleCount;
	static TParticleSynthBasic* s_pFixedParticlePool;

	virtual TParticleSynthBasic* GetPoolPointer() const { return s_pFixedParticlePool; }
};



class TParticleSynthSim;

class TParticleSynthCommonParams
{
public:
	TParticleSynthCommonParams() : m_OrientMode(0), m_SystemLifespan(5.0f), m_PrecalcTicks(0) {}
	unsigned int m_OrientMode;
	float m_SystemLifespan;
	int m_PrecalcTicks;
	void Serialize(TArchive& aArchive);
};

class TFXParticleTemplateProfile
{
public:
	short m_framesInactive;
	short m_nTickCall;
	short m_nRenderCall;
	short m_nTickParticle;
	short m_nRenderParticle;
	short m_nEmitParticle;
	float m_nMillisecondTick;
	float m_nMillisecondRender;
	float m_nMillisecondEmit;
	float m_avgTickCall;
	float m_avgRenderCall;
	float m_avgTickParticle;
	float m_avgRenderParticle;
	float m_avgEmitParticle;
	float m_avgMillisecondTick;
	float m_avgMillisecondRender;
	float m_avgMillisecondEmit;
	static void TrackAll(bool);
};

// TColorProperty has no recorded header. The particle parameters store its values.
class TColorProperty : public TColor
{
public:
	TColorProperty();
	~TColorProperty();
	void Serialize(TArchive& aArchive);
	void UpdateIDLinks(TIDLinkHash&);
	bool IsInstanceRef(IInstance*);
	void UpdateInstanceRef(IInstance*, IInstance*);
	void AccumulateInstanceRef(TArray<IInstance*>&);
};

class TParticleSynthCreationParams
{
public:
	TParticleSynthCreationParams();
	void Prop_Serialize(TScriptDef* pDef);
	void Serialize(TArchive& aArchive);

	TModAttribute m_ParticleLifespan;
	TModAttribute m_Velocity;
	TModAttribute m_SpinIncPos;
	TModAttribute m_ColorStart;
	TModVectorAttribute m_Direction;
	int m_ColorTableCount;
	TColorProperty m_ColorTable[8];
};

class TParticleSynthParticleParams
{
public:
	TParticleSynthParticleParams();
	void Prop_Serialize(TScriptDef* pDef);
	void Serialize(TArchive& aArchive);

	TModAttribute m_Alpha;
	TModAttribute m_Size;
	TModAttribute m_AspectRatio;
	TModAttribute m_SpinRate;
	TModAttribute m_Velocity;
	TModAttribute m_Weight;
	TModAttribute m_TextureFrame;
	TVector m_SpinOffset;
	unsigned int m_Flags;
	TColorProperty m_EndColor;
	bool m_bUseEndColor;
	unsigned int m_BlendMode;
};



































class TFXParticleTemplate : public TFXTemplate
{
public:
	PROPERTY_RTTI(TFXParticleTemplate, TFXTemplate)
	TFXParticleTemplate();
	~TFXParticleTemplate();
	virtual bool PreCache();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);
	static void ResourceFree(void* pData);
	static void* ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName&);

	TString m_Description;
	TParticleSynthCommonParams m_CommonParams;
	TParticleSynthEmitterObject m_Emitter;
	TParticleSynthCreationParams m_CreationParams;
	TParticleSynthParticleParams m_ParticleParams;
	TParticleSynthSim* m_Simulation;
	TString m_TextureName;
	void* m_hndTexture;
	bool m_bEnableLightBlooming;
	bool AddSimulation(TParticleSynthSim* pNewSim);




























	virtual TFXType GetType() const { return FXPARTICLE; }
	virtual const char* GetName() const { return *m_Description; }
	virtual void SetName(const char* pszName) { m_Description.Set("%s", pszName); }
	virtual bool IsNamed(const char* pszNameToCheck) const { return StrICmp(*m_Description, pszNameToCheck) == 0; }
};

#endif
