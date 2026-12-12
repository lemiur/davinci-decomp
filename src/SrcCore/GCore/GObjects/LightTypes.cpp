// LightTypes.cpp -- light definitions and runtime descriptors.

#include "LightTypesDef.h"
#include "GO.h"

































































































TLightDef::TLightDef() // NONMATCHING: TLightUpdateMode::SetTrait inlines into construction
{
	intensity = 1.0f;
	range = 256;
	SetTrait(LIGHT_OMNI);
	attenuation = 2;
	flags = 0;
	mix = 0;
	m_bIsMoveable = false;

	m_handle = TGOLight::Light_Allocate();

	mask = -1;

	m_currentScale = 1.0f;
	m_animTime = 0.0f;

	m_fOriginalIntensity = -1.0f;
	m_fSlayedIntensity = -1.0f;
	m_saveIntensityForGhosting = 1.0f;

	m_Counter = 0;
	m_bRamping = 0;
	m_AccumTime = 0.0f;
	m_Direction.Set(0.0f, 0.0f, 0.0f);
	m_Matrix.Identity();

	m_Direction = TGO::RandNormal();

	m_Fire = 0;





	m_bStop = false;
}
TLightDef::~TLightDef() // NONMATCHING: TLightUpdateMode::SetTrait inlines into destruction
{
	TGOLight::Light_Free(m_handle);
	SetTrait(-1);
}







void TLightDef::Init() {}
























unsigned int TLightDef::GetDynFlags(unsigned int flags)
{
	unsigned int dst = DYN_LIGHT_DIRTY;
	if (flags & LIGHT_IGNORE_DYNAMIC)
		dst |= DYN_LIGHT_IGNORE_DYNAMIC;
	if (flags & LIGHT_CHARACTER_SHADOWS)
		dst |= DYN_LIGHT_CHARACTER_SHADOWS;
	if (flags & LIGHT_NO_CHARACTER_SHADOWS)
		dst |= DYN_LIGHT_NO_CHARACTER_SHADOWS;
	return dst;
}

// UNWRITTEN: TLightDescriptor& TLightDef::Update(const TMatrix4& matrix, bool isDynamic, float intensityScale)








































































void TLightDef::ClearDirtyFlag()
{
	TGOLight::Light_ForceGet(m_handle)->dynFlags &= ~DYN_LIGHT_DIRTY;
}
TLightDescriptor* TLightDef::Get()
{
	TLightDescriptor* pDst = TGOLight::Light_Get(m_handle);
	return pDst;
}

// UNWRITTEN: void TLightDef::Prop_Serialize(TScriptDef* pScriptDef)












































































































































































































































































































































































































































































bool LightBoundCheck(TLightDescriptor* pLight, const TVector& center, float radius, float* getScore, float minScore) // NONMATCHING: score calculation starts one instruction late in the line table
{
	if (pLight->type == LIGHT_PARALLEL)
	{
		if (getScore)
			*getScore = 10.0f;
		return true;
	}

	float boundDistanceSquared = radius + pLight->range;
	boundDistanceSquared *= boundDistanceSquared;

	TVector delt = pLight->location - center;
	float deltSq = delt.LengthSquared();

	if (deltSq >= boundDistanceSquared)
		return false;

	if (getScore)
	{
		*getScore = pLight->intensity * (1.0f - deltSq / (pLight->range * pLight->range));
		if (*getScore < minScore)
			return false;
	}

	switch (pLight->type)
	{
	case LIGHT_AMBIENT:
	case LIGHT_OMNI:

		return true;

	case LIGHT_SPOT:

		return false;















	default:
	{
		static bool alreadyWarned = false;
		if (!alreadyWarned)
		{

			alreadyWarned = true; // QUIRK: the release code sets the guard without printing a warning.
		}
		return false;
	}
	}
}















void TLightDef::SetTrait(unsigned int nTrait) // NONMATCHING: shader array destruction differs in address calculation
{
	switch (m_nTrait) {
	case LIGHT_AMBIENT: delete static_cast<TLightDefAmbient*>(m_pData); m_pData = 0; break;
	case LIGHT_OMNI: delete static_cast<TLightDefOmni*>(m_pData); m_pData = 0; break;
	case LIGHT_SPOT: delete static_cast<TLightDefSpot*>(m_pData); m_pData = 0; break;
	case LIGHT_PARALLEL: delete static_cast<TLightDefParallel*>(m_pData); m_pData = 0; break;
	case LIGHT_SHADER: delete static_cast<TLightDefShader*>(m_pData); m_pData = 0; break;
	default: m_pData = 0; break; }

	m_nTrait = nTrait; switch (m_nTrait) {
	case LIGHT_AMBIENT: m_pData = new TLightDefAmbient; break;
	case LIGHT_OMNI: m_pData = new TLightDefOmni; break;
	case LIGHT_SPOT: m_pData = new TLightDefSpot; break;
	case LIGHT_PARALLEL: m_pData = new TLightDefParallel; break;
	case LIGHT_SHADER: m_pData = new TLightDefShader; break;
	default: m_pData = 0; break; }
}
