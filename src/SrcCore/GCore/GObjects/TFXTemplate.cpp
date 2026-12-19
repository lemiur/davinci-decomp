#include "TFXTemplate.h"
#include "TFXParticleTemplate.h"
#include "TFXMeshTemplate.h"
#include "TFXStripTemplate.h"
#include "GameExec.h"
#include "EGInterface.h"
#include "GameAPIScene.h"



TFXTemplate::TFXTemplate()
{
	m_bLoaded = false;
	m_bModified = false;
}

void TFXTemplate::Copy(const TFXTemplate& aSource)
{
	m_bLoaded = aSource.m_bLoaded;
	m_bModified = aSource.m_bModified;
}

TFXTemplate& TFXTemplate::operator=(const TFXTemplate& aSource)
{
	Copy(aSource);
	return *this;
}




void TFXTemplate::SetLoaded(bool bLoaded) { m_bLoaded = bLoaded; }



TString TFXTemplate::toString() const { return TString("Loaded = %s; Modified = %s\n", m_bLoaded ? "TRUE" : "FALSE", m_bModified ? "TRUE" : "FALSE"); }



void TFXTemplate::Setup()
{
// Each kind of effect template loads through the resource manager.
	g_pGInterface->pRes->SetSerializeCallback(25, TFXParticleTemplate::ResourceSerialize, TFXParticleTemplate::ResourceFree, 0);
	g_pGInterface->pRes->SetSerializeCallback(29, TFXMeshTemplate::ResourceSerialize, TFXMeshTemplate::ResourceFree, 0);
	g_pGInterface->pRes->SetSerializeCallback(30, TFXStripTemplate::ResourceSerialize, TFXStripTemplate::ResourceFree, 0);
}
