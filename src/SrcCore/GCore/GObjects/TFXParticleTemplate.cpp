#include "TFXParticleTemplate.h"
// ResourceSerialize and ResourceFree call the template constructor and destructor out of line.
// flags: -inline noauto
#include "TModulator.h"
#include "EGInterface.h"
#include "eparticlesynthImplement.h"
#include "StdSimple.h"






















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
