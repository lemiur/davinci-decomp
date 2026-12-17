#include "ILight.h"
#include "Manager_Object.h"
#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }
inline bool operator!=(const TVector& a, const TVector& b) { return !(a.x == b.x && a.y == b.y && a.z == b.z); }
inline bool operator!=(const TMatrix4& a, const TMatrix4& b) { if (a.rx != b.rx) return true; if (a.ry != b.ry) return true; if (a.rz != b.rz) return true; if (a.rl != b.rl) return true; return false; }











































FX_IMPLEMENT_SCRIPT(ILight, IEntity)




void ILight::Render(const TGRenderParams&) {}

void ILight::Tick(const TGTickParams& params) // NONMATCHING: register allocation and delay-slot schedule differ in the state checks and the fade computation (61/74 words, lines ok except shifted rows)
{

	IObject::Tick(params);


	if (m_bFade)
	{
		if ((m_State == State_FadingIn) || (m_State == State_FadingOut))
		{

			if (m_State == State_FadingIn)
			{
				m_FadeTimer += params.elapsed;
				if (m_FadeTimer >= m_FadeDuration)
				{
					m_State = State_Inactive;
				}
			}
			else {
				m_FadeTimer -= params.elapsed;
				if (m_FadeTimer <= 0.0f)
					m_State = State_FadedOut;
			}
		}

		float intensityScale = m_FadeDuration > 0.01f ? MClamp(m_FadeTimer / m_FadeDuration, 0.0f, 1.0f) : (m_State == State_Inactive ? 1.0f : 0.0f);



		def.Update(Mtx_GetWorld(), true, intensityScale);
	}

}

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
	if (m_State == State_Inactive || m_State == State_FadingIn)
		{
			if (m_State == State_Inactive)
				m_FadeTimer = m_FadeDuration;

			m_State = State_FadingOut;
		}
	}
}

ILight::ILight() // NONMATCHING: needs TLightHandle default initialisation in GameAPIScene.h (retail zeroes valid/handle before TLensEffectTraitController construction)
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

ILight::~ILight()
{
}

bool ILight::Init()
{
	unsigned int flagsToAdd;
	def.Init();

	if (def.Get())
		def.Get()->pAssociatedData = this;


	def.m_bIsMoveable = false;
	def.Update(Mtx_GetWorld(), true, 1.0f);













	flagsToAdd = 0;
	if (m_bFade)
	{
		flagsToAdd |= 8;
		def.flags |= 0x40;
		m_State = State_Inactive;
		m_FadeTimer = 0.0f;
	}

	if (flagsToAdd && (managerFlags & flagsToAdd) != flagsToAdd)
		SetManagerFlags(managerFlags | flagsToAdd);

	return IObject::Init();
}












































































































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

int ILight::GetLight(TArray<unsigned int>& dLight)
{
	if (!QualifiedForDynamicLighting())
		return 0;

	TMatrix4& tm = Mtx_GetWorld();

	if (tm != m_oldMatrix)
	{
		m_oldMatrix = tm;
		m_dirty = true;
	}

	if (m_dirty)
	{
		def.Update(m_oldMatrix, def.flags & 0x40 ? 1 : 0, IntensityScale());

		m_dirty = false;
	}
	else
	{
		def.ClearDirtyFlag();
	}

	dLight.Add(def.Get()->handle);
	return 1;
}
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

ILightStatic::~ILightStatic()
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
ISunlight::~ISunlight()
{
}
