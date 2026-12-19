#include "TParticleSynthSim.h"
#include "StdArchive.h"

TSimType g_SimTypeNames[3] = { { "Collision" }, { "Jitter" }, { "Twister" } };















TParticleSynthSim::TParticleSynthSim()
{
	m_pNext = 0;
	m_fAge = 0;
	m_vPosition.Set(0.0f, 0.0f, 0.0f);
}

TParticleSynthSim::~TParticleSynthSim()
{

}




void TParticleSynthSim::SetNext(TParticleSynthSim* pNext) { m_pNext = pNext; }




TParticleSynthSim* TParticleSynthSim::Next() { return m_pNext; }

void TParticleSynthSim::SetPosition(const TVector& vPos)
{
	m_vPosition = vPos;
}

void TParticleSynthSim::Tick(float fElapsed)
{
	m_fAge += fElapsed;
	m_fElapsedTime = fElapsed;
}



int TParticleSynthSim::CountSims(TParticleSynthSim* pSim)
{
	int nCount = 0;
	for (TParticleSynthSim* pCurrentSim = pSim; pCurrentSim;)
	{
		nCount++;
		pCurrentSim = pCurrentSim->Next();
	}

	return nCount;
}






















// UNWRITTEN: void TParticleSynthSim::DeleteAllSims(TParticleSynthSim*& pSim)



















































// UNWRITTEN: void TParticleSynthSim::SerializeSim(TArchive& aArchive, TParticleSynthSim*& pSim)







































// UNWRITTEN: TArchive& operator<<(TArchive& aArchive, TParticleSynthSim*& pSim)
