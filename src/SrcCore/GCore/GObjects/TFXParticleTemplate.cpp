#include "TFXParticleTemplate.h"
// ResourceSerialize and ResourceFree call the template constructor and destructor out of line.
// flags: -inline noauto


























// UNWRITTEN: TParticleSynthCreationParams::TParticleSynthCreationParams()
// {






// }





// UNWRITTEN: void TParticleSynthCreationParams::Prop_Serialize(TScriptDef* pDef)
// {




















// }

// UNWRITTEN: void TParticleSynthCreationParams::Serialize(TArchive& aArchive)
// {
//   int ii;
//   int nCount;
//   int ii;
//   unsigned char bEnd;
//   int jj;







































// }





// UNWRITTEN: TParticleSynthParticleParams::TParticleSynthParticleParams()
// {












// }



















// UNWRITTEN: void TParticleSynthParticleParams::Prop_Serialize(TScriptDef* pDef)
// {


























// }

// UNWRITTEN: void TParticleSynthParticleParams::Serialize(TArchive& aArchive)
// {
//   unsigned int ulRead;
//   unsigned int ulWrite;





























// }














































































































void TFXParticleTemplateProfile::TrackAll(bool) {}






TFXParticleTemplate::TFXParticleTemplate() // NONMATCHING: needs m_Emitter in TParticleSynthEmitterObject.h
	: m_hndTexture(0)
{








	m_Simulation = 0;
	m_bEnableLightBlooming = false;
}

TFXParticleTemplate::~TFXParticleTemplate() // NONMATCHING: needs m_Emitter in TParticleSynthEmitterObject.h
{










}

// UNWRITTEN: unsigned char TFXParticleTemplate::PreCache()
// {




















// }

// UNWRITTEN: void TFXParticleTemplate::Prop_Serialize(TScriptDef* pDef)
// {













// }















































































// UNWRITTEN: void TFXParticleTemplate::Serialize(TArchive& aArchive)
// {
//   TParticleSynthSim* pSim;
//   int nCount;
//   int ii;
//   int nCount;
//   TParticleSynthSim* pSim;
























































// }

void* TFXParticleTemplate::ResourceSerialize(TArchive& aArchive, int archiveLength, const TFileName&)
{
	TFXParticleTemplate* pTemplate = new TFXParticleTemplate;
	if (archiveLength < 2500)
	{














		pTemplate->Serialize(aArchive);
	}

	pTemplate->m_Description.Empty();
	pTemplate->m_TextureName.ReplaceCharacter(':', '\\');

	return pTemplate;
}

void TFXParticleTemplate::ResourceFree(void* pData)
{
	delete static_cast<TFXParticleTemplate*>(pData);
}
