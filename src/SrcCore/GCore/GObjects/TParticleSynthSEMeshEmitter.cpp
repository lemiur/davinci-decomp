#include "TParticleSynthSEMeshEmitter.h"
#include "TFXMeshInstance.h"
#include "TFXMeshTemplate.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "eparticlesynthImplement.h"
TParticleSynthSEMeshEmitter::TParticleSynthSEMeshEmitter(TFXMeshInstance* pFXMeshInst) : m_pMeshModel(0), m_pFXMesh(0)
{
	SetMesh(pFXMeshInst);

	m_Types = tecMesh;
}

TParticleSynthSEMeshEmitter::~TParticleSynthSEMeshEmitter()
{
	if (m_pFXMesh)
	{
		IStandard->base.pIF->pParticleSynth->FreeMeshModelInst(m_pMeshModel);
		m_pFXMesh = 0;
	}
}

bool TParticleSynthSEMeshEmitter::GetVector(TVector& aPosition, TVector& aDirection)
{



	TMatrix4 tmFinal;
	tmFinal = m_pFXMesh->m_tmObject;

	if (m_ptmParentMatrix)
	{
		tmFinal *= *m_ptmParentMatrix;
	}

	bool bSuccess = IStandard->base.pIF->pParticleSynth->GetMeshVector(m_pMeshModel, tmFinal, aPosition, aDirection);

	if (m_Flags & EMIT_NORMAL_INWARD)
	{
		aDirection *= -1.0f;
	}

	return bSuccess;
}



void TParticleSynthSEMeshEmitter::UpdateEmitter() {}

void TParticleSynthSEMeshEmitter::SetMesh(TFXMeshInstance* pFXMeshInst)
{
	if (m_pMeshModel) IStandard->base.pIF->pParticleSynth->FreeMeshModelInst(m_pMeshModel);



	m_pFXMesh = pFXMeshInst;

	TFXMeshTemplate* pTemplate = static_cast<TFXMeshTemplate*>(pFXMeshInst->GetTemplate());


	m_pMeshModel = IStandard->base.pIF->pParticleSynth->AllocMeshModelInst(pTemplate->m_strMeshFilename);
	if (m_pMeshModel)
	{
		m_strMeshFilename = pTemplate->m_strMeshFilename;
	}
}
