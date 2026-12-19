#ifndef TPARTICLESYNTHSIM_H
#define TPARTICLESYNTHSIM_H

#include "TProperty.h"
#include "StdMathVector.h"
#include "StdDynArray.h"

class TParticleSynthBasic;
class TArchive;
class TIDLinkHash;
class IInstance;

// The name of each kind of particle simulator, indexed by its class ID.
class TSimType
{
public:
	char* m_pszName;
};
extern TSimType g_SimTypeNames[3];











// TParticleSynthSim -- A simulator that moves a particle system's particles each tick.
class TParticleSynthSim : public TRTTI
{
public:


	PROPERTY_RTTI(TParticleSynthSim, TRTTI)
	TParticleSynthSim();
	virtual ~TParticleSynthSim();
	virtual void SetPosition(const TVector& vPos);
	virtual void Tick(float fElapsed);
	virtual bool Simulate(TParticleSynthBasic* pSynth) = 0;
	virtual int GetClassID() = 0;
	void SetNext(TParticleSynthSim* pNext);
	TParticleSynthSim* Next();
	static int CountSims(TParticleSynthSim* pSim);
	static void DeleteAllSims(TParticleSynthSim*& pSim);
	static void SerializeSim(TArchive& aArchive, TParticleSynthSim*& pSim);






	virtual char* GetClassName() { return g_SimTypeNames[GetClassID()].m_pszName; }
	virtual void Serialize(TArchive& aArchive) = 0;


















	virtual void UpdateIDLinks(TIDLinkHash&) {}
	virtual bool IsInstanceRef(IInstance*) { return false; }
	virtual void UpdateInstanceRef(IInstance*, IInstance*) {}
	virtual void AccumulateInstanceRef(TArray<IInstance*>&) {}

	TParticleSynthSim* m_pNext;
	float m_fAge;
	float m_fElapsedTime;
	TVector m_vPosition;
};

#endif
