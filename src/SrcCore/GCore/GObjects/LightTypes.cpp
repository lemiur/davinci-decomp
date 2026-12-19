// LightTypes.cpp -- light definitions and runtime descriptors.

#include "LightTypesDef.h"
#include "GO.h"

































































































TLightDef::TLightDef()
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
TLightDef::~TLightDef()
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

void TLightDef::Prop_Serialize(TScriptDef* pScriptDef) // NONMATCHING: ours keeps the spot and parallel members' addresses in saved registers (ctor store shared with the Prop_AddInt reference); retail stores off sp
{
	char* pDescLightAttenType[] = {
		"None",
		"Linear",
		"Quadratic",
		0
	};



	pScriptDef->Prop_AddFlt("Intensity", intensity, 0, 0, 10000)->nSlayEdPropType = 18;
	pScriptDef->Prop_AddClr("Color", color, 0)->nSlayEdPropType = 18;
	pScriptDef->Prop_AddInt("Range", range, 0, 0, 65536)->nSlayEdPropType = 18;
	pScriptDef->Prop_AddDrp("Attenuation", attenuation, 0, pDescLightAttenType)->nSlayEdPropType = 16;


	pScriptDef->_fl_Prop_AddFlg_Begin("Flags", flags, 0, __FILE__, __LINE__)->nSlayEdPropType = 16;
	for (int i = 0; pLightFlagDesc[i]; i++)
		pScriptDef->Prop_AddFlgBit(pLightFlagDesc[i], flags, 0, 1 << i);
	pScriptDef->Prop_AddFlg_End();

	pScriptDef->_fl_Prop_AddFlg_Begin("Mask flags", mask, 0, __FILE__, __LINE__);
	for (int i = 0; pLightMaskDesc[i]; i++)
		pScriptDef->Prop_AddFlgBit(pLightMaskDesc[i], mask, 0, 1 << i);
	pScriptDef->Prop_AddFlg_End();


	dynamicUpdate.Prop_Serialize(pScriptDef);


	char* pszMixTypes[] = {
		"Add",
		"Inverse Subtract",
		0
	};

	pScriptDef->Prop_AddDrp("Mix", mix, 0, pszMixTypes)->nSlayEdPropType = 16;


	TLightDefAmbient amb;
	TLightDefOmni omni;
	TLightDefSpot spot;
	TLightDefParallel par;
	TLightDefShader shader;
	pScriptDef->_fl_Prop_Controller_Begin("Light Type", *GetController(), 0, __FILE__, __LINE__)->nSlayEdPropType = 18;
	pScriptDef->_fl_Prop_Controller_Add("Ambient", amb, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Omni", omni, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Spot", spot, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Parallel", par, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Shader", shader, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_End();




}




















































































































































































































































































































































































































bool LightBoundCheck(TLightDescriptor* pLight, const TVector& center, float radius, float* getScore, float minScore)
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















void TLightDef::SetTrait(unsigned int nTrait)
{
	switch (m_nTrait) {
	case LIGHT_AMBIENT: TLightDefAmbient::Destructor(m_pData); m_pData = 0; break;
	case LIGHT_OMNI: TLightDefOmni::Destructor(m_pData); m_pData = 0; break;
	case LIGHT_SPOT: TLightDefSpot::Destructor(m_pData); m_pData = 0; break;
	case LIGHT_PARALLEL: TLightDefParallel::Destructor(m_pData); m_pData = 0; break;
	case LIGHT_SHADER: TLightDefShader::Destructor(m_pData); m_pData = 0; break;
	default: m_pData = 0; break; }

	m_nTrait = nTrait; switch (m_nTrait) {
	case LIGHT_AMBIENT: m_pData = TLightDefAmbient::Constructor(); break;
	case LIGHT_OMNI: m_pData = TLightDefOmni::Constructor(); break;
	case LIGHT_SPOT: m_pData = TLightDefSpot::Constructor(); break;
	case LIGHT_PARALLEL: m_pData = TLightDefParallel::Constructor(); break;
	case LIGHT_SHADER: m_pData = TLightDefShader::Constructor(); break;
	default: m_pData = 0; break; }
}
