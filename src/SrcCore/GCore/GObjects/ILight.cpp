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
		if (m_State == State_FadingOut || m_State == State_FadedOut)
		{
			if (m_State == State_FadedOut)
				m_FadeTimer = 0.0f;

			m_State = State_FadingIn;
		}
	}
}





void ILight::UnTrigger()
{
	if (m_bFade)
	{
		if (m_State == State_Normal || m_State == State_FadingIn)
		{
			if (m_State == State_Normal)
				m_FadeTimer = m_FadeDuration;

			m_State = State_FadingOut;
		}
	}
}

ILight::ILight() // NONMATCHING: needs out-of-line IEntity constructor in IEntity.h and TLightHandle constructor in GameAPIScene.h
{
	managerFlags |= 0x10;
	managerFlags |= 0x80;

	m_dirty = true;

	m_colormodHandle = -1;

	m_defaultRenderSortGroup = 3;
	bUpdateInTheEditor = true;

	m_oldMatrix.Identity();
	m_oldMatrix.rl.Set(1.0e38f, 1.0e38f, 1.0e38f);

	m_bToggleGlowOnTrigger = false;

	m_bNormalTriggerOperation = false;


	m_bFade = false;
	m_FadeDuration = 1.0f;
}

ILight::~ILight() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h
{
}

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
		if (m_State == State_FadedOut)
			return false;
	}

	return true;
}























FX_IMPLEMENT_SCRIPT(ILightStatic, ILight)

ILightStatic::ILightStatic()
{
}

ILightStatic::~ILightStatic() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h
{
}








FX_IMPLEMENT_SCRIPT(ISunlight, ILight)

ISunlight::ISunlight()
{
	def.SetTrait(LIGHT_PARALLEL);
	def.range = 200000;
	def.attenuation = 0;

	static_cast<TLightDefParallel*>(def.m_pData)->planarRadius = 100000;
}
ISunlight::~ISunlight() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h
{
}
