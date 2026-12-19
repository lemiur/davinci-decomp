#include "TParticleSynthEmitter.h"
#include "InstanceManager.h"
#include "StdArchive.h"

TVector TParticleSynthEmitter::s_Point;
TVector TParticleSynthEmitter::s_DirVector;








TParticleSynthEmitter::TParticleSynthEmitter()
{
	m_nEmissionCap = 0;
	m_ptmParentMatrix = 0;
	m_fEmissionRate.SetAttribute(5.0f, 0.0f);
	m_Flags = EMIT_TOP | EMIT_BOTTOM | EMIT_ALONG_NORMAL;
	m_Types = tecBase;
	m_EmissionMultipier = 1;
}

TParticleSynthEmitter::~TParticleSynthEmitter()
{

}

void TParticleSynthEmitter::Copy(TParticleSynthEmitter* pSrcEmitter)
{
	if (pSrcEmitter)
	{
		m_nEmissionCap = pSrcEmitter->GetEmitCap();
		m_fVelocity = pSrcEmitter->GetVelocity();
		m_fEmissionRate = pSrcEmitter->GetEmissionRate();
		// QUIRK: the scratch vectors are shared by every emitter, so these copy them onto themselves.
		GetPoint() = pSrcEmitter->GetPoint();
		GetVector() = pSrcEmitter->GetVector();
		m_Flags = pSrcEmitter->m_Flags;
	}
}

void TParticleSynthEmitter::Prop_Serialize(TScriptDef* pDef)
{
	pDef->Prop_AddInt("Creation Maximum", m_nEmissionCap, 0, 0, 1000000)->nSlayEdPropType = 2;
	pDef->_fl_Prop_AddGrp("Initial Velocity", m_fVelocity, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	pDef->_fl_Prop_AddGrp("Emission Rate (per sec.)", m_fEmissionRate, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
}

void TParticleSynthEmitter::Serialize(TArchive& aArchive)
{
	aArchive << m_nEmissionCap;
	m_fVelocity.Serialize(aArchive);
	m_fEmissionRate.Serialize(aArchive);
	if (aArchive.IsReading())
	{
		unsigned int ulRead;
		aArchive << ulRead;
		m_Flags = ulRead;
	}
	else
	{
		unsigned int ulWrite = m_Flags;
		aArchive << ulWrite;
	}
}
