#include "TFXParticleTemplate.h"
// ResourceSerialize and ResourceFree call the template constructor and destructor out of line.
// flags: -inline noauto
#include "TModulator.h"
#include "EGInterface.h"
#include "eparticlesynthImplement.h"
#include "StdSimple.h"
#include "TParticleSynthSim.h"





















TParticleSynthCreationParams::TParticleSynthCreationParams()
{
	m_ColorTable[0].Set(255, 255, 255, 255);
	m_ColorTableCount = 1;
	m_ParticleLifespan = 2.0f;
	m_ColorStart.AddModMapper(MF_RANDOM, 2, 1.0f);
	m_SpinIncPos.SetAttribute(360.0f, 0.0f);
	m_SpinIncPos.AddModMapper(MF_RANDOM, 2, 1.0f);
}





// UNWRITTEN: void TParticleSynthCreationParams::Prop_Serialize(TScriptDef* pDef)
// {




















// }

void TParticleSynthCreationParams::Serialize(TArchive& aArchive)
{
	m_ParticleLifespan.Serialize(aArchive);
	m_Velocity.Serialize(aArchive);
	m_Direction.Serialize(aArchive);
	m_SpinIncPos.Serialize(aArchive);
	m_ColorStart.Serialize(aArchive);

	if (aArchive.version >= 0x9001D)
	{
		aArchive << m_ColorTableCount;
	}
	else
	{
		m_ColorTableCount = 1;
	}

	for (int ii = 0; ii < 8; ii++)
	{
		m_ColorTable[ii].Serialize(aArchive);
	}

	if (aArchive.IsReading() && aArchive.version < 0x9001D)
	{
		int nCount = 1;
		for (int ii = 1; ii < 8; ii++)
		{
			if (m_ColorTable[ii] == TColor(255, 255, 255, 255))
			{
				bool bEnd = true;
				for (int jj = ii + 1; jj < 8; jj++)
				{
					if (m_ColorTable[jj] != TColor(255, 255, 255, 255))
					{
						bEnd = false;
					}
				}
				if (bEnd)
				{
					nCount = ii;
					break;
				}
			}
		}
		m_ColorTableCount = nCount;
	}
}





TParticleSynthParticleParams::TParticleSynthParticleParams()
{
	m_bUseEndColor = false;
	m_EndColor.r = 0;
	m_EndColor.g = 0;
	m_EndColor.b = 0;
	m_Flags = 0;
	m_BlendMode = 0;
	m_SpinOffset.Set(0.0f, 0.0f, 0.0f);
	m_Size.SetAttribute(5.0f, 4.0f);
	m_Alpha.AddModMapper(MF_TRIANGLE, 2, 1.0f);
	m_Weight.SetAttribute(0.0f, 0.0f);
	m_TextureFrame.SetAttribute(0.0f, 0.0f);
	m_TextureFrame.AddModMapper(MF_RANDOM, 2, 1.0f);
}



















// UNWRITTEN: void TParticleSynthParticleParams::Prop_Serialize(TScriptDef* pDef)
// {


























// }

void TParticleSynthParticleParams::Serialize(TArchive& aArchive)
{
	m_Alpha.Serialize(aArchive);
	m_Size.Serialize(aArchive);
	m_AspectRatio.Serialize(aArchive);
	m_SpinRate.Serialize(aArchive);
	m_Velocity.Serialize(aArchive);
	m_Weight.Serialize(aArchive);


	m_TextureFrame.Serialize(aArchive);
	m_TextureFrame.m_Minimum = 0.0f;

	m_EndColor.Serialize(aArchive);

	aArchive << m_SpinOffset.x;
	aArchive << m_SpinOffset.y;
	aArchive << m_bUseEndColor;
	if (aArchive.IsReading())
	{
		unsigned int ulRead;
		aArchive << ulRead;
		m_BlendMode = ulRead;
		aArchive << ulRead;
		m_Flags = ulRead;
	}
	else
	{
		unsigned int ulWrite = m_BlendMode;
		aArchive << ulWrite;
		ulWrite = m_Flags;
		aArchive << ulWrite;
	}
}














































































































void TFXParticleTemplateProfile::TrackAll(bool) {}






TFXParticleTemplate::TFXParticleTemplate()
	: m_hndTexture(0)
{








	m_Simulation = 0;
	m_bEnableLightBlooming = false;
}

TFXParticleTemplate::~TFXParticleTemplate()
{










}

bool TFXParticleTemplate::PreCache()
{
	m_hndTexture = IStandard->base.pIF->pParticleSynth->Texture_Precache(*m_TextureName, true);


















	return true;
}

// UNWRITTEN: void TFXParticleTemplate::Prop_Serialize(TScriptDef* pDef)
// {













// }



















































// Archives before 0x90031 held two more values ahead of the system lifetime.
inline void TParticleSynthCommonParams::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading() && aArchive.version < 0x90031)
	{
		float fObsolete;
		aArchive << fObsolete;
		aArchive << fObsolete;
	}
	aArchive << m_SystemLifespan;
	aArchive << m_OrientMode;
	aArchive << m_PrecalcTicks;
}

inline bool TFXParticleTemplate::AddSimulation(TParticleSynthSim* pNewSim)
{
	bool bResult = true;
	if (m_Simulation)
	{
		TParticleSynthSim* pSim = m_Simulation;
		while (pSim->Next())
			pSim = pSim->Next();
		pSim->SetNext(pNewSim);
	}
	else
		m_Simulation = pNewSim;
	return bResult;
}
void TFXParticleTemplate::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading())
	{
		aArchive << aArchive.version;
	}
	else
	{
		aArchive.version = Version_GetTech();
		aArchive << aArchive.version;
	}
	aArchive << m_Description;
	aArchive << m_TextureName;
	aArchive << m_bEnableLightBlooming;
	m_CommonParams.Serialize(aArchive);
	m_CreationParams.Serialize(aArchive);
	m_ParticleParams.Serialize(aArchive);
	m_Emitter.Serialize(aArchive);


	if (aArchive.IsReading())
	{
		TParticleSynthSim::DeleteAllSims(m_Simulation);
		TParticleSynthSim* pSim = 0;
		int nCount;
		aArchive << nCount;

		for (int ii = 0; ii < nCount; ii++)
		{
			TParticleSynthSim::SerializeSim(aArchive, pSim);
			if (pSim)
			{
				AddSimulation(pSim);
			}
		}

		if (aArchive.version < 0x90020)
		{
			if (m_CommonParams.m_OrientMode == 2)
			{
				m_ParticleParams.m_Size.m_Maximum *= 2.0f;
				m_ParticleParams.m_Size.m_Minimum *= 2.0f;
			}
		}

		if (aArchive.version < 0x90036)
		{
			if (m_CommonParams.m_OrientMode == 0)
			{
				m_CreationParams.m_SpinIncPos.SetMinimum(m_CreationParams.m_SpinIncPos.GetMinimum() + 180.0f);
				m_CreationParams.m_SpinIncPos.SetMaximum(m_CreationParams.m_SpinIncPos.GetMaximum() + 180.0f);
			}
		}
	}
	else
	{
		int nCount = TParticleSynthSim::CountSims(m_Simulation);
		aArchive << nCount;
		for (TParticleSynthSim* pSim = m_Simulation; pSim; pSim = pSim->Next())
		{
			TParticleSynthSim::SerializeSim(aArchive, pSim);
		}
	}
}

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
