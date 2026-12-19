// Line table: TFXStripTemplate.h
#include "TFXStripTemplate.h"
#include "TFXStripTrail.h"
#include "TFXStripMotionTrail.h"
#include "TFXStripWaveForm.h"
#include "InstanceManager.h"
#include "GInterface.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "eparticlesynthImplement.h"










TFXStripTemplate::TFXStripTemplate()
	: m_stripColor(TColor(0xFFFFFFFF)), m_uvScrollSpeed(0.0f, 0.0f), m_stripAlpha(1.0f, 0.0f), m_fadeInTime(0.0f, 0.0f), m_fadeOutTime(0.0f, 0.0f), m_fadeInRatio(0.0f, 0.0f), m_fadeOutRatio(0.0f, 0.0f), m_texLength(0.0f, 0.0f), m_texFrameTime(0.2f, 0.0f), m_endPointAlpha(0.0f, 0.0f), m_baseAlpha(1.0f, 0.0f), m_tipAlpha(1.0f, 0.0f), m_lifetime(0.0f), m_segLifetime(2.0f), m_textureFrames(0), m_persistent(false), m_addMode(true), m_UseHeatHaze(false), m_lifetimeFade(true)
{




}



bool TFXStripTemplate::PreCache()
{
	bool bReturn = false;
	struct TInline
	{
		static bool FoundTexture(TString& strTexture)
		{
			if (g_pGInterface->pRes->QueryResourceExists(strTexture, 0))
				return true;
			TString strPrependTexturePath("textures\\%s", *strTexture);
			if (g_pGInterface->pRes->QueryResourceExists(strPrependTexturePath, 0))
			{
				strTexture = strPrependTexturePath;
				return true;
			}
			return false;
		}

		static void StripTextureNumber(TString& strTexture)
		{
			int length = strTexture.Length();
			for (int i = length - 1; i >= 0; i--)
			{
				if (strTexture[i] < '0' || strTexture[i] > '9')
				{
					length = i + 1;
					break;
				}
			}
			strTexture.SetLength(length);
		}
	};
	if (m_textures.Length() <= 0)
	{
		if (!m_texturePath.IsEmpty())
		{
			if (m_textureFrames)
			{
				TString texturePath(m_texturePath);
				TInline::StripTextureNumber(texturePath);

				for (int i = 0; i < m_textureFrames; i++)
				{
					TString texture("%s%02d", *texturePath, i + 1);
					if (TInline::FoundTexture(texture))
					{

						void* tex = IStandard->base.pIF->pParticleSynth->Texture_Precache(*texture, true);
						if (tex)
						{
							m_textures.Add(tex);
							bReturn = true;
						}
					}
				}
			}
			else
			{
				TString texture(m_texturePath);
				if (TInline::FoundTexture(texture))
				{

					void* tex = IStandard->base.pIF->pParticleSynth->Texture_Precache(*texture, true);

					if (tex)
					{
						m_textures.Add(tex);
						bReturn = true;
					}
				}
			}
		}
	}
	else
	{
		bReturn = true;
	}

	return bReturn;
}


















void TFXStripTemplate::ClearTextures()
{
	m_textures.Clear();
}



void TFXStripTemplate::Prop_Serialize(TScriptDef* pDef)
{



	if (pDef->_fl_Prop_Group_Begin("Color", this, 0, __FILE__, __LINE__))
	{
		pDef->Prop_AddClrMdl("Color", m_stripColor, 0);
		pDef->_fl_Prop_AddModGrp("Alpha", m_stripAlpha, 0, __FILE__, __LINE__);
		pDef->__Prop_Group_End();
	}
	if (pDef->_fl_Prop_Group_Begin("Texture", this, 0, __FILE__, __LINE__))
	{
		pDef->_fl_Prop_AddGrp("UV Scroll Speed", m_uvScrollSpeed, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Texture Length", m_texLength, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Texture Frame Time", m_texFrameTime, 0, __FILE__, __LINE__);
		pDef->Prop_AddImg("Texture", "Textures", m_texturePath, 0)->SetSlayEdPropType(2);
		pDef->Prop_AddInt("Texture Frames", m_textureFrames, 0, 0, 12)->SetSlayEdPropType(2);
		pDef->__Prop_Group_End();
	}
	if (pDef->_fl_Prop_Group_Begin("Transparency", this, 0, __FILE__, __LINE__))
	{
		pDef->_fl_Prop_AddModGrp("Fade-In Time", m_fadeInTime, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Fade-Out Time", m_fadeOutTime, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Fade-In Ratio", m_fadeInRatio, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Fade-Out Ratio", m_fadeOutRatio, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("End-Point Alpha", m_endPointAlpha, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Base Alpha", m_baseAlpha, 0, __FILE__, __LINE__);
		pDef->_fl_Prop_AddModGrp("Tip Alpha", m_tipAlpha, 0, __FILE__, __LINE__);
		pDef->__Prop_Group_End();
	}
	if (pDef->_fl_Prop_Group_Begin("Lifetime", this, 0, __FILE__, __LINE__))
	{
		pDef->Prop_AddFlt("Lifetime", m_lifetime, 0, 0, 100000)->SetSlayEdPropType(2);
		pDef->Prop_AddFlt("Segment Lifetime", m_segLifetime, 0, 0, 100000)->SetSlayEdPropType(2);
		pDef->Prop_AddBool("Persistent", m_persistent, 0)->SetSlayEdPropType(2);
		pDef->Prop_AddBool("Additive Blending", m_addMode, 0)->SetSlayEdPropType(2);
		pDef->Prop_AddBool("Use Heat Haze", m_UseHeatHaze, 0)->SetSlayEdPropType(2);
		pDef->Prop_AddBool("Lifetime Fade", m_lifetimeFade, 0)->SetSlayEdPropType(2);
		pDef->__Prop_Group_End();
	}

	TStripFXWaveDeformer m_deformer; // QUIRK: as in Serialize, an unused local of the member's type
}



void TFXStripTemplate::Serialize(TArchive& aArchive)
{
	m_uvScrollSpeed.Serialize(aArchive);
	m_stripAlpha.Serialize(aArchive);
	m_fadeInTime.Serialize(aArchive);
	m_fadeOutTime.Serialize(aArchive);
	m_fadeInRatio.Serialize(aArchive);
	m_fadeOutRatio.Serialize(aArchive);
	m_texLength.Serialize(aArchive);
	m_texFrameTime.Serialize(aArchive);
	m_endPointAlpha.Serialize(aArchive);
	m_baseAlpha.Serialize(aArchive);
	m_tipAlpha.Serialize(aArchive);
	aArchive << m_stripColor;
	aArchive << m_lifetime;
	aArchive << m_segLifetime;
	aArchive << m_textureFrames;
	aArchive << m_persistent;
	aArchive << m_addMode;
	aArchive << m_lifetimeFade;
	aArchive << m_texturePath;

	if (aArchive.version >= 0x9003c)
	{
		aArchive << m_UseHeatHaze;
	}
	else
	{
		m_UseHeatHaze = false;
	}


	int nBindCount = GetBindingCount();
	aArchive << nBindCount;

	TVector vSerializePosition;
	if (aArchive.IsReading())
	{
		if (nBindCount == GetBindingCount())
		{
			for (int ii = 0, iTotal = nBindCount; ii < iTotal; ii++)
			{
				aArchive << vSerializePosition;
				SetDefaultBinding(ii, vSerializePosition);
			}
		}
	}
	else
	{
		for (int ii = 0, iTotal = nBindCount; ii < iTotal; ii++)
		{
			if (GetDefaultBinding(ii, vSerializePosition))
			{
				aArchive << vSerializePosition;
			}
		}
	}

	TStripFXWaveDeformer m_deformer; // QUIRK: an unused local copy of the member's type, built and destroyed
}






































void* TFXStripTemplate::ResourceSerialize(TArchive& aArchive, int, const TFileName&)
{
	TFXStripTemplate* pStripTemplate = 0;



	SerializeStrip(pStripTemplate, aArchive);



	return pStripTemplate;
}



void TFXStripTemplate::ResourceFree(void* pData)
{
	delete (TFXStripTemplate*)pData;
}



bool TFXStripTemplate::SerializeStrip(TFXStripTemplate*& pStripTemplate, TArchive& aArchive)
{
	bool bSuccess = false;

	aArchive << aArchive.version;

	if (aArchive.IsReading())
	{

		TString strStripID;
		aArchive << strStripID;
		if (!StrICmp(*strStripID, "STRL"))
		{
			pStripTemplate = new TFXStripTrailPersistentTemplate;
		}
		else if (!StrICmp(*strStripID, "SMTN"))
		{
			pStripTemplate = new TFXStripMotionTrailTemplate;
		}
		else if (!StrICmp(*strStripID, "SWAV"))
		{
			pStripTemplate = new TFXStripWaveFormTemplate;
		}
		if (pStripTemplate)
		{
			pStripTemplate->Serialize(aArchive);
			bSuccess = true;
		}
	}
	else
	{
		if (pStripTemplate)
		{

			TString strStripID(pStripTemplate->GetStripID());
			aArchive << strStripID;
			pStripTemplate->Serialize(aArchive);
			bSuccess = true;
		}
	}
	return bSuccess;
}
