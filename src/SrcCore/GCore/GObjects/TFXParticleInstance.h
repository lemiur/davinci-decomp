#ifndef TFXPARTICLEINSTANCE_H
#define TFXPARTICLEINSTANCE_H

#include "TFXParticleTemplate.h"
#include "TFXInstance.h"

class TParticleSynthEmitter;
class TFXMeshInstance;
class TGMMesh;

enum EParticleList
{
	PARTICLE_LIST,
	NORMAL_LIST
};

// Per-instance simulation counters have no recorded defining header.
class TParticleSimulationVars
{
public:
	TParticleSimulationVars() : m_nCollisionFrequency(1), m_nCollisionCounter(0) {}

	int m_nCollisionFrequency;
	int m_nCollisionCounter;
};
























class TFXParticleInstance : public TFXInstance
{
public:
	PROPERTY_RTTI(TFXParticleInstance, TFXInstance)
	virtual ~TFXParticleInstance();
	virtual bool Init(TFXTemplate* pTemplate);
	virtual bool SetTemplate(TFXTemplate* pTemplate);
	virtual void Reset();
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const;
	virtual void FreeDependents();
	virtual int Tick(float fElapsedTime, IGroupEntity* pParent);
	virtual int Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade, const TGRenderParams& params);
	virtual void UpdateEmitter(TFXParticleTemplate* pParticleTemplate);
	TColor m_colorMod;
	TParticleSynthBasic* m_pParticleList;
	TParticleSynthBasic* m_pNormalList;
	TParticleSynthEmitter* m_pEmitter;
	TParticleSynthCommonParams m_CommonParams;
	TParticleSimulationVars m_aSimVars;
	float m_Age;
	float m_NormalizedAge;
	float m_EmissionRemainder;
	int m_TotalParticlesCreated;
	short m_nNormalLiving;
	short m_nLivingParticleCount;
	float m_fTimeSinceLastCreate;
	short m_nTickIter;
	short m_nBoneIndex;
	unsigned char m_miscFlags;
	void UpdateParticles(float aElapsedTime, EParticleList aList);
	int CreateParticles(float aElapsedTime);
	void SetMesh(TFXMeshInstance* pFXMeshInstance);
	void SetMesh(TGMMesh* pMesh);
	void FreeParticles();
	void DefaultInstance();
	TFXParticleInstance();










	virtual TFXType GetType() const { return FX_PARTICLE; }
};

#endif
