#include "ILight.h"

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }













































FX_IMPLEMENT_SCRIPT(ILight, IEntity)




void ILight::Render(const TGRenderParams&) {}

// UNWRITTEN: void ILight::Tick(const TGTickParams& params)
// {































// }

void ILight::Trigger()
{




	if (m_bNormalTriggerOperation)
		IEntity::Trigger();


	if (m_bFade)
	{
		if (m_State == FADE_OUT || m_State == FADE_OFF)
		{
			if (m_State == FADE_OFF)
				m_FadeTimer = 0.0f;

			m_State = FADE_IN;
		}
	}
}





void ILight::UnTrigger()
{
	if (m_bFade)
	{
		if (m_State == FADE_ON || m_State == FADE_IN)
		{
			if (m_State == FADE_ON)
				m_FadeTimer = m_FadeDuration;

			m_State = FADE_OUT;
		}
	}
}

// UNWRITTEN: ILight::ILight()
// {




















// }

// UNWRITTEN: ILight::~ILight()
// {
// }

// UNWRITTEN: unsigned char ILight::Init()
// {
//   unsigned int flagsToAdd;


































// }












































































































// UNWRITTEN: void ILight::Prop_Serialize()
// {
//   TScriptDef* pDef;


















// }


void ILight::SetIntensity(float intensity)
{
	def.intensity = intensity;
	m_dirty = true;
}

void ILight::SetColor(const TRGB& color)
{
	def.color = color;
	m_dirty = true;
}

// UNWRITTEN: int ILight::GetLight(TArray<unsigned int>& dLight)
// {
//   TMatrix4& tm;























// }
bool ILight::QualifiedForDynamicLighting()
{
	unsigned int flags = def.flags;
	if (flags & 0x4)
		return false;

	if ((flags & LIGHT_IGNORE_DYNAMIC) && !(flags & LIGHT_CHARACTER_SHADOWS))
		return false;

	if (!(flags & 0x10))
	{
		if (def.range < 40.0f)
			return false;
	}


	if (m_bFade)
	{
		if (m_State == FADE_OFF)
			return false;
	}

	return true;
}























FX_IMPLEMENT_SCRIPT(ILightStatic, ILight)

ILightStatic::ILightStatic()
{
}

// UNWRITTEN: ILightStatic::~ILightStatic()
// {
// }








FX_IMPLEMENT_SCRIPT(ISunlight, ILight)

ISunlight::ISunlight()
{
	def.SetTrait(LIGHT_PARALLEL);
	def.range = 200000;
	def.attenuation = 0;

	static_cast<TLightDefParallel*>(def.m_pData)->planarRadius = 100000;
}
// UNWRITTEN: ISunlight::~ISunlight()
// {
// }
